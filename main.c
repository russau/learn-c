#include "checks.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  if (argc == 2 && strcmp(argv[1], "-h") == 0) {
    printf("preflight - ask Egon how it works\n");
    return EXIT_SUCCESS;
  }
  check_summary_t summary = {0};
  char latest[5] = "NONE";
  char line[16];
  while (fgets(line, sizeof(line), stdin) != nullptr) {
    size_t length = strlen(line);
    if (length > 0 && line[length - 1] == '\n') {
      line[length - 1] = '\0';
    }
    if (!add_check(&summary, line)) {
      fprintf(stderr, "Invalid check\n");
      return EXIT_FAILURE;
    }
    strcpy(latest, line);
  }
  if (ferror(stdin)) {
    fprintf(stderr, "Could not read input\n");
    return EXIT_FAILURE;
  }
  print_report(&summary, latest);
  if (launch_ready(&summary)) {
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
}
