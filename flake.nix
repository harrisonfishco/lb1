{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
    systems.url = "github:nix-systems/default";
    # the submodule tools/decomp-tools, which a flake doesn't see: the same version
    decomp-tools = {
      url = "github:opensagadev/decomp-tools/v47";
      flake = false;
    };
  };

  outputs =
    {
      self,
      nixpkgs,
      systems,
      decomp-tools,
    }:
    let
      eachSystem = nixpkgs.lib.genAttrs (import systems);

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
        in
        {
          inherit python wibo;
        };
    in
    {
      # nix build: LEGOBatman.exe linked from src/. nix run: play it.
      packages = eachSystem (
        system:
        let
          # nixpkgs calls every file you have to bring yourself unfree
          pkgs = import nixpkgs {
            inherit system;
            config.allowUnfreePredicate = p: nixpkgs.lib.getName p == "LEGOBatman.exe";
          };
          inherit (toolsFor pkgs) python wibo;

          # The game's art inside its exe can't be in this repository, so
          # tools/assets.py takes it out of your own copy (no code is taken).
          originalOf =
            build: sha256:
            pkgs.requireFile {
              name = "LEGOBatman.exe";
              inherit sha256;
              message = ''
                The exe needs the art in your own copy of the game (${build}'s build). Add it once:

                  nix-store --add-fixed sha256 "/path/to/the game/LEGOBatman.exe"
              '';
            };
          steam = originalOf "Steam" "sha256-+e+AHMOd+DysX5yPNbZyTNBYf432dUqWAb58NaqWBxY=";
          gog = originalOf "GOG" "sha256-mBOD2MhCqRnf7PYcr4CKJ3RcOvOfT6YZfj2oj15shC8=";

          # Microsoft's compiler and SDKs, NVIDIA's nvapi: downloaded by make
          # vc8's and make vendor's scripts, which check every file
          toolchain = pkgs.stdenvNoCC.mkDerivation {
            name = "lb1-toolchain";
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

          exeOf =
            build: original:
            pkgs.stdenvNoCC.mkDerivation {
              name = "lb1-exe-${build}";
              src = pkgs.lib.fileset.toSource {
                root = ./.;
                fileset = pkgs.lib.fileset.unions [
                  ./src
                  ./tools
                  ./orig/checksum.sha1
                ];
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
              installPhase = "install -Dm755 build/${
                pkgs.lib.optionalString (build == "gog") "gog/"
              }LEGOBatman.exe $out/bin/LEGOBatman.exe";
              dontFixup = true;
            };

          # settings: tools/play.sh help. GAME_DIR is the installed game, PLAY
          # where the test copy and the wine prefix go
          playOf =
            folder: original: exe:
            pkgs.writeShellApplication {
              name = "lb1-play";
              runtimeInputs = with pkgs; [
                wineWow64Packages.stable
                winetricks
                cabextract
                python3
              ];
              text = ''
                export GAME_DIR="''${GAME_DIR:-$PWD/game}" PLAY="''${PLAY:-$PWD/${folder}}"
                export EXE=${original} GAME_EXE=${exe}/bin/LEGOBatman.exe
                exec ${
                  pkgs.lib.fileset.toSource {
                    root = ./.;
                    fileset = pkgs.lib.fileset.unions [
                      ./tools/play.sh
                      ./tools/builds.py
                      ./orig/checksum.sha1
                    ];
                  }
                }/tools/play.sh run "$@"
              '';
            };
        in
        rec {
          default = exe;
          exe = exeOf "steam" steam;
          play = playOf "play" steam exe;
          exe-gog = exeOf "gog" gog;
          play-gog = playOf "play/gog" gog exe-gog;
        }
      );

      apps = eachSystem (system: {
        default = {
          type = "app";
          program = "${self.packages.${system}.play}/bin/lb1-play";
        };
      });

      devShells = eachSystem (
        system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
          inherit (toolsFor pkgs) python wibo;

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
              python3 # tools/builds.py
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

            # where make vc8 puts the compiler (repo-local, gitignored);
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
              p7zip # make steam-crt
              binutils # objdump/strings on PE
              objdiff
              depotdownloader
            ]);

            env = {
              ANALYZE_HEADLESS = "ghidra-analyzeHeadless";
              GHIDRA_RUN = "ghidra";
              # make ghidra compiles tools/decomp-tools/annotated/ghidra/plugin against these jars
              GHIDRA_INSTALL_DIR = "${pkgs.ghidra}/lib/ghidra";
              JAVAC = "${pkgs.openjdk25}/bin/javac";
            };
          };
        }
      );
    };
}
