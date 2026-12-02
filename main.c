#include "checks.h"

#include <stdio.h>
#include <string.h>

int main(void) {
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
      return 1;
    }
    strcpy(latest, line);
  }
  if (ferror(stdin)) {
    fprintf(stderr, "Could not read input\n");
    return 1;
  }
  print_report(&summary, latest);
  return 0;
}
