#include <assert.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int count_square(const char *forest, int side_len, int row_offset,
                 int col_offset) {
    int ret = 0;

    bool t1 = forest[row_offset * 142 + col_offset] == '#';
    bool t2 = forest[row_offset * 142 + col_offset + side_len] == '#';
    bool t3 = forest[(row_offset + side_len) * 142 + col_offset] == '#';
    bool t4 =
        forest[(row_offset + side_len) * 142 + col_offset + side_len] == '#';

    if (t1 && t2 && t3 && t4) {
        ret += 1;
    }

    return ret;
}

int main() {
    int forest_file_fd = open("./day3.txt", O_RDONLY);
    if (forest_file_fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    char forest_buffer[144 * 144];
    int loaded = read(forest_file_fd, forest_buffer, sizeof(forest_buffer));

    if (loaded <= 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    printf("loaded %d bytes\n", loaded);

    // first part
    int result1 = 0;
    for (int row = 0; row < 140; row++) {
        for (int col = 0; col < 140; col++) {
            if (forest_buffer[row * 142 + col] != '#') continue;
            for (int len = 1; len + row <= 141 && len + col <= 141; len++) {
                result1 += count_square(forest_buffer, len, row, col);
            }
        }
    }
    printf("square: %d\n", result1);
}
