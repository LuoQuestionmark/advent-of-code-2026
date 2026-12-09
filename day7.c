/* Yet another puzzle involving text processing; last time I did it in Python,
 * this one will be done in C. */

#include <assert.h>
#include <regex.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

enum info_t_e {
    INFO_EXACT,
    INFO_FROM_TO,
    INFO_BETWEEN
};

typedef struct info_s info_t;
struct info_s {
    enum info_t_e type;
    long ids[3];
    int x_coord, y_coord;
    int x_offset, y_offset;
};

static long letter_to_long(char *letters) {
    assert(strlen(letters) <= 8);
    long val = 0;
    for (int i = 0; i < strlen(letters); i++) {
        val = val * 32 + letters[i];
    }

    return val;
}

static int compile_reg_patterns(regex_t *regs) {
    assert(regs != NULL);

    int ret = 0;

    // ret = regcomp(regs + 0, "([A-Z]+) is at .*", REG_EXTENDED);
    ret = regcomp(regs + 0, "([A-Z]+) is at ([0-9]+),([0-9]+)", REG_EXTENDED);
    if (ret != 0) return ret;

    ret = regcomp(regs + 1,
                  "([A-Z]+) is ([\\+-][0-9]+),([\\+-][0-9]+) from ([A-Z]+)",
                  REG_EXTENDED);
    if (ret != 0) return ret;

    ret = regcomp(regs + 2, "([A-Z]+) is between ([A-Z]+) and ([A-Z]+)",
                  REG_EXTENDED);

    return ret;
}

static bool parse_line(regex_t *patterns, const char *line, info_t *info_cell) {
    /* printf("line: %s, data can be put at %p\n", line, info_cell); */
    assert(patterns);
    assert(line);
    assert(info_cell);

    regmatch_t pmatch[5] = { 0 };

    int fst_result = regexec(patterns, line, 4, pmatch, 0);
    if (fst_result != REG_NOERROR && fst_result != REG_NOMATCH) {
        char err_msg[256] = { 0 };
        regerror(fst_result, patterns, err_msg, sizeof(err_msg));
        fputs(err_msg, stderr);
        return false;
    }
    if (fst_result == REG_NOERROR) {
        char id[8] = { 0 };
        strncpy(id, line + pmatch[1].rm_so, pmatch[1].rm_eo - pmatch[1].rm_so);

        int x, y;
        char buffer[8] = { 0 };
        strncpy(buffer, line + pmatch[2].rm_so,
                pmatch[2].rm_eo - pmatch[2].rm_so);
        x = atoi(buffer);

        memset(buffer, 0, sizeof(buffer));
        strncpy(buffer, line + pmatch[3].rm_so,
                pmatch[3].rm_eo - pmatch[3].rm_so);
        y = atoi(buffer);

        // printf("1: %s %d %d\n", id, x, y);
        info_cell->type    = INFO_EXACT;
        info_cell->ids[0]  = letter_to_long(id);
        info_cell->x_coord = x;
        info_cell->y_coord = y;
        return true;
    }

    int snd_result = regexec(patterns + 1, line, 5, pmatch, 0);
    if (snd_result != REG_NOERROR && snd_result != REG_NOMATCH) {
        char err_msg[256] = { 0 };
        regerror(snd_result, patterns + 1, err_msg, sizeof(err_msg));
        fputs(err_msg, stderr);
        return false;
    }
    if (snd_result == REG_NOERROR) {
        char id1[8] = { 0 }, id2[8] = { 0 };
        strncpy(id1, line + pmatch[1].rm_so, pmatch[1].rm_eo - pmatch[1].rm_so);
        strncpy(id2, line + pmatch[4].rm_so, pmatch[4].rm_eo - pmatch[4].rm_so);

        int x, y;
        char buffer[8] = { 0 };
        strncpy(buffer, line + pmatch[2].rm_so,
                pmatch[2].rm_eo - pmatch[2].rm_so);
        x = atoi(buffer);

        memset(buffer, 0, sizeof(buffer));
        strncpy(buffer, line + pmatch[3].rm_so,
                pmatch[3].rm_eo - pmatch[3].rm_so);
        y = atoi(buffer);

        // printf("2: %s %s %d %d\n", id1, id2, x, y);
        info_cell->type     = INFO_FROM_TO;
        info_cell->ids[0]   = letter_to_long(id1);
        info_cell->ids[1]   = letter_to_long(id2);
        info_cell->x_offset = x;
        info_cell->y_offset = y;
        return true;
    }

    int trd_result = regexec(patterns + 2, line, 4, pmatch, 0);
    if (trd_result != REG_NOERROR && trd_result != REG_NOMATCH) {
        char err_msg[256] = { 0 };
        regerror(trd_result, patterns + 2, err_msg, sizeof(err_msg));
        fputs(err_msg, stderr);
        return false;
    }
    if (trd_result == REG_NOERROR) {
        char id1[8] = { 0 }, id2[8] = { 0 }, id3[8] = { 0 };
        strncpy(id1, line + pmatch[1].rm_so, pmatch[1].rm_eo - pmatch[1].rm_so);
        strncpy(id2, line + pmatch[2].rm_so, pmatch[2].rm_eo - pmatch[2].rm_so);
        strncpy(id3, line + pmatch[3].rm_so, pmatch[3].rm_eo - pmatch[3].rm_so);

        // printf("3: %s %s %s\n", id1, id2, id3);
        info_cell->type   = INFO_BETWEEN;
        info_cell->ids[0] = letter_to_long(id1);
        info_cell->ids[1] = letter_to_long(id2);
        info_cell->ids[2] = letter_to_long(id3);
        return true;
    }

    fprintf(stderr, "fail to parse line %s\n", line);

    return true;
}

static info_t *get_cell_start_with_id(info_t *coordination_info,
                                      size_t info_size, long id) {
    for (size_t i = 0; i < info_size; i++) {
        info_t *current = coordination_info + i;

        if (current->ids[0] == id) {
            return current;
        }
    }

    return NULL;
}

static bool evaluate(info_t *coordination_info, size_t info_size,
                     info_t *current) {
    // printf("visiting node of type %d, head id = %ld\n", current->type,
    //        current->ids[0]);

    info_t *left_child, *right_child;
    bool ok = false;

    switch (current->type) {
    case INFO_EXACT:
        return true;
    case INFO_FROM_TO:
        left_child = get_cell_start_with_id(coordination_info, info_size,
                                            current->ids[1]);
        if (left_child == NULL) return false;

        ok = evaluate(coordination_info, info_size, left_child);
        if (!ok) return false;

        current->x_coord = left_child->x_coord + current->x_offset;
        current->y_coord = left_child->y_coord + current->y_offset;
        return true;

    case INFO_BETWEEN:
        left_child  = get_cell_start_with_id(coordination_info, info_size,
                                             current->ids[1]);
        right_child = get_cell_start_with_id(coordination_info, info_size,
                                             current->ids[2]);
        if (left_child == NULL || right_child == NULL) return false;

        ok = evaluate(coordination_info, info_size, left_child);
        if (!ok) return false;

        ok = evaluate(coordination_info, info_size, right_child);
        if (!ok) return false;

        current->x_coord = (left_child->x_coord + right_child->x_coord) / 2;
        current->y_coord = (left_child->y_coord + right_child->y_coord) / 2;
        return true;
    }
}

static void find_shovel(info_t *coordination_info, size_t info_size, int *x,
                        int *y) {
    size_t next_cell_index = 0;

    const long shovel_index = letter_to_long("SHOVEL");

    info_t *shovel_cell =
        get_cell_start_with_id(coordination_info, info_size, shovel_index);

    if (shovel_cell == NULL) {
        fputs("cannot find cell info related to shovel", stderr);
        return;
    }

    bool ok = evaluate(coordination_info, info_size, shovel_cell);
    if (!ok) {
        fputs("cannot find cell info to reveal shovel location", stderr);
        return;
    } else {
        *x = shovel_cell->x_coord;
        *y = shovel_cell->y_coord;
    }
}

static void find_giant_X(info_t *coordination_info, size_t info_size) {
    size_t next_cell_index = 0;

    FILE *map = fopen("day7_map.txt", "w");
    if (map == NULL) {
        perror("fopen");
        return;
    }

    info_t *cell = NULL;
    for (int i = 0; i < info_size; i++) {
        info_t *current = coordination_info + i;
        bool ok         = evaluate(coordination_info, info_size, current);
        if (!ok) continue;

        fprintf(map, "%d, %d\n", current->x_coord, current->y_coord);
    }

    fclose(map);
}

int main() {
    int ret    = 0;
    FILE *data = fopen("./day7.txt", "r");
    if (data == NULL) {
        perror("fopen");
        return -1;
    }

    // first pass, just to get the number of lines to deal with
    int number_of_lines = 0;
    char buffer[512]    = { 0 };
    while (fgets(buffer, sizeof(buffer), data)) {
        number_of_lines += 1;
    }
    printf("read a total of %d lines\n", number_of_lines);

    // before second pass, alloc mem
    info_t *coordination_info = calloc(number_of_lines, sizeof(info_t));
    if (coordination_info == NULL) {
        perror("calloc");
        ret = -1;
        goto close_file;
    }

    // and prepare regex
    regex_t reg_pattern[3] = { 0 };
    int reg_state          = compile_reg_patterns(reg_pattern);
    if (reg_state != 0) {
        char err_msg[128] = { 0 };
        regerror(reg_state, NULL, err_msg, sizeof(err_msg));
        fputs(err_msg, stderr);
    }

    // second pass
    rewind(data);
    for (size_t offset = 0; fgets(buffer, sizeof(buffer), data); offset++) {
        parse_line(reg_pattern, buffer, coordination_info + offset);
    }

    // filter through the list of data
    int x = 0;
    int y = 0;
    find_shovel(coordination_info, number_of_lines, &x, &y);
    printf("part 1, (%d,%d)\n", x, y);
    find_giant_X(coordination_info, number_of_lines);

free_info_cells:
    free(coordination_info);

free_reg_patterns:
    for (int i = 0; i < 3; i++) {
        regfree(reg_pattern + i);
    }

close_file:
    fclose(data);

    return ret;
}
