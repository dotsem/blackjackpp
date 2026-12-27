default:
    @just --list

build:
    cmake --build build 

run:
    just build && ./build/blackjack++

setup:
    cmake -B build -G Ninja \
            -DCMAKE_C_COMPILER=clang \
            -DCMAKE_CXX_COMPILER=clang++ \
            -DCMAKE_BUILD_TYPE=Debug \
            -DCMAKE_EXPORT_COMPILE_COMMANDS=1 \
            -DCMAKE_CXX_COMPILER_LAUNCHER=ccache \
            -DCMAKE_C_COMPILER_LAUNCHER=ccache
    lefthook install

test filter="*":
    cmake --build build --target unit_tests && ./build/unit_tests --gtest_filter={{filter}}

fmt:
    git ls-files '*.cpp' '*.hpp' | xargs clang-format -i

lint:
    #!/usr/bin/env bash
    set -o pipefail
    # clang-tidy-sarif skips paths containing '+' and drops check names, so strip the root and copy the name into the message
    git ls-files '*.cpp' | grep -v '_test.cpp' | xargs -n 1 -P "$(nproc)" clang-tidy -p build --quiet \
        | sed -e "s|^$PWD/||" -e 's/ \[\([^]]*\)\]$/ (\1)&/' \
        | clang-tidy-sarif | sarif-fmt

# run-clang-tidy applies fixes once at the end, parallel --fix processes would corrupt shared headers
lint-fix:
    run-clang-tidy -p build -quiet -fix '^(?!.*(_deps/|_test\.cpp)).*\.cpp$'

clean: 
    rm -rf build .cache