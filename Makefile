# LB1 — see docs/setup.md for what each tool is and where it comes from.

# --- inputs ------------------------------------------------------------------
ORIG        ?= orig
# make VERSION=steam|gog: that build of the game (tools/builds.py, which picks
# one without it)
ifdef VERSION
export LB1_VERSION := $(VERSION)
endif
# the exe the ghidra and refresh targets read: Steam's, or the demo
EXE         ?= $(ORIG)/LEGOBatman.exe
# fails unless file $(1) is Steam's exe
steam_exe    = EXE="$(1)" LB1_VERSION=steam tools/builds.py --verify >/dev/null
# the flags of make hybrid and make playtest
HYBRID_OPTS  = $(if $(filter 0,$(STUBS)),--no-stubs) $(if $(SKIP),--skip $(SKIP)) $(if $(REPLAY),--replay "$(REPLAY)")

# --- ghidra ------------------------------------------------------------------
# Manual installs: set GHIDRA_INSTALL_DIR to the dir containing ghidraRun and
# support/. nix develop exports ANALYZE_HEADLESS and GHIDRA_RUN directly.
GHIDRA_PROJ      ?= ghidra
GHIDRA_NAME      ?= lb1
ANALYZE_HEADLESS ?= $(GHIDRA_INSTALL_DIR)/support/analyzeHeadless
GHIDRA_RUN       ?= $(GHIDRA_INSTALL_DIR)/ghidraRun
SCRIPTS          := tools/ghidra
STATS             = $(GHIDRA_PROJ)/$(notdir $(EXE)).stats.tsv
# what the repo knows, for the scripts (tools/ghidra/prepare.py), and the
# pseudo-C ghidra-sync writes of every unmatched function
KNOWN_DIR        := $(abspath build/ghidra)
KNOWN            := $(KNOWN_DIR)/known.tsv
GHIDRA_C         := $(abspath build/ghidra-c)
# the plugin make ghidra loads. Ghidra only searches <module>/lib/<module>*.jar
JAVAC            ?= javac
PLUGIN           := $(abspath build/ghidra-plugin/Lb1Match)
PLUGIN_SRC       := $(wildcard tools/ghidra-plugin/*.java)
PLUGIN_THEME     := tools/ghidra-plugin/lb1.theme.properties
# rewritten only when the Ghidra, the javac or the list of sources changes
PLUGIN_STAMP     := build/ghidra-plugin/inputs
PLUGIN_INPUTS     = $(GHIDRA_INSTALL_DIR) $(JAVAC) $(PLUGIN_SRC)

# --- compiler (tools/vc8.sh) -------------------------------------------------
TOOLCHAIN ?= toolchain
VC8       ?= $(TOOLCHAIN)/vc8
WINSDK6   ?= $(TOOLCHAIN)/winsdk6
VC8_VER   := 8.0.50727.762

# --- Function ID -------------------------------------------------------------
FID_DIR := /fid/vc8/$(VC8_VER)/mt
FIDB    := $(GHIDRA_PROJ)/vc8.fidb
LANG_ID := x86:LE:32:default

# =============================================================================
all: verify

# Steam's LEGOBatman.exe is the build we match; GOG's works too (tools/gog.py)
verify:
	@tools/builds.py --verify

# the Ghidra project and the tracked tables are made from Steam's only, whatever
# VERSION says
refresh ghidra-import ghidra-sync ghidra: export LB1_VERSION := steam
verify-steam:
	@$(call steam_exe,$(ORIG)/LEGOBatman.exe)

# maintainer, with both exes: where GOG's build has everything Steam's has
refresh-gog: verify-steam
	tools/gog.py generate

# fetch + verify the August 2007 DirectX SDK (headers + x86 libs) into $(TOOLCHAIN)/dxsdk
dxsdk:
	LB1_TOOLCHAIN=$(abspath $(TOOLCHAIN)) tools/dxsdk.sh

# fetch + verify the later libcmt.lib/libcpmt.lib Steam's exe was linked with, into $(TOOLCHAIN)/steam-crt
steam-crt:
	LB1_TOOLCHAIN=$(abspath $(TOOLCHAIN)) tools/steamcrt.sh

# compile every annotated function in src/ and diff it against orig/ (FUNC=0x... for one)
match:
	tools/match.py $(FUNC)

# check src/ against tools/symbols/manifest.tsv, as CI does (no exe needed):
# this is the judge, see docs/pipeline.md. Both builds of the game, or the one
# VERSION names (CI runs them as two jobs)
check:
	tools/manifest.py verify -s $(VERSION:%=--%)

# same, verbose: side-by-side disassembly even for matches
match-v:
	tools/match.py -v $(FUNC)

# clang-format every file under src/ (.clang-format pins the style)
fmt:
	find src \( -name "*.c" -o -name "*.cpp" -o -name "*.h" \) -exec clang-format -i {} +

# fail if anything under src/ is not formatted (CI runs this): quietly on all
# cores, and only a failure is run again for its report, one file after another
FMT_SRC = find src \( -name "*.c" -o -name "*.cpp" -o -name "*.h" \)
fmt-check:
	@$(FMT_SRC) -print0 | xargs -0 -n 8 -P "$$(nproc)" clang-format --dry-run -Werror 2>/dev/null \
		|| $(FMT_SRC) -exec clang-format --dry-run -Werror {} +

# start a function (FUNC=0x... or a random easy todo): pick its file, insert
# saga's body (or a TODO), try to match
new:
	tools/new.py $(or $(FUNC),random) $(NAME)

# the todo functions and stubs most ready to match, and why (N=15; PLAYED=1:
# only those a play session reached)
next:
	tools/brief.py --next $(N) $(if $(PLAYED),--played)

# everything known about one function before you start (FUNC=0x...)
brief:
	tools/brief.py $(FUNC)

# run the game under wine from play/ (outside Steam): windowed WINDOW=1280x720 by
# default, FULLSCREEN=1 [RES=1920x1080]; WINE=, D3DX9_DLL=, DXVK=0 to use your own
# (all settings: tools/play.sh help)
play:
	tools/play.sh run

play-setup:
	tools/play.sh setup

# the game running on our code: src/ linked into a copy of the exe, the original
# bytes of matched functions erased. steam-hybrid and gog-hybrid name the build,
# hybrid takes the one you have (make steam and make gog stay free for exes
# built from src/ alone). CRASH=1 stops at the first undecompiled function no
# earlier session needed; STUBS=0; SKIP=0x...,0x.... Each session leaves a log
# and its inputs in play/logs/; REPLAY=play/logs/x.rec feeds them back, then
# hands you the pad.
steam-hybrid: export LB1_VERSION := steam
gog-hybrid: export LB1_VERSION := gog
hybrid steam-hybrid gog-hybrid:
	tools/hybrid.py $(if $(CRASH),--crash) $(HYBRID_OPTS)
	GAME_EXE=LB1.exe tools/play.sh run

# the same, unattended and without a window: crashed, hung or alive (SECS=,
# REPLAY=, STUBS=0, SKIP=; BISECT=1 finds the function behind a failure)
playtest:
	tools/playtest.py $(if $(SECS),--secs $(SECS)) $(if $(BISECT),--bisect) $(HYBRID_OPTS)

# fetch + verify the VC8 SP1 and RTM compilers into $(TOOLCHAIN)/ (override: LB1_TOOLCHAIN)
vc8:
	LB1_TOOLCHAIN=$(abspath $(TOOLCHAIN)) tools/vc8.sh

# --- ghidra ------------------------------------------------------------------
# build the project from scratch (read-only on the exe; GUI closed): import and
# auto-analyze $(EXE) with every start src/ knows, FID, then ghidra-sync.
# EXE=orig/LEGOBatmanDemo.exe only imports the demo, as a second program.
ghidra-import: verify-steam ghidra-check
ifeq ($(notdir $(EXE)),LEGOBatman.exe)
	tools/ghidra/prepare.py $(KNOWN_DIR)
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-import $(EXE) -overwrite \
		-scriptPath $(SCRIPTS) -preScript PreAnalysis.java $(KNOWN) \
		-postScript FixBounds.java $(KNOWN)
	[ -f "$(FIDB)" ] || $(MAKE) fid-import fid-build
	$(MAKE) fid-apply
	$(MAKE) ghidra-sync
else
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-import $(EXE) -overwrite \
		-scriptPath $(SCRIPTS) -preScript PreAnalysis.java \
		-postScript DumpStats.java $(STATS)
endif

# bring the imported project up to date with src/ and the name tables (after a
# pull; GUI closed), and write $(GHIDRA_C)
ghidra-sync: verify-steam ghidra-check
	tools/ghidra/prepare.py $(KNOWN_DIR)
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME)/types \
		-import $(KNOWN_DIR)/types.dll -overwrite -noanalysis \
		-scriptPath $(SCRIPTS) -postScript ApplyPdb.java $(abspath $(KNOWN_DIR))/types.pdb
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-process LEGOBatman.exe -noanalysis \
		-scriptPath $(SCRIPTS) \
		-preScript FixBounds.java $(KNOWN) \
		-preScript ApplyKnown.java $(KNOWN) /types/types.dll \
		-postScript ExportC.java $(KNOWN) $(GHIDRA_C) \
		-postScript DumpStats.java $(STATS)

# open the project in the GUI, with the plugin that colours what src/ matches
# and shows its code (docs/setup.md)
ghidra: ghidra-check $(PLUGIN)/lib/Lb1Match.jar
	tools/ghidra-plugin/status.py $(PLUGIN)/status.tsv
	GHIDRA_GUI_JAVA_OPTIONS="$$GHIDRA_GUI_JAVA_OPTIONS -Dghidra.external.modules=$(PLUGIN) -Dlb1.root=$(CURDIR) -Dlb1.status=$(PLUGIN)/status.tsv" \
		$(GHIDRA_RUN) $(abspath $(GHIDRA_PROJ)/$(GHIDRA_NAME).gpr)

$(PLUGIN_STAMP): ghidra-inputs
	@mkdir -p $(@D)
	@echo '$(PLUGIN_INPUTS)' | cmp -s - $@ || echo '$(PLUGIN_INPUTS)' > $@

$(PLUGIN)/lib/Lb1Match.jar: $(PLUGIN_SRC) $(PLUGIN_THEME) $(PLUGIN_STAMP)
	@case "$(CURDIR)" in *" "*) echo "ghidra: the repo's path must not contain spaces" >&2; exit 1;; esac
	@[ -d "$(GHIDRA_INSTALL_DIR)/Ghidra" ] && command -v "$(JAVAC)" >/dev/null \
		|| { echo "ghidra: GHIDRA_INSTALL_DIR or javac is missing: enter nix develop again, or see docs/setup.md" >&2; exit 1; }
	rm -rf $(PLUGIN)
	mkdir -p $(PLUGIN)/lib $(PLUGIN)/data $(PLUGIN)/classes
	touch $(PLUGIN)/Module.manifest
	cp $(PLUGIN_THEME) $(PLUGIN)/data/
	$(JAVAC) -d $(PLUGIN)/classes \
		-cp "$$(find "$(GHIDRA_INSTALL_DIR)/Ghidra" -name '*.jar' | paste -sd:)" $(PLUGIN_SRC)
	$(patsubst %javac,%jar,$(JAVAC)) --create --file $@ -C $(PLUGIN)/classes .

ghidra-check:
	@command -v "$(ANALYZE_HEADLESS)" >/dev/null && command -v "$(GHIDRA_RUN)" >/dev/null \
		|| { echo "ghidra not found: set GHIDRA_INSTALL_DIR (see docs/setup.md)" >&2; exit 1; }

# print progress and build the site + todo.md into build/site/, as CI
# publishes them (python3 -m http.server -d build/site). Reads tracked files
# only: the same numbers with or without an exe
progress:
	tools/progress.py --write

# maintainer, with the exe: regenerate every tracked file that is derived
# from it, from ghidra's dump, from the Mac binary or from src/
# (docs/pipeline.md has the list). No change afterwards = nothing was stale;
# otherwise commit what changed
refresh:
	@$(call steam_exe,$(EXE))
	@mkdir -p build
	@if [ -f "$(STATS)" ]; then tools/progress.py --functions "$(STATS)"; \
	 else echo "refresh: no $(STATS) (make ghidra-import), tools/symbols/functions.tsv left as it is"; fi
	@if [ -f "orig/donors/mac/LEGO Batman" ]; then tools/macnames.py; \
	 else echo "refresh: no orig/donors/mac/LEGO Batman, tools/symbols/pc-names.csv left as it is"; fi
	tools/manifest.py generate
	tools/linkmap.py > build/linkmap.md && mv build/linkmap.md docs/linkmap.md
	tools/progress.py --refresh
	tools/linkstat.py
	@if [ -f "$(ORIG)/LEGOBatmanGOG.exe" ]; then LB1_VERSION=gog EXE="$(ORIG)/LEGOBatmanGOG.exe" tools/linkstat.py; \
	 else echo "refresh: no $(ORIG)/LEGOBatmanGOG.exe, tools/symbols/link-gog.tsv left as it is"; fi
	@git status --short -- tools/symbols docs/linkmap.md

# once per clone: pre-commit hook (format + match check) and submodules that
# follow pull/checkout (ref/saga and ref/saga-pc stay on their pinned commits)
hooks:
	git config core.hooksPath tools/hooks
	git config submodule.recurse true

# --- Function ID: name the statically linked CRT in the game so it is skipped
fid: fid-import fid-build fid-apply

# 1. every .obj of the static CRT libs becomes a program under $(FID_DIR)
fid-import: ghidra-check
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME)$(FID_DIR) \
		-import $(VC8)/LIB/libcmt.lib $(VC8)/LIB/libcpmt.lib -recursive \
		-preScript FunctionIDHeadlessPrescript.java \
		-postScript FunctionIDHeadlessPostscript.java

# 2. hash them into $(FIDB) and attach it for the analyzer
fid-build: ghidra-check
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-process $(notdir $(EXE)) -noanalysis -readOnly \
		-scriptPath $(SCRIPTS) \
		-preScript BuildFid.java $(FIDB) $(FID_DIR) vc8 $(VC8_VER) mt $(LANG_ID)

# 3. run only the Function ID analyzer on $(EXE), dump stats again
fid-apply: ghidra-check
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-process $(notdir $(EXE)) -noanalysis \
		-scriptPath $(SCRIPTS) \
		-preScript ApplyFid.java $(FIDB) \
		-postScript DumpStats.java $(STATS)

.PHONY: all verify verify-steam refresh-gog check progress refresh hooks new next brief play play-setup hybrid steam-hybrid gog-hybrid playtest dxsdk steam-crt match match-v fmt fmt-check vc8 ghidra-import ghidra-sync ghidra ghidra-check ghidra-inputs fid fid-import fid-build fid-apply
