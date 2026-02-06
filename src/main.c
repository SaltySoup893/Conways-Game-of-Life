#include "../include/gameboard.h"
#include <ncurses.h>
#include <time.h>

#define DT 1

int main() {
    int row, col, border_size;
    GAMEBOARD board;
    char ch;

    initscr();
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    getmaxyx(stdscr, row, col);

    box(stdscr, 0, 0);

    border_size = 1;

    init_board(&board, row, col, border_size);

    clock_t current_t, next_t;
    current_t = clock() / 1000;
    while ((ch = getch()) != 'q') {

        draw_baord(board);

        next_board(&board);

        while ((next_t = clock() / 1000) < current_t + DT) {
        }
        current_t += DT;

        refresh();

        update_board(&board);
    }

    refresh();
    endwin();

    return 0;
}
