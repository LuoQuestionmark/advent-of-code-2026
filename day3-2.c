#include <assert.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define TREE_PER_ROW 141

bool is_tree_at_coord(const char *forest, int row, int col) {
    return forest[row * (TREE_PER_ROW + 1) + col] == '#';
}

bool is_rotate_square(const char *forest, int len, int row, int col,
                      int offset) {
    // 1st coord: (r, c) (has a tree as precondition)
    // 2nd coord: (r + l - o, c + o)
    // 3rd coord: (r - o, c + l - o)
    // 4th coord: (r + l - 2 * o, c + l)
    assert(offset < len); // avoid redundent calculation

    // if value of row too small, the square is "underflow"

    if (row - offset < 0) {
        return false;
    }

    if (row + len - offset >= TREE_PER_ROW) {
        return false;
    }

    bool t2 = is_tree_at_coord(forest, row + len - offset, col + offset);
    bool t3 = is_tree_at_coord(forest, row - offset, col + len - offset);
    bool t4 = is_tree_at_coord(forest, row + len - 2 * offset, col + len);

    /* if (t2 && t3 && t4) { */
    /* printf("l: %d r: %d c: %d o: %d\n", len, row, col, offset); */
    /* } */

    return t2 && t3 && t4;
}

int main() {
    int forest_file_fd = open("./day3.txt", O_RDONLY);
    if (forest_file_fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    char forest_buffer[142 * 142];
    int loaded = read(forest_file_fd, forest_buffer, sizeof(forest_buffer));

    if (loaded <= 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    printf("loaded %d bytes\n", loaded);

    // second part
    int result2 = 0;
    for (int row = 0; row < TREE_PER_ROW; row++) {
        for (int col = 0; col < TREE_PER_ROW; col++) {
            if (forest_buffer[row * (TREE_PER_ROW + 1) + col] != '#') continue;
            for (int len = 1;
                 len + row <= 2 * TREE_PER_ROW && len + col <= TREE_PER_ROW;
                 len++) {
                for (int offset = 0; offset < len; offset += 1) {
                    if (is_rotate_square(forest_buffer, len, row, col,
                                         offset)) {
                        result2 += 1;
                    }
                }
            }
        }
    }

    printf("square with rotation: %d\n", result2);
}
