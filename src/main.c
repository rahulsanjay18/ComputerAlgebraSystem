#include <stdio.h>
#include <stdlib.h>
#include "postfix.h"

/* usage: cas "3(x+7)^2"   prints the postfix form: 3 x 7 + 2 ^ * */
int main(int argc, char ** argv) {
  if (argc != 2) {
    fprintf(stderr, "usage: %s \"infix expression\"\n", argv[0]);
    return 2;
  }
  char * postfix = convertToPostfix(argv[1]);
  if (!postfix) {
    fprintf(stderr, "not a valid expression\n");
    return 1;
  }
  printf("%s\n", postfix);
  free(postfix);
  return 0;
}
