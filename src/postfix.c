#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "postfix.h"

/* Shunting-yard algorithm with unary operators, implicit multiplication and functions. */

enum Kind { NUM, VAR, FUNC, BINOP, UNARY, LPAREN, RPAREN };

typedef struct {
  enum Kind kind;
  char text[16];   /* number text, variable letter, function name or operator character */
} Token;

static const char * FUNCTIONS[] = {"sin", "cos", "tan", "sec", "csc", "cot", "asin", "acos", "atan",
                                   "sinh", "cosh", "tanh", "ln", "log", "exp", "sqrt", "abs", NULL};

static int isFunctionName(const char * s, size_t len) {
  for (int i = 0; FUNCTIONS[i]; i++) {
    if (strlen(FUNCTIONS[i]) == len && strncmp(FUNCTIONS[i], s, len) == 0) return 1;
  }
  return 0;
}

/* higher binds tighter; unary minus (written "|") sits between * / and ^ */
static int precedence(const Token * t) {
  if (t->kind == UNARY) return 4;
  switch (t->text[0]) {
    case '+': case '-': return 1;
    case '*': case '/': return 2;
    case '^': return 5;
  }
  return 0;
}

static int rightAssociative(const Token * t) {
  return t->kind == UNARY || t->text[0] == '^';
}

/* previous token ends an operand, so a following operand/open paren means implicit multiplication */
static int endsOperand(enum Kind k) { return k == NUM || k == VAR || k == RPAREN; }

/* Splits `infix` into tokens (with implicit '*' and unary operators resolved). Returns count or -1. */
static int tokenize(const char * infix, Token * out, int max) {
  int n = 0;
  size_t i = 0;
  int havePrev = 0;
  enum Kind prev = LPAREN;

#define EMIT(K, TXT, LEN) do { \
    if (n >= max) return -1; \
    out[n].kind = (K); \
    size_t len_ = (LEN); \
    if (len_ >= sizeof out[n].text) return -1; \
    memcpy(out[n].text, (TXT), len_); out[n].text[len_] = '\0'; \
    prev = (K); havePrev = 1; n++; } while (0)

  while (infix[i]) {
    unsigned char c = (unsigned char) infix[i];
    if (isspace(c)) { i++; continue; }

    if (isdigit(c) || c == '.') {
      size_t j = i;
      int dots = 0, digits = 0;
      while (isdigit((unsigned char) infix[j]) || infix[j] == '.') {
        if (infix[j] == '.') dots++; else digits++;
        j++;
      }
      if (dots > 1 || digits == 0) return -1;
      if (havePrev && prev == RPAREN) EMIT(BINOP, "*", 1);    /* (x+1)2 */
      else if (havePrev && (prev == NUM || prev == VAR)) return -1;  /* "3 4" or "x 4" */
      EMIT(NUM, infix + i, j - i);
      i = j;
    } else if (isalpha(c)) {
      size_t j = i;
      while (isalpha((unsigned char) infix[j])) j++;
      size_t len = j - i;
      if (isFunctionName(infix + i, len)) {
        if (havePrev && endsOperand(prev)) EMIT(BINOP, "*", 1);
        EMIT(FUNC, infix + i, len);
      } else {
        /* a run of letters that is not a function is a product of single-letter variables */
        for (size_t k = 0; k < len; k++) {
          if (havePrev && endsOperand(prev)) EMIT(BINOP, "*", 1);
          EMIT(VAR, infix + i + k, 1);
        }
      }
      i = j;
    } else if (c == '(') {
      if (havePrev && endsOperand(prev)) EMIT(BINOP, "*", 1);
      EMIT(LPAREN, "(", 1);
      i++;
    } else if (c == ')') {
      EMIT(RPAREN, ")", 1);
      i++;
    } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
      int unaryPosition = !havePrev || !endsOperand(prev);
      if (unaryPosition) {
        if (c == '+') { i++; continue; }          /* unary plus changes nothing */
        if (c != '-') return -1;                  /* "*3", "(/2)" */
        EMIT(UNARY, "|", 1);
      } else {
        EMIT(BINOP, infix + i, 1);
      }
      i++;
    } else {
      return -1;   /* unknown character */
    }
  }
  return n;
#undef EMIT
}

char * convertToPostfix(const char * infix) {
  if (infix == NULL) return NULL;
  size_t inLen = strlen(infix);
  /* every character yields at most one token plus one implicit '*' */
  int maxTokens = (int) (2 * inLen + 2);
  Token * tokens = malloc(sizeof(Token) * maxTokens);
  Token * stack = malloc(sizeof(Token) * maxTokens);
  Token * output = malloc(sizeof(Token) * maxTokens);
  char * result = NULL;
  if (!tokens || !stack || !output) goto done;

  int n = tokenize(infix, tokens, maxTokens);
  if (n <= 0) goto done;

  int sp = 0, op = 0;
  int expectOperand = 1;   /* state check: operands and operators must alternate */
  for (int i = 0; i < n; i++) {
    Token * t = &tokens[i];
    switch (t->kind) {
      case NUM: case VAR:
        if (!expectOperand) goto done;
        output[op++] = *t;
        expectOperand = 0;
        break;
      case FUNC:
        if (!expectOperand) goto done;
        if (i + 1 >= n || tokens[i + 1].kind != LPAREN) goto done;   /* "cos" without "(" */
        stack[sp++] = *t;
        break;
      case LPAREN:
        if (!expectOperand) goto done;
        stack[sp++] = *t;
        break;
      case UNARY:
        if (!expectOperand) goto done;
        stack[sp++] = *t;   /* prefix operator: never pops anything */
        break;
      case BINOP:
        if (expectOperand) goto done;
        while (sp > 0 && stack[sp - 1].kind != LPAREN && stack[sp - 1].kind != FUNC &&
               (precedence(&stack[sp - 1]) > precedence(t) ||
                (precedence(&stack[sp - 1]) == precedence(t) && !rightAssociative(t)))) {
          output[op++] = stack[--sp];
        }
        stack[sp++] = *t;
        expectOperand = 1;
        break;
      case RPAREN: {
        if (expectOperand) goto done;   /* "()" or "(3+)" */
        while (sp > 0 && stack[sp - 1].kind != LPAREN) output[op++] = stack[--sp];
        if (sp == 0) goto done;         /* unmatched ')' */
        sp--;                           /* drop the '(' */
        if (sp > 0 && stack[sp - 1].kind == FUNC) output[op++] = stack[--sp];
        break;
      }
    }
  }
  if (expectOperand) goto done;         /* ends with an operator */
  while (sp > 0) {
    if (stack[sp - 1].kind == LPAREN) goto done;   /* unmatched '(' */
    output[op++] = stack[--sp];
  }

  size_t total = 1;
  for (int i = 0; i < op; i++) total += strlen(output[i].text) + 1;
  result = malloc(total);
  if (!result) goto done;
  result[0] = '\0';
  for (int i = 0; i < op; i++) {
    if (i > 0) strcat(result, " ");
    strcat(result, output[i].text);
  }

done:
  free(tokens);
  free(stack);
  free(output);
  return result;
}
