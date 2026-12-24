# ComputerAlgebraSystem traps
- `src/*.c` and `include/*.h` start with a UTF-8 byte order mark in some files; gcc copes, but editors may show a stray character.
- `convertToPostfix` returns malloc'd memory: the caller frees (the original stub returned a string literal).
- Test files `src/test.c` and `src/main.c` are excluded from `COMMON_SRCS` in `make.mak`; any new `.c` in `src/` is picked up automatically.
