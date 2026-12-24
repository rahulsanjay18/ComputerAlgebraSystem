#ifndef POSTFIX_H
#define POSTFIX_H

/*
 * Converts an infix expression to postfix (reverse Polish) notation, tokens separated by one space.
 *
 * Supported: numbers (digits and '.'), single-letter variables, + - * / ^, parentheses,
 * implicit multiplication ("2x", "3(x+1)", "(a)(b)", "x cos(x)"), unary minus and plus,
 * and the functions sin cos tan sec csc cot asin acos atan sinh cosh tanh ln log exp sqrt abs.
 *
 * Conventions (ticket #1): unary minus is written as the token "|" AFTER its operand
 * ("-3+4" -> "3 | 4 +"); unary minus binds looser than ^ ("-x^2" -> "x 2 ^ |");
 * ^ is right associative; the other binary operators are left associative.
 *
 * Returns a newly malloc'd string that the caller must free(), or NULL if the input is
 * NULL, empty, or malformed (bad character, unbalanced parentheses, missing operand, "3 4").
 */
char * convertToPostfix(const char * infix);

#endif
