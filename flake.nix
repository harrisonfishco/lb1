{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
    # tools/decomp-tools is pinned once, as a git submodule: this has nix
    # (2.27 or later) put it into the flake's source
    self.submodules = true;
  };

  outputs =
    { self, nixpkgs }:
    let
      # wibo, which runs VC8, is an x86 Linux binary
      system = "x86_64-linux";

      # nix fetches github:opensagadev/lb1 as a tarball, which has no
      # submodules (NixOS/nix#14982): then take them with git, at the same commit
      decomp-tools =
        if builtins.pathExists ./tools/decomp-tools/vc8 then
          ./tools/decomp-tools
        else if self ? rev then
          (builtins.fetchGit {
            url = "https://github.com/opensagadev/lb1";
            inherit (self) rev;
            submodules = true;
            shallow = true;
          }).outPath
          + "/tools/decomp-tools"
        else
          throw "tools/decomp-tools is empty: run git submodule update --init tools/decomp-tools";

      # what the dev shells and the packages share
      toolsFor =
        pkgs:
        let
          # nixpkgs wibo is 0.6.14 and cannot run VC8 (missing kernel32 stubs);
          # upstream builds need network at build time, so take the
          # static release binary. See docs/toolchain.md.
          wibo = pkgs.stdenvNoCC.mkDerivation {
            pname = "wibo";
            version = "1.3.0";
            src = pkgs.fetchurl {
              url = "https://github.com/decompals/wibo/releases/download/1.3.0/wibo-i686";
              hash = "sha256-DIRRDxjTI2dx0xhlkAs8+ZkRVB8cLNoolfm+KHyr4ZE=";
            };
            dontUnpack = true;
            installPhase = "install -Dm755 $src $out/bin/wibo";
          };

          python = pkgs.python3.withPackages (
            p: with p; [
              pefile
              lief
              capstone
              libclang # tools/decomp-tools
            ]
          );
          # Microsoft's compiler and SDKs, NVIDIA's nvapi: downloaded by make
          # vc8's and make vendor's scripts, which check every file. The pins
          # are in the name: else a changed pin would leave the old files in the
          # store in use, their outputHash being the same
          toolchain = pkgs.stdenvNoCC.mkDerivation {
            name = "lb1-toolchain-${
              builtins.substring 0 8 (
                builtins.hashString "sha256" (
                  builtins.readFile (decomp-tools + "/vc8/toolchain.json") + builtins.readFile ./tools/vendor.json
                )
              )
            }";
            src = pkgs.lib.fileset.toSource {
              root = ./tools;
              fileset = pkgs.lib.fileset.unions [
                ./tools/vendor.py
                ./tools/vendor.json
              ];
            };
            nativeBuildInputs = [
              python
              pkgs.gitMinimal
              pkgs.p7zip
              pkgs.cacert
            ];
            buildPhase = ''
              rm -rf decomp-tools
              cp -r ${decomp-tools} decomp-tools
              python3 decomp-tools/vc8/setup.py $out msvc8 msvc8-rtm dxsdk
              python3 vendor.py $out
            '';
            dontInstall = true;
            dontFixup = true;
            outputHashMode = "recursive";
            outputHash = "sha256-W5aYTsvWhVjmJwshoAPRIYIvxHFKnHnH0n1Qa4sxq/M=";
          };
        in
        {
          inherit python wibo toolchain;
        };
    in
    {
      # nix build: LEGOBatman.exe linked from src/. nix run: play it.
      packages.${system} =
        let
          # nixpkgs calls every file you have to bring yourself unfree
          pkgs = import nixpkgs {
            inherit system;
            config.allowUnfreePredicate = p: nixpkgs.lib.getName p == "LEGOBatman.exe";
          };
          inherit (toolsFor pkgs) python wibo toolchain;

          # The game's art inside its exe can't be in this repository, so
          # tools/assets.py takes it out of your own copy (no code is taken).
          original = pkgs.requireFile {
            name = "LEGOBatman.exe";
            sha256 = "sha256-mBOD2MhCqRnf7PYcr4CKJ3RcOvOfT6YZfj2oj15shC8=";
            message = ''
              The exe needs the art in your own copy of the game, GOG's. Add it once:

                nix-store --add-fixed sha256 "/path/to/the game/LEGOBatman.exe"
            '';
          };

          exe = pkgs.stdenvNoCC.mkDerivation {
            name = "lb1-exe";
            src = pkgs.lib.fileset.toSource {
              root = ./.;
              # all but what only people, the site and CI read, so that a new
              # file the build needs is there without being named
              fileset = pkgs.lib.fileset.difference ./. (
                pkgs.lib.fileset.unions [
                  ./.github
                  ./brain
                  ./docs
                  ./site
                  (pkgs.lib.fileset.maybeMissing ./matching.json)
                  (pkgs.lib.fileset.maybeMissing ./tools/decomp-tools) # copied below
                  (pkgs.lib.fileset.fileFilter (f: f.hasExt "md") ./.)
                ]
              );
            };
            nativeBuildInputs = [
              python
              wibo
              pkgs.gitMinimal # tools/match.py asks it which files there are
              pkgs.p7zip
              pkgs.llvmPackages.bintools-unwrapped
            ];
            buildPhase = ''
              rm -rf tools/decomp-tools
              cp -r --no-preserve=mode ${decomp-tools} tools/decomp-tools
              cp -r --no-preserve=mode ${toolchain} toolchain
              python3 tools/decomp-tools/vc8/casefold.py toolchain src
              ln -s ${original} orig/LEGOBatman.exe
              python3 tools/exe.py
            '';
            installPhase = "install -Dm755 build/LEGOBatman.exe $out/bin/LEGOBatman.exe";
            dontFixup = true;
          };

          # settings: tools/play.sh help. GAME_DIR is the installed game, PLAY
          # where the test copy and the wine prefix go
          play = pkgs.writeShellApplication {
            name = "lb1-play";
            runtimeInputs = with pkgs; [
              wineWow64Packages.stable
              winetricks
              cabextract
            ];
            text = ''
              export GAME_DIR="''${GAME_DIR:-$PWD/game}" PLAY="''${PLAY:-$PWD/play}"
              export EXE=${original} GAME_EXE=${exe}/bin/LEGOBatman.exe
              exec ${
                pkgs.lib.fileset.toSource {
                  root = ./.;
                  fileset = pkgs.lib.fileset.unions [
                    ./tools/play.sh
                    ./orig/checksum.sha1
                  ];
                }
              }/tools/play.sh run "$@"
            '';
          };
        in
        {
          inherit exe play;
          default = exe;
        };

      apps.${system}.default = {
        type = "app";
        program = "${self.packages.${system}.play}/bin/lb1-play";
        meta.description = "play the exe linked from src/ under wine";
      };

      devShells.${system} =
        let
          pkgs = nixpkgs.legacyPackages.${system};
          inherit (toolsFor pkgs) python wibo toolchain;

          ghidra = pkgs.ghidra.withExtensions (
            e: with e; [
              reva
              ghidra-delinker-extension
              machinelearning
            ]
          );
        in
        {
          # tools/play.sh: wine is a big download, so it lives in its own shell
          play = pkgs.mkShell {
            name = "lb1-play";
            packages = with pkgs; [
              wineWow64Packages.stable # 32-bit games on 64-bit wine, no multilib
              winetricks
              cabextract # the game's own d3dx9_35 redist cab
              gamescope # tools/playtest.py: the game without a window
            ];
          };

          # what make check, make fmt-check and the toolchain scripts need, and
          # nothing else: CI uses this one (.github/workflows/check.yml)
          ci = pkgs.mkShell {
            name = "lb1-ci";

            packages = [
              python
              wibo
            ]
            ++ (with pkgs; [
              gnumake
              git # make vc8
              llvmPackages.bintools-unwrapped # llvm-objdump/llvm-ar/llvm-undname on COFF .obj and .lib
              llvmPackages.clang-unwrapped # clangd + clang-format, unwrapped: no host headers leak into the LSP
            ]);

            # where the compiler is (repo-local, gitignored);
            # export LB1_TOOLCHAIN before nix develop to keep it elsewhere
            shellHook = ''
              export LB1_TOOLCHAIN="''${LB1_TOOLCHAIN:-$(git rev-parse --show-toplevel 2>/dev/null || pwd)/toolchain}"
              export VC8="$LB1_TOOLCHAIN/msvc8"
              export WINSDK6="$LB1_TOOLCHAIN/msvc8/PlatformSDK"
              export DXSDK="$LB1_TOOLCHAIN/dxsdk"
            '';
          };

          default = pkgs.mkShell {
            name = "lb1";
            inputsFrom = [ self.devShells.${system}.ci ];

            packages = [
              ghidra
            ]
            ++ (with pkgs; [
              file
              gdb # tools/decomp.py c2trace
              binutils # objdump/strings on PE
              objdiff
              openssl # tools/alfred.py signs in with it
              p7zip # tools/shaders.py (make exe)
            ]);

            # a checkout without a toolchain gets nix build's, as a writable
            # copy with make vc8's case links: clangd needs both. CI's shell
            # doesn't: it keeps the toolchain it cached (make vc8)
            shellHook = ''
              root=$(git rev-parse --show-toplevel 2>/dev/null || pwd)
              if [ -f "$root/tools/match.py" ] && [ ! -e "$LB1_TOOLCHAIN" ]; then
                echo "lb1: copying the compiler and the SDKs to $LB1_TOOLCHAIN" >&2
                new="$LB1_TOOLCHAIN.$$"
                mkdir -p "$(dirname "$new")" &&
                  cp -r --no-preserve=mode ${toolchain} "$new" &&
                  python3 ${decomp-tools}/vc8/casefold.py "$new" "$root/src" >&2 &&
                  mv -T "$new" "$LB1_TOOLCHAIN" ||
                  rm -rf "$new"
              fi
            '';

            env = {
              ANALYZE_HEADLESS = "ghidra-analyzeHeadless";
              GHIDRA_RUN = "ghidra";
              # make ghidra compiles tools/decomp-tools/annotated/ghidra/plugin against these jars
              GHIDRA_INSTALL_DIR = "${pkgs.ghidra}/lib/ghidra";
              JAVAC = "${pkgs.openjdk25}/bin/javac";
            };
          };
        };
    };
}
