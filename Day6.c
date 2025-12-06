#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/errno.h>

#define NOT_INITIALIZED (-1)
// 1024 ought to be enough for everybody, too lazy to implement dynamic arrays
#define MAX_LINES (1024)
#define MAX_NUMBERS_IN_LINE (1024)
#define MAX_LINE_STR_LEN (4 * 1024)

typedef long (*Operation)(long, long);

typedef struct ParsedLines {
    int line_count;
    char lines[MAX_LINES][MAX_LINE_STR_LEN];
} ParsedLines;

typedef struct ParsedData {
    int line_count;
    int line_length;
    long numbers[MAX_LINES][MAX_NUMBERS_IN_LINE];
    Operation operations[MAX_LINES];
} ParsedData;

void parse_file_lines(const char *filename, ParsedLines *parsed_data) {
    if (parsed_data == NULL) {
        exit(EXIT_FAILURE);
    }
    parsed_data->line_count = 0;
    memset(parsed_data->lines, '\0', sizeof(parsed_data->lines));

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("fopen error");
        exit(1);
    }

    for (int l = 0; fgets(parsed_data->lines[l], sizeof(parsed_data->lines[l]), file); l++) {
        if (strchr(parsed_data->lines[l], '\n') == NULL) {
            fprintf(stderr, "Line too long, increase buffer size\n");
            exit(EXIT_FAILURE);
        }
        parsed_data->line_count++;
    }
    fclose(file);
}

long multiply(const long a, const long b) {
    return a * b;
}

long add(const long a, const long b) {
    return a + b;
}

Operation determine_operation(const char ch) {
    if (ch == '*') {
        return multiply;
    }
    if (ch == '+') {
        return add;
    }
    fprintf(stderr, "Bad operation: %c\n", ch);
    exit(EXIT_FAILURE);
}

long parse_number_with_throw(const char *str) {
    char *endptr = NULL;
    long num = strtol(str, &endptr, 10);
    if (*endptr != '\0') {
        printf("Bad token: %s\n", str);
        exit(EXIT_FAILURE);
    }
    return num;
}

void parse_lines_for_part1(const ParsedLines *parsed_lines, ParsedData *parsed_data) {
    if (parsed_data == NULL || parsed_lines == NULL) {
        exit(EXIT_FAILURE);
    }
    parsed_data->line_length = NOT_INITIALIZED;
    parsed_data->line_count = parsed_lines->line_count;
    // memset(parsed_data->operations, , sizeof(parsed_data->operations));
    memset(parsed_data->numbers, NOT_INITIALIZED, sizeof(parsed_data->numbers));

    for (int l = 0; l < parsed_lines->line_count; l++) {
        const char *line = parsed_lines->lines[l];
        char *line_copy = strdup(line);
        char *token = strtok(line_copy, " \n\t");
        int i = 0;
        for (i = 0; token != NULL; i++) {
            if (isdigit(token[0])) {
                parsed_data->numbers[l][i] = parse_number_with_throw(token);
            } else {
                parsed_data->operations[i] = determine_operation(token[0]);
            }

            token = strtok(NULL, " \n\t");
        }
        if (parsed_data->line_length == NOT_INITIALIZED) {
            parsed_data->line_length = i;
        }
    }
}

long count_one_col(const ParsedData *parsed_data, const int col) {
    if (parsed_data == NULL) {
        exit(EXIT_FAILURE);
    }
    const Operation op = parsed_data->operations[col];
    long res = parsed_data->numbers[0][col];
    for (int r = 1; r < parsed_data->line_count - 1; r++) {
        res = op(res, parsed_data->numbers[r][col]);
    }
    return res;
}

long count_result_part1(const ParsedLines *parsed_lines) {
    if (parsed_lines == NULL) {
        exit(EXIT_FAILURE);
    }
    ParsedData *parsed_data = malloc(sizeof(ParsedData));
    parse_lines_for_part1(parsed_lines, parsed_data);

    long res = 0;
    for (int i = 0; i < parsed_data->line_length; i++) {
        res += count_one_col(parsed_data, i);
    }
    free(parsed_data);
    return res;
}

long count_result_part2(const ParsedLines *parsed_lines) {
    if (parsed_lines == NULL) {
        exit(EXIT_FAILURE);
    }
    Operation cur_operation = NULL;

    const char* ops_line = parsed_lines->lines[parsed_lines->line_count - 1];
    long total_result = 0;
    long cur_sector_res = NOT_INITIALIZED;

    for (int i = 0; ; i++) {
        if (parsed_lines->lines[0][i] == '\0') {
            total_result += cur_sector_res;
            break;
        }
        if (!isspace(ops_line[i]) && ops_line[i] != '\0') {
            if (cur_sector_res != NOT_INITIALIZED) {
                total_result += cur_sector_res;
                cur_sector_res = NOT_INITIALIZED;
            }
            cur_operation = determine_operation(ops_line[i]);
        }
        char cur_num_str[parsed_lines->line_count];
        memset(cur_num_str, '\0', sizeof(cur_num_str));
        int cur_num_idx = 0;

        for (int row = 0; row < parsed_lines->line_count - 1; row++) {
            char cur_ch = parsed_lines->lines[row][i];
            if (!isdigit(cur_ch)) {
                continue;
            }
            cur_num_str[cur_num_idx] = cur_ch;
            cur_num_idx++;
        }
        if (cur_num_str[0] == '\0') {
            // empty col, just skip
            continue;
        }
        const long num = parse_number_with_throw(cur_num_str);
        if (cur_sector_res == NOT_INITIALIZED) {
            cur_sector_res = num;
        } else {
            cur_sector_res = cur_operation(cur_sector_res, num);
        }
    }
    return total_result;
}

int main(void) {
    ParsedLines *parsed_lines = malloc(sizeof(ParsedLines));
    parse_file_lines("input.txt", parsed_lines);

    const long answer1 = count_result_part1(parsed_lines);
    printf("Answer Part 1: %ld\n", answer1);

    const long answer2 = count_result_part2(parsed_lines);
    printf("Answer Part 2: %ld\n", answer2);

    free(parsed_lines);
    return 0;
}
