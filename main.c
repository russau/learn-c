#include "checks.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  if (argc == 2 && strcmp(argv[1], "-h") == 0) {
    printf("preflight - ask Egon how it works\n");
    return EXIT_SUCCESS;
  }
  FILE *input = stdin;
  if (argc >= 2) {
    input = fopen(argv[1], "r");
    if (input == nullptr) {
      fprintf(stderr, "Could not open input\n");
      return EXIT_FAILURE;
    }
  }

  check_summary_t summary = {0};
  char latest[5] = "NONE";
  char line[16];
  while (fgets(line, sizeof(line), input) != nullptr) {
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
  if (ferror(input)) {
    fprintf(stderr, "Could not read input\n");
    return EXIT_FAILURE;
  }
  if (input != stdin && fclose(input) == EOF) {
    fprintf(stderr, "Could not close input\n");
    return EXIT_FAILURE;
  }
  FILE *output = stdout;
  if (argc == 3) {
    output = fopen(argv[2], "w");
    if (output == nullptr) {
      fprintf(stderr, "Could not open output\n");
      return EXIT_FAILURE;
    }
  }
  if (!print_report(&summary, latest, output)) {
    fprintf(stderr, "Could not write report\n");
    if (output != stdout) {
      fclose(output);
    }
    return EXIT_FAILURE;
  }
  if (output == stdout && fflush(output) == EOF) {
    fprintf(stderr, "Could not flush output\n");
    return EXIT_FAILURE;
  }
  if (output != stdout && fclose(output) == EOF) {
    fprintf(stderr, "Could not close output\n");
    return EXIT_FAILURE;
  }
  if (launch_ready(&summary)) {
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;
}
