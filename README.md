# blackjack++

A blackjack game in C++23 with SDL3.

## Requirements

- [Nix](https://nixos.org/download/) with flakes enabled
- [direnv](https://direnv.net/) (recommended), so the dev shell loads when you `cd` into the repo

Everything else (compilers, CMake, Ninja, ccache, just, clang-tidy, clang-format, and the X11/Wayland/audio libraries SDL3 needs on Linux) comes from the dev shell in [flake.nix](flake.nix). Do not use a system compiler: CI only builds with the toolchains pinned there, and different compilers emit different warnings (the build uses `-Werror`).

SDL3, SDL3_ttf and GoogleTest also come prebuilt from the dev shell. If CMake can't find them, it fetches and builds the versions tagged in [CMakeLists.txt](CMakeLists.txt) instead.

## Dev shells

| Shell | Command | Toolchain | Use for |
|---|---|---|---|
| `default` | `nix develop` | LLVM 21 (clang, clangd, clang-tidy, clang-format) | everyday development |
| `gcc` | `nix develop .#gcc` | GCC 14 | reproducing the GCC CI job (Linux only) |

With direnv, run `direnv allow` once and the `default` shell loads automatically.

The `gcc` shell can't build the project on macOS: SDL3 needs Objective-C ARC there, which GCC doesn't support. On macOS, GCC failures only show up in CI.

## Setup

```sh
direnv allow        
just setup          
just run   # or just build
```

### Switching compilers

CMake stores the compiler the first time it configures a build directory and never re-checks it. If `build/` was configured outside the dev shell, it keeps using that compiler even after you enter the shell. Start fresh:

```sh
just clean && just setup
```

To check which compiler `build/` uses:

```sh
grep CMAKE_CXX_COMPILER: build/CMakeCache.txt   # should point into /nix/store
```

## Commands

| Command | What it does |
|---|---|
| `just setup` | configure `build/` (Debug, Ninja, ccache, `compile_commands.json`) |
| `just build` | build all targets |
| `just run` | build and run the game |
| `just test [filter]` | build and run unit tests, optionally with a GoogleTest filter, e.g. `just test 'Hand*'` |
| `just fmt` | format all sources with clang-format |
| `just lint` | run clang-tidy on non-test sources |
| `just lint-fix` | same, applying fixes |
| `just clean` | remove `build/` and `.cache/` |

## Editor (VS Code)

The project uses the [clangd extension](https://marketplace.visualstudio.com/items?itemName=llvm-vs-code-extensions.vscode-clangd). clangd reads `build/compile_commands.json`, so run `just setup` first.

clangd **must run from the dev shell**. The compile commands point at the nix compiler wrapper, which adds the libc++ include path at compile time, so that path isn't in the commands themselves. A clangd from outside the shell (e.g. `/usr/bin/clangd`) can't find the standard library and reports errors such as:

```
'cstdint' file not found
Use of undeclared identifier 'std'
```

Fix: install the [direnv extension](https://marketplace.visualstudio.com/items?itemName=mkhl.direnv) and reload the window. VS Code then loads the dev shell from `.envrc`, and `clangd` resolves to the LLVM 21 version from the flake, the same version as clang-tidy and clang-format.

If the Microsoft C/C++ extension (`ms-vscode.cpptools`) is installed, disable its IntelliSense to avoid duplicate diagnostics:

```json
"C_Cpp.intelliSenseEngine": "disabled"
```

## Warnings

- The `warnings` target in [CMakeLists.txt](CMakeLists.txt) adds `-Wall -Wextra -Wpedantic -Werror`. Link it into every first-party target (`target_link_libraries(<target> PRIVATE warnings)`).
- Do not set `CMAKE_CXX_FLAGS` globally: it would also apply `-Werror` to the fetched dependencies (SDL3, harfbuzz, GoogleTest), which don't build cleanly under it.
- Third-party warnings (mostly from SDL_ttf's vendored harfbuzz) show up in the build output and can be ignored.
- Give every aggregate member a default initializer (`Hand hand{};`, not `Hand hand;`). Clang and GCC both report designated initializers that leave out a member without one (`-Wmissing-designated-field-initializers` / `-Wmissing-field-initializers`).

## Git hooks

[.lefthook.yaml](.lefthook.yaml) runs clang-format and clang-tidy on staged files before each commit. [lefthook](https://github.com/evilmartians/lefthook) comes with the dev shell.
It is enabled on running `just setup`. You can also set it up manually:

```sh
lefthook install
```

## CI

| Workflow | Runs |
|---|---|
| [build-test.yaml](.github/workflows/build-test.yaml) | build and unit tests, once in the `default` shell (clang) and once in the `gcc` shell |
| [lint-format.yaml](.github/workflows/lint-format.yaml) | clang-format check and clang-tidy, in the `default` shell |

Both use the same flake as local development, so a clean local build in the dev shell matches the clang CI job.
