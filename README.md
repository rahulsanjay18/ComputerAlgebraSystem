# ComputerAlgebraSystem
A CAS done in C.

## Status / how to run / what is unverified
- Build and test: `make -f make.mak check` (gcc). Run: `./cas "3(x+7)^2"` prints `3 x 7 + 2 ^ *`.
- Done: infix to postfix (ticket #1) with numbers, variables, + - * / ^, parentheses, implicit multiplication, unary minus, functions. Tested by 38 cases and a 300000-input random run under AddressSanitizer/UBSan (no crashes, no leaks).
- Postfix to expression tree (ticket #3) is in a stacked PR.
- Unverified: anything beyond the listed grammar (no multi-letter variables, no factorial, no `e`/`pi` constants); the CI file has never run on GitHub. See `docs/STATUS.md`.
