#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#define LIVE 1
#define DEAD 0

typedef struct _CELL_struct {
    int x;
    int y;
    int c_state; // 0 for dead, 1 for alive
    int n_state;
} CELL;

typedef struct _GAME_struct {
    int height;
    int width;
    int border_size;
    int num_cells;
    CELL *cells;
    // int save_id;

} GAMEBOARD;

int board_index(int x, int y, GAMEBOARD *board);

void init_board(GAMEBOARD *board, int row, int col, int border_size);

void draw_baord(GAMEBOARD board);

void next_board(GAMEBOARD *board);

void update_board(GAMEBOARD *board);

int neighbors(int index, GAMEBOARD board);

#endif
