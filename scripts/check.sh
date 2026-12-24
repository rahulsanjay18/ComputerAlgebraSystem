#!/bin/bash
# Local gate (no GitHub Actions): tests, then tests under ASan/UBSan.
set -e
cd "$(dirname "$0")/.."
nice -n 15 make -f make.mak check
gcc -g -fsanitize=address,undefined -Iinclude -o /tmp/cas_test_asan src/test.c src/postfix.c && /tmp/cas_test_asan
