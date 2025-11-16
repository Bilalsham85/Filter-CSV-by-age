#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LINE_MAX 100
#define DELIM "," // CSV delimiter

char *ifile, *ofile;
unsigned filter_age_max;
FILE *istream, *ostream;

const char USAGE[] =
    R"(filters CSV rows, keeping only those with provided maximum age %1$s max-age [input-file] [output-file]

Example:
%1$s max-age 17 input.csv output.csv
%1$s max-age 10 input.csv (outputs to stdout)
%1$s max-age 54    (inputs from stdin, outputs to stdout)
)";

void filter_stream(FILE *istream, FILE *ostream) {
  char line[LINE_MAX];
  char *fgets_return;
  char *name, *age_str;
  size_t line_no = 0;

  while ((fgets_return = fgets(line, LINE_MAX, istream)) != NULL) {
    ++line_no;

    if (fgets_return && *fgets_return != '\n') {
      if (strlen(line) > 1) {
        // Remove newline character if present
        line[strcspn(line, "\n")] =
            0; // this will be use when we intere the value from the keyboard
               // because we need to press inter
        // Assign `name` and `age_str` using `strtok`
        name = strtok(line, DELIM);
        age_str = strtok(NULL, DELIM);

        // Alternative to strtok:
        // sscanf(line, "%*[^],%d", &age);

        if (!age_str) { // if I does not find the an age it will find 0 and not
                        // 0 is 1 it will exicuse what inside if statment
          // Error message
          fprintf(stderr, "Error: Line %zu: Age missing\n", line_no);
          continue;
        }

        // Age processing
        unsigned age;
        int recognized_count = sscanf(age_str, "%d", &age);
        if (recognized_count == 1) {
          if (age <= filter_age_max) {
            // Forward input line to `ostream`
            fprintf(ostream, "%s,%s\n", name, age_str);
          }
        } else {
          // Error message
          fprintf(stderr, "Error: Line %zu: Age not recognized\n", line_no);
        }
      }
    } else {
      // Error message
      fprintf(stderr, "Error: Line %zu: Blank line\n", line_no);
      continue;
    }
  }
}

int main(int argc, char *argv[]) {
  ifile = NULL;
  ofile = NULL;

  switch (argc) {
  case 4:
    // max-age ifile ofile
    ofile = argv[3];
    // Fall through
  case 3:
    // max-age ifile
    ifile = argv[2];
    // Fall through
  case 2:
    // max-age
    if (!sscanf(argv[1], "%d", &filter_age_max)) {
      puts("first argument is not an age.");
      exit(EXIT_FAILURE);
    }
    break;
  default:
    printf(USAGE, argv[0]);
    return EXIT_SUCCESS;
  }

  if (ifile) {
    // Open `ifile` and assign it to `istream`
    istream = fopen(ifile, "r");

    // Exit program with an error message if file cannot be opened
    if (!istream) {
      fprintf(stderr, "Error: Cannot open input file '%s'\n", ifile);
      exit(EXIT_FAILURE);
    }
  } else {
    // Set `istream` if no file provided
    istream = stdin;
  }

  if (ofile) {
    // Open `ofile` and assign it to `ostream`
    ostream = fopen(ofile, "w");

    // Exit program with an error message if file cannot be opened
    if (!ostream) {
      fprintf(stderr, "Error: Cannot open output file '%s'\n", ofile);
      fclose(istream);
      exit(EXIT_FAILURE);
    }
  } else {
    // Set `ostream` if no file provided
    ostream = stdout;
  }

  filter_stream(istream, ostream);
}