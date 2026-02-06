#include "../include/gameboard.h"
#include <ncurses.h>
#include <stdlib.h>

int board_index(int x, int y, GAMEBOARD *board) {

    int index = (y * board->width) + x;

    return index;
}

void init_board(GAMEBOARD *board, int row, int col, int border_size) {

    board->height = row - 2 * border_size;
    board->width = col - 2 * border_size;
    board->num_cells = board->height * board->width;
    board->border_size = border_size;
    board->cells = malloc(sizeof(CELL) * board->num_cells);

    int i, j;

    for (i = border_size; i < row - border_size; i++) {
        for (int j = border_size; j < col - border_size; j++) {
            int x = j - border_size;
            int y = i - border_size;

            int index = board_index(x, y, board);

            int rand = random() % 3;

            if (rand == 0) {
                board->cells[index].c_state = LIVE;
            } else {
                board->cells[index].c_state = DEAD;
            }

            board->cells[index].x = x;
            board->cells[index].y = y;
            board->cells[index].n_state = DEAD;
        }
    }
}

void draw_baord(GAMEBOARD board) {

    for (int i = 0; i < board.num_cells; i++) {
        if (board.cells[i].c_state == LIVE) {
            mvaddch(board.cells[i].y + board.border_size,
                    board.cells[i].x + board.border_size, '#');
        } else {
            mvaddch(board.cells[i].y + board.border_size,
                    board.cells[i].x + board.border_size, ' ');
        }
    }
}

void next_board(GAMEBOARD *board) {

    for (int i = 0; i < board->num_cells; i++) {
        int num_neighbors = neighbors(i, *board);
        if (board->cells[i].c_state == LIVE) {
            if (num_neighbors < 2) {
                board->cells[i].n_state = DEAD;
            } else if (num_neighbors > 3) {
                board->cells[i].n_state = DEAD;
            } else {
                board->cells[i].n_state = LIVE;
            }
        } else {
            if (num_neighbors == 3) {
                board->cells[i].n_state = LIVE;
            } else {
                board->cells[i].n_state = DEAD;
            }
        }
    }
}

void update_board(GAMEBOARD *board) {
    for (int i = 0; i < board->num_cells; i++) {
        board->cells[i].c_state = board->cells[i].n_state;
    }
}

int neighbors(int index, GAMEBOARD board) {

    int x = board.cells[index].x;
    int y = board.cells[index].y;

    int top = 0;
    int bottom = 0;
    int left = 0;
    int right = 0;
    int top_l = 0;
    int top_r = 0;
    int bot_l = 0;
    int bot_r = 0;

    // figure out which neighbors are in bounds
    if (x == 0) {
        left = 1;
        top_l = 1;
        bot_l = 1;
    }

    if (y == 0) {
        top = 1;
        top_l = 1;
        top_r = 1;
    }

    if (x == board.width) {
        right = 1;
        top_r = 1;
        bot_r = 1;
    }

    if (y == board.height) {
        bottom = 1;
        bot_l = 1;
        bot_r = 1;
    }

    int n_x, n_y;
    int n_index;
    int num_neighbors = 0;

    if (top == 0) {
        n_y = y - 1;
        n_index = board_index(x, n_y, &board);
        if (board.cells[n_index].c_state == LIVE) {
            num_neighbors++;
        }
    }

    if (bottom == 0) {
        n_y = y + 1;
        n_index = board_index(x, n_y, &board);
        if (board.cells[n_index].c_state == LIVE) {
            num_neighbors++;
        }
    }

    if (left == 0) {
        n_x = x - 1;
        n_index = board_index(n_x, y, &board);
        if (board.cells[n_index].c_state == LIVE) {
            num_neighbors++;
        }
    }

    if (right == 0) {
        n_x = x + 1;
        n_index = board_index(n_x, y, &board);
        if (board.cells[n_index].c_state == LIVE) {
            num_neighbors++;
        }
    }

    if (top_l == 0) {
        n_x = x - 1;
        n_y = y - 1;
        n_index = board_index(n_x, n_y, &board);
        if (board.cells[n_index].c_state == LIVE) {
            num_neighbors++;
        }
    }

    if (top_r == 0) {
        n_x = x + 1;
        n_y = y - 1;
        n_index = board_index(n_x, n_y, &board);
        if (board.cells[n_index].c_state == LIVE) {
            num_neighbors++;
        }
    }

    if (bot_l == 0) {
        n_x = x - 1;
        n_y = y + 1;
        n_index = board_index(n_x, n_y, &board);
        if (board.cells[n_index].c_state == LIVE) {
            num_neighbors++;
        }
    }

    if (bot_r == 0) {
        n_x = x + 1;
        n_y = y + 1;
        n_index = board_index(n_x, n_y, &board);
        if (board.cells[n_index].c_state == LIVE) {
            num_neighbors++;
        }
    }

    return num_neighbors;
}
