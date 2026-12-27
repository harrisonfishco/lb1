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

# --- compiler (make vc8) ----------------------------------------------------
TOOLCHAIN ?= $(or $(LB1_TOOLCHAIN),toolchain)
VC8       ?= $(TOOLCHAIN)/msvc8
WINSDK6   ?= $(TOOLCHAIN)/msvc8/PlatformSDK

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

# fetch + verify the later libcmt.lib/libcpmt.lib Steam's exe was linked with, into $(TOOLCHAIN)/msvc8-runtime
steam-crt:
	python3 tools/decomp-tools/vc8/setup.py $(TOOLCHAIN) msvc8-runtime

# fetch + verify the libraries the exe links that no SDK of make vc8 has (tools/vendor.json), into $(TOOLCHAIN)
vendor:
	python3 tools/vendor.py $(TOOLCHAIN)

# link src/ and the vendors' libraries into build/LEGOBatman.exe, without anything from orig/ (tools/exe.py)
exe: vendor
	tools/exe.py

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
	tools/decomp.py new $(or $(FUNC),random) $(NAME)

# the todo functions and stubs most ready to match, and why (N=15; PLAYED=1:
# only those a play session reached)
next:
	tools/decomp.py brief --next $(N) $(if $(PLAYED),--played)

# everything known about one function before you start (FUNC=0x...)
brief:
	tools/decomp.py brief $(FUNC)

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

# fetch + verify the VC8 SP1 and RTM compilers and the August 2007 DirectX SDK into $(TOOLCHAIN)/
vc8:
	python3 tools/decomp-tools/vc8/setup.py $(TOOLCHAIN) msvc8 msvc8-rtm dxsdk
	python3 tools/decomp-tools/vc8/casefold.py $(TOOLCHAIN) src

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
	tools/decomp.py linkmap > build/linkmap.md && mv build/linkmap.md docs/linkmap.md
	tools/progress.py --refresh
	tools/decomp.py linkstat
	@if [ -f "$(ORIG)/LEGOBatmanGOG.exe" ]; then LB1_VERSION=gog EXE="$(ORIG)/LEGOBatmanGOG.exe" tools/decomp.py linkstat; \
	 else echo "refresh: no $(ORIG)/LEGOBatmanGOG.exe, tools/symbols/link-gog.tsv left as it is"; fi
	@git status --short -- tools/symbols docs/linkmap.md

# once per clone: pre-commit hook (format + match check) and submodules that
# follow pull/checkout (they stay on their pinned commits)
hooks:
	git config core.hooksPath tools/hooks
	git config submodule.recurse true

# once per clone: the hooks, the compiler and the SDKs
setup: hooks vc8

# --- ghidra: make ghidra-import, ghidra-sync, ghidra and fid -----------------
GAME_NAME   := LB1
GAME_MODULE := LEGOBATMAN
GAME_EXE    := LEGOBatman.exe
GAME_VERIFY := verify-steam
-include tools/decomp-tools/annotated/ghidra/ghidra.mk

.PHONY: all verify verify-steam refresh-gog check progress refresh hooks new next brief play play-setup hybrid steam-hybrid gog-hybrid playtest steam-crt vendor exe match match-v fmt fmt-check vc8 setup
