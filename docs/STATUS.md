# ComputerAlgebraSystem status

## Pick up here
Dec 2026 legacy pass (Claude Sonnet). Stacked PRs: (1) infix to postfix #1, (2) postfix to tree #3.

## Decisions I made that Rahul should confirm (ticket #1)
- Ticket example 3 (`2x+1` -> `1 x 2 * +`) looks like a typo; I used the correct `2 x * 1 +`.
- Ticket example 5 starts with an unexplained `|` (`| 3 x 2 ^ * ...`). The ticket says `|` marks a unary operator, but `cos` and the parentheses are not unary minus, so I did not emit it there. Unary minus IS written `|` after its operand (`-3+4` -> `3 | 4 +`) and binds looser than `^`.
- A letter run that is not a known function name is a product of single-letter variables (`xy` = x*y); there are no multi-letter variable names.

## Verified
38 tests pass; fuzz run (300000 random strings over the grammar's alphabet) under ASan/UBSan is clean.

## Not verified
CI file never ran on GitHub. No arbitrary-precision/locale concerns were examined: numbers are kept as text.
