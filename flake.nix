{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
    systems.url = "github:nix-systems/default";
  };

  outputs =
    {
      self,
      nixpkgs,
      systems,
    }:
    let
      eachSystem = nixpkgs.lib.genAttrs (import systems);
    in
    {
      devShells = eachSystem (
        system:
        let
          pkgs = nixpkgs.legacyPackages.${system};

          ghidra = pkgs.ghidra.withExtensions (
            e: with e; [
              reva
              ghidra-delinker-extension
              machinelearning
            ]
          );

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
              libclang # tools/permute.py
            ]
          );
        in
        {
          # make play: wine is a big download, so it lives in its own shell
          play = pkgs.mkShell {
            name = "lb1-play";
            packages = with pkgs; [
              wineWow64Packages.stable # 32-bit games on 64-bit wine, no multilib
              winetricks
              cabextract # the game's own d3dx9_35 redist cab
              python3 # tools/builds.py
              gamescope # make playtest: the game without a window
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
              curl
              llvmPackages.bintools-unwrapped # llvm-objdump/llvm-ar/llvm-undname on COFF .obj and .lib
              llvmPackages.clang-unwrapped # clangd + clang-format, unwrapped: no host headers leak into the LSP
              p7zip # tools/vc8.sh
              msitools # tools/vc8.sh
              cabextract # tools/vc8.sh, tools/dxsdk.sh
              unzip # tools/dxsdk.sh
            ]);

            # where tools/vc8.sh puts the compiler (repo-local, gitignored);
            # export LB1_TOOLCHAIN before nix develop to keep it elsewhere
            shellHook = ''
              export LB1_TOOLCHAIN="''${LB1_TOOLCHAIN:-$(git rev-parse --show-toplevel 2>/dev/null || pwd)/toolchain}"
              export VC8="$LB1_TOOLCHAIN/vc8"
              export WINSDK6="$LB1_TOOLCHAIN/winsdk6"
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
              gdb # tools/c2trace.py
              binutils # objdump/strings on PE
              objdiff
              depotdownloader
            ]);

            env = {
              ANALYZE_HEADLESS = "ghidra-analyzeHeadless";
              GHIDRA_RUN = "ghidra";
              # make ghidra compiles tools/ghidra-plugin against these jars
              GHIDRA_INSTALL_DIR = "${pkgs.ghidra}/lib/ghidra";
              JAVAC = "${pkgs.openjdk25}/bin/javac";
            };
          };
        }
      );
    };
}
