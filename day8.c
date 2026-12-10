#include <assert.h>
#include <math.h> // naturally, compiler need to -lm to find the math lib
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEED_STR_LEN 32
#define FILE_LINE_MAX_LEN 64
#define STRCPY_BUF_MAX_LEN 512

bool parse_config(FILE *data, int *pass_start, int *pass_len, char *seed) {
    assert(data);
    int read_bytes                 = 0;
    char buffer[FILE_LINE_MAX_LEN] = { 0 };

    fgets(buffer, FILE_LINE_MAX_LEN, data);
    read_bytes = sscanf(buffer, "Seed: %s", seed);

    if (read_bytes <= 0 || read_bytes == EOF) {
        return false;
    }

    fgets(buffer, FILE_LINE_MAX_LEN, data);
    read_bytes = sscanf(buffer, "Password start: %d", pass_start);

    if (read_bytes <= 0 || read_bytes == EOF) {
        return false;
    }

    fgets(buffer, FILE_LINE_MAX_LEN, data);
    read_bytes = sscanf(buffer, "Password length: %d", pass_len);
    if (read_bytes <= 0 || read_bytes == EOF) {
        return false;
    }

    return true;
}

void str_reverse_ncpy(char *dst, const char *src, size_t n) {
    for (size_t i = 0, j = strlen(src) - 1; i < n; i++) {
        dst[i] = src[j];
        if (j == 0) {
            break;
        } else {
            j--;
        }
    }
}

void create_pass_string(const char *seed, char *dst, size_t len) {
    char buffer[STRCPY_BUF_MAX_LEN] = { 0 };
    // copy the seed str
    strncpy(dst, seed, len);

    size_t tail = strlen(dst);

    for (size_t i = 0;; i++) {
        size_t sub_len = i + 1;
        strncpy(buffer, dst + i, sub_len);
        str_reverse_ncpy(dst + tail, buffer, len - tail - 1);

        tail += sub_len;

        /* printf("dst: %s, tail = %ld\n", dst, tail); */
        if (tail > len) break;
    }
}

int reduce_offset(int seed_len, size_t offset) {
    if (offset < seed_len) {
        /* printf("%d\n", offset); */
        return offset;
    };

    offset           = offset - seed_len;
    size_t iteration = floor(sqrt(2 * offset + 0.25) + 0.5);
    size_t extra     = offset + 1 - (iteration - 1) * iteration / 2;

    /* printf("a: %d, b: %d\n", iteration, extra); */
    return reduce_offset(seed_len, 2 * iteration - extra - 1);
}

int main() {
    FILE *data = fopen("./day8.txt", "r");
    // FILE *data = fopen("./temp", "r");
    if (!data) {
        perror("fopen");
        return -1;
    }
    char seed[SEED_STR_LEN] = { 0 };
    int password_start      = 0;
    int password_length     = 0;

    parse_config(data, &password_start, &password_length, seed);
    fclose(data);

    /* printf("read file ok: seed = %s, password start = %d, len = %d\n", seed,
     password_start, password_length); */

    char *password_string =
        calloc(password_start + password_length + 1, sizeof(char));
    if (password_string == NULL) {
        perror("calloc");
        return -1;
    }
    create_pass_string(seed, password_string, password_start + password_length);

    char *part1_ans = calloc(password_length + 1, sizeof(char));
    if (part1_ans == NULL) {
        perror("calloc");
        goto clean_1;
    }
    strncpy(part1_ans, password_string + password_start - 1, password_length);
    /* puts(password_string); */
    printf("part 1 ans: %s\n", part1_ans);
    printf("part 2 ans: ");
    // for (size_t i = 0; i < password_start + password_length - 1; i++) {
    for (size_t i = password_start - 1;
         i < password_start + password_length - 1; i++) {
        // int o = reduce_offset(strlen(seed), i);
        int o = reduce_offset(strlen(seed), i + 100000000000000);
        /* printf("%d\n", o); */
        printf("%c", seed[o]);
    }
    puts("");

clean_2:
    free(part1_ans);

clean_1:
    free(password_string);
}
