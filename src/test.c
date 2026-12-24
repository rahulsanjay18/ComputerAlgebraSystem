#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "postfix.h"

/* Test runner. Exit status is 1 if any test failed. Add new tests inside runAllTestCases(). */
static int testNum = 1;
static int passed = 0;
static int failed = 0;

static void assertTrue(int condition, const char * what) {
  if (!condition) {
    printf("Test number %i failed: %s\n", testNum, what);
    failed++;
  } else {
    passed++;
  }
  testNum++;
}

/* Converts `infix` and compares to `expected`; expected == NULL means "must be rejected (NULL)". */
static void expectPostfix(const char * infix, const char * expected) {
  char * got = convertToPostfix(infix);
  char what[256];
  snprintf(what, sizeof what, "'%s' -> '%s' (expected '%s')", infix, got ? got : "(null)", expected ? expected : "(null)");
  if (expected == NULL) {
    assertTrue(got == NULL, what);
  } else {
    assertTrue(got != NULL && strcmp(got, expected) == 0, what);
  }
  free(got);
}

static void runAllTestCases() {
  /* ticket examples 1, 2, 4 exactly as written */
  expectPostfix("3+4", "3 4 +");
  expectPostfix("3-4*5", "3 4 5 * -");
  expectPostfix("3(x+7)^2", "3 x 7 + 2 ^ *");

  /* ticket example 3 says "1 x 2 * +" for 2x+1, which looks like a typo (it evaluates x*2+1 only by luck
     of operand order); the correct postfix is "2 x * 1 +". See docs/STATUS.md. */
  expectPostfix("2x+1", "2 x * 1 +");
  /* ticket example 5 starts with an unexplained '|'; without it: */
  expectPostfix("(cos(3x^2+4)+45x)/170", "3 x 2 ^ * 4 + cos 45 x * + 170 /");

  /* spaces, decimals, multi-digit numbers */
  expectPostfix(" 12.5 * 3 ", "12.5 3 *");
  /* precedence and associativity */
  expectPostfix("1-2-3", "1 2 - 3 -");
  expectPostfix("2^3^2", "2 3 2 ^ ^");
  expectPostfix("8/4/2", "8 4 / 2 /");
  expectPostfix("1+2*3", "1 2 3 * +");
  expectPostfix("(1+2)*3", "1 2 + 3 *");
  /* implicit multiplication */
  expectPostfix("2xy", "2 x * y *");
  expectPostfix("(x+1)(x-1)", "x 1 + x 1 - *");
  expectPostfix("2(3)", "2 3 *");
  expectPostfix("x cos(x)", "x x cos *");
  /* unary minus is written '|' after its operand and binds looser than ^ */
  expectPostfix("-3+4", "3 | 4 +");
  expectPostfix("-x^2", "x 2 ^ |");
  expectPostfix("2^-3", "2 3 | ^");
  expectPostfix("3*(-4)", "3 4 | *");
  expectPostfix("+5", "5");
  /* functions */
  expectPostfix("sin(x)", "x sin");
  expectPostfix("sqrt(x+1)*2", "x 1 + sqrt 2 *");
  expectPostfix("cos(sin(x))", "x sin cos");
  /* single operand */
  expectPostfix("x", "x");
  expectPostfix("((7))", "7");

  /* invalid input is rejected (NULL), never crashes */
  expectPostfix("", NULL);
  expectPostfix("   ", NULL);
  expectPostfix("3+", NULL);
  expectPostfix("*3", NULL);
  expectPostfix("(3+4", NULL);
  expectPostfix("3+4)", NULL);
  expectPostfix("3 4", NULL);
  expectPostfix("3 $ 4", NULL);
  expectPostfix("()", NULL);
  expectPostfix("cos", NULL);
  expectPostfix("1..2+3", NULL);
  expectPostfix(NULL, NULL);

  /* very long input does not overflow anything */
  char longInfix[4001];
  int n = 0;
  for (int i = 0; i < 1000; i++) n += sprintf(longInfix + n, "1+");
  strcpy(longInfix + n, "1");
  char * big = convertToPostfix(longInfix);
  assertTrue(big != NULL && strlen(big) == 4001, "1001 operands and 1000 operators -> 2001 tokens, 4001 characters");
  free(big);

  printf("Results: %i test(s) passed, %i test(s) failed\n", passed, failed);
}

int main() {
  runAllTestCases();
  return failed ? 1 : 0;
}
