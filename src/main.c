#include "../include/gameboard.h"
#include "../include/timing.h"
#include <ncurses.h>
#include <time.h>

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
    current_t = get_current_ms();
    while ((ch = getch()) != 'q') {

        draw_baord(board);

        next_board(&board);

        while ((next_t = get_current_ms()) < current_t + MS_PER_TICK) {
        }
        current_t += MS_PER_TICK;

        refresh();

        update_board(&board);
    }

    refresh();
    endwin();

    return 0;
}
