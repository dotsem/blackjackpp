{
  description = "blackjack++ dev shells with pinned LLVM and GCC toolchains";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs =
    { nixpkgs, ... }:
    let
      systems = [
        "aarch64-darwin"
        "x86_64-darwin"
        "aarch64-linux"
        "x86_64-linux"
      ];
      forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});
    in
    {
      devShells = forAllSystems (
        pkgs:
        let
          llvm = pkgs.llvmPackages_21;
          mkDevShell =
            stdenv: extraPackages:
            pkgs.mkShell.override { inherit stdenv; } {
              # prebuilt, so cmake skips fetching and compiling them
              buildInputs = [
                pkgs.sdl3
                pkgs.sdl3-ttf
                pkgs.gtest
              ];
              packages =
                extraPackages
                ++ [
                  pkgs.cmake
                  pkgs.ninja
                  pkgs.ccache
                  pkgs.just
                  pkgs.lefthook
                  pkgs.pkg-config
                ]
                # only for the from-source fallback: SDL3 refuses to configure on linux without at least one video backend
                ++ pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
                  pkgs.libx11
                  pkgs.libxcb
                  pkgs.libxext
                  pkgs.libxrandr
                  pkgs.libxinerama
                  pkgs.libxcursor
                  pkgs.libxi
                  pkgs.libxscrnsaver
                  pkgs.libxtst
                  pkgs.wayland
                  pkgs.wayland-scanner
                  pkgs.libxkbcommon
                  pkgs.alsa-lib
                  pkgs.libpulseaudio
                ];
            };
        in
        {
          # clang, clang-tidy and clang-format must share one LLVM major, or lint and format results drift.
          # clang-tools goes first: its wrapped clang-tidy knows the nix include paths.
          default = mkDevShell llvm.stdenv [ llvm.clang-tools pkgs.clang-tidy-sarif pkgs.sarif-fmt ];

          # second compiler for CI: gcc warns about things clang lets through, e.g. -Wmissing-field-initializers on designated initializers
          gcc = mkDevShell pkgs.gcc14Stdenv [ ];
        }
      );
    };
}
