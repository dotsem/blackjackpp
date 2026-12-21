{
  description = "blackjack++ dev shell with a pinned LLVM toolchain";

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
        in
        {
          # clang, clang-tidy and clang-format must share one LLVM major, or lint and format results drift
          default = pkgs.mkShell.override { stdenv = llvm.stdenv; } {
            packages =
              [
                # clang-tools first: its wrapped clang-tidy knows the nix include paths
                llvm.clang-tools
                pkgs.cmake
                pkgs.ninja
                pkgs.ccache
                pkgs.just
                pkgs.pkg-config
              ]
              # SDL3 refuses to configure on linux without at least one video backend
              ++ pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
                pkgs.libx11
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
        }
      );
    };
}
