// Roll number: BSCS26094

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.

const int cell = 28;
const int board_x = 180;
const int board_y = 20;
const int panel_x = 480;
const int left_x = 20;

int board[20][10];

int background[3] = {20, 20, 30};
int grid_line[3] = {45, 45, 60};
int empty_cell[3] = {30, 30, 42};
int panel_colour[3] = {32, 32, 48};
int white[3] = {255, 255, 255};
int grey[3] = {150, 150, 175};
int black[3] = {0, 0, 0};

int colours[7][3] = { {0, 220, 220}, {230, 210, 0}, {160, 60, 220}, {0, 200, 70},
                      {220, 40, 40}, {40, 90, 230}, {240, 140, 0} };

int shapes[7][4][4] = {
    { {0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0} },
    { {1, 1, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0} },
    { {0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0} },
    { {0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0} },
    { {1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0} },
    { {1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0} },
    { {0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0} }
};
int sizes[7] = {4, 2, 3, 3, 3, 3, 3};

int piece[4][4];
int type = 0;
int next_type = 0;
int hold_type = -1;
bool can_hold = true;
int px = 0;
int py = 0;
bool game_over = false;
bool paused = false;
double last_fall = 0;
int score = 0;
int lines = 0;
int level = 0;
int points[5] = {0, 40, 100, 300, 1200};

const char font[36][7][6] = {
    {".###.", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"},
    {"####.", "#...#", "#...#", "####.", "#...#", "#...#", "####."},
    {".###.", "#...#", "#....", "#....", "#....", "#...#", ".###."},
    {"####.", "#...#", "#...#", "#...#", "#...#", "#...#", "####."},
    {"#####", "#....", "#....", "####.", "#....", "#....", "#####"},
    {"#####", "#....", "#....", "####.", "#....", "#....", "#...."},
    {".###.", "#...#", "#....", "#.###", "#...#", "#...#", ".####"},
    {"#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"},
    {".###.", "..#..", "..#..", "..#..", "..#..", "..#..", ".###."},
    {"..###", "...#.", "...#.", "...#.", "...#.", "#..#.", ".##.."},
    {"#...#", "#..#.", "#.#..", "##...", "#.#..", "#..#.", "#...#"},
    {"#....", "#....", "#....", "#....", "#....", "#....", "#####"},
    {"#...#", "##.##", "#.#.#", "#.#.#", "#...#", "#...#", "#...#"},
    {"#...#", "#...#", "##..#", "#.#.#", "#..##", "#...#", "#...#"},
    {".###.", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."},
    {"####.", "#...#", "#...#", "####.", "#....", "#....", "#...."},
    {".###.", "#...#", "#...#", "#...#", "#.#.#", "#..#.", ".##.#"},
    {"####.", "#...#", "#...#", "####.", "#.#..", "#..#.", "#...#"},
    {".####", "#....", "#....", ".###.", "....#", "....#", "####."},
    {"#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.."},
    {"#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."},
    {"#...#", "#...#", "#...#", "#...#", "#...#", ".#.#.", "..#.."},
    {"#...#", "#...#", "#...#", "#.#.#", "#.#.#", "#.#.#", ".#.#."},
    {"#...#", "#...#", ".#.#.", "..#..", ".#.#.", "#...#", "#...#"},
    {"#...#", "#...#", ".#.#.", "..#..", "..#..", "..#..", "..#.."},
    {"#####", "....#", "...#.", "..#..", ".#...", "#....", "#####"},
    {".###.", "#...#", "#..##", "#.#.#", "##..#", "#...#", ".###."},
    {"..#..", ".##..", "..#..", "..#..", "..#..", "..#..", ".###."},
    {".###.", "#...#", "....#", "...#.", "..#..", ".#...", "#####"},
    {"#####", "...#.", "..#..", "...#.", "....#", "#...#", ".###."},
    {"...#.", "..##.", ".#.#.", "#..#.", "#####", "...#.", "...#."},
    {"#####", "#....", "####.", "....#", "....#", "#...#", ".###."},
    {"..##.", ".#...", "#....", "####.", "#...#", "#...#", ".###."},
    {"#####", "....#", "...#.", "..#..", ".#...", ".#...", ".#..."},
    {".###.", "#...#", "#...#", ".###.", "#...#", "#...#", ".###."},
    {".###.", "#...#", "#...#", ".####", "....#", "...#.", ".##.."}
};

void fill_rect(Picture& img, int x, int y, int w, int h, int colour[]) {
    int row = y;
    while (row < y + h) {
        int col = x;
        while (col < x + w) {
            if (col >= 0 && col < img.W && row >= 0 && row < img.H) {
                img.pic[row][col][0] = colour[0];
                img.pic[row][col][1] = colour[1];
                img.pic[row][col][2] = colour[2];
            }
            col++;
        }
        row++;
    }
}

void draw_block(Picture& img, int x, int y, int size, int colour[]) {
    int dark[3];
    dark[0] = colour[0] / 2;
    dark[1] = colour[1] / 2;
    dark[2] = colour[2] / 2;
    fill_rect(img, x, y, size, size, dark);
    fill_rect(img, x + 2, y + 2, size - 4, size - 4, colour);
}

void draw_text(Picture& img, const char text[], int x, int y, int scale, int colour[]) {
    int i = 0;
    while (text[i] != '\0') {
        int index = -1;
        if (text[i] >= 'A' && text[i] <= 'Z') {
            index = text[i] - 'A';
        }
        else if (text[i] >= '0' && text[i] <= '9') {
            index = 26 + text[i] - '0';
        }
        if (index != -1) {
            int row = 0;
            while (row < 7) {
                int col = 0;
                while (col < 5) {
                    if (font[index][row][col] == '#') {
                        fill_rect(img, x + col * scale, y + row * scale, scale, scale, colour);
                    }
                    col++;
                }
                row++;
            }
        }
        x = x + 6 * scale;
        i++;
    }
}

void number_text(int n, char text[]) {
    char backwards[12];
    int len = 0;
    if (n == 0) {
        backwards[0] = '0';
        len = 1;
    }
    while (n > 0) {
        backwards[len] = '0' + n % 10;
        n = n / 10;
        len++;
    }
    int i = 0;
    while (i < len) {
        text[i] = backwards[len - 1 - i];
        i++;
    }
    text[len] = '\0';
}

void draw_number(Picture& img, int n, int x, int y, int scale, int colour[]) {
    char text[12];
    number_text(n, text);
    draw_text(img, text, x, y, scale, colour);
}

void draw_board(Picture& img) {
    int row = 0;
    while (row < 20) {
        int col = 0;
        while (col < 10) {
            int x = board_x + col * cell;
            int y = board_y + row * cell;
            if (board[row][col] == 0) {
                fill_rect(img, x, y, cell, cell, grid_line);
                fill_rect(img, x + 1, y + 1, cell - 2, cell - 2, empty_cell);
            }
            else {
                draw_block(img, x, y, cell, colours[board[row][col] - 1]);
            }
            col++;
        }
        row++;
    }
}

void draw_piece(Picture& img) {
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (piece[r][c] == 1) {
                draw_block(img, board_x + (px + c) * cell, board_y + (py + r) * cell, cell, colours[type]);
            }
            c++;
        }
        r++;
    }
}

void draw_preview(Picture& img, int t, int x, int y, int w, int h) {
    fill_rect(img, x, y, w, h, empty_cell);
    int n = sizes[t];
    int start_x = x + (w - n * 22) / 2;
    int start_y = y + (h - n * 22) / 2;
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (shapes[t][r][c] == 1) {
                draw_block(img, start_x + c * 22, start_y + r * 22, 22, colours[t]);
            }
            c++;
        }
        r++;
    }
}

void draw_controls(Picture& img) {
    int y = 400;
    draw_text(img, "ARROWS MOVE", panel_x + 16, y, 2, grey);
    y = y + 22;
    draw_text(img, "UP ROTATE", panel_x + 16, y, 2, grey);
    y = y + 22;
    draw_text(img, "DOWN FASTER", panel_x + 16, y, 2, grey);
    y = y + 22;
    draw_text(img, "SPACE DROP", panel_x + 16, y, 2, grey);
    y = y + 22;
    draw_text(img, "C HOLD", panel_x + 16, y, 2, grey);
    y = y + 22;
    draw_text(img, "P PAUSE", panel_x + 16, y, 2, grey);
    y = y + 22;
    draw_text(img, "R RESTART", panel_x + 16, y, 2, grey);
    y = y + 22;
    draw_text(img, "Q QUIT", panel_x + 16, y, 2, grey);
}

void draw_panel(Picture& img) {
    fill_rect(img, panel_x, board_y, 160, 20 * cell, panel_colour);
    draw_text(img, "NEXT", panel_x + 16, 36, 2, grey);
    draw_preview(img, next_type, panel_x + 16, 60, 128, 96);
    draw_text(img, "SCORE", panel_x + 16, 180, 2, grey);
    draw_number(img, score, panel_x + 16, 202, 2, white);
    draw_text(img, "LINES", panel_x + 16, 250, 2, grey);
    draw_number(img, lines, panel_x + 16, 272, 2, white);
    draw_text(img, "LEVEL", panel_x + 16, 320, 2, grey);
    draw_number(img, level, panel_x + 16, 342, 2, white);
    draw_controls(img);
}

void draw_left(Picture& img) {
    fill_rect(img, left_x, board_y, 140, 20 * cell, panel_colour);
    draw_text(img, "HOLD", left_x + 16, 36, 2, grey);
    if (hold_type == -1) {
        fill_rect(img, left_x + 16, 60, 108, 96, empty_cell);
    }
    else {
        draw_preview(img, hold_type, left_x + 16, 60, 108, 96);
    }
}

bool fits(int p[4][4], int x, int y) {
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (p[r][c] == 1) {
                int row = y + r;
                int col = x + c;
                if (col < 0 || col >= 10 || row < 0 || row >= 20) {
                    return false;
                }
                if (board[row][col] != 0) {
                    return false;
                }
            }
            c++;
        }
        r++;
    }
    return true;
}

void spawn_piece() {
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            piece[r][c] = shapes[type][r][c];
            c++;
        }
        r++;
    }
    px = (10 - sizes[type]) / 2;
    py = 0;
    if (!fits(piece, px, py)) {
        game_over = true;
    }
}

void new_piece() {
    type = next_type;
    next_type = rand() % 7;
    spawn_piece();
}

void start_game() {
    int row = 0;
    while (row < 20) {
        int col = 0;
        while (col < 10) {
            board[row][col] = 0;
            col++;
        }
        row++;
    }
    score = 0;
    lines = 0;
    level = 0;
    game_over = false;
    paused = false;
    hold_type = -1;
    can_hold = true;
    next_type = rand() % 7;
    new_piece();
    last_fall = get_time();
}

void hold_piece() {
    if (hold_type == -1) {
        hold_type = type;
        new_piece();
    }
    else {
        int old = hold_type;
        hold_type = type;
        type = old;
        spawn_piece();
    }
    can_hold = false;
    last_fall = get_time();
}

void rotate_piece() {
    int n = sizes[type];
    int turned[4][4];
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            turned[r][c] = 0;
            c++;
        }
        r++;
    }
    r = 0;
    while (r < n) {
        int c = 0;
        while (c < n) {
            turned[r][c] = piece[n - 1 - c][r];
            c++;
        }
        r++;
    }
    if (fits(turned, px, py)) {
        r = 0;
        while (r < 4) {
            int c = 0;
            while (c < 4) {
                piece[r][c] = turned[r][c];
                c++;
            }
            r++;
        }
    }
}

int clear_lines() {
    int cleared = 0;
    int row = 19;
    while (row >= 0) {
        int filled = 0;
        int col = 0;
        while (col < 10) {
            if (board[row][col] != 0) {
                filled++;
            }
            col++;
        }
        if (filled == 10) {
            int r = row;
            while (r > 0) {
                col = 0;
                while (col < 10) {
                    board[r][col] = board[r - 1][col];
                    col++;
                }
                r--;
            }
            col = 0;
            while (col < 10) {
                board[0][col] = 0;
                col++;
            }
            cleared++;
        }
        else {
            row--;
        }
    }
    return cleared;
}

void land_piece() {
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (piece[r][c] == 1) {
                board[py + r][px + c] = type + 1;
            }
            c++;
        }
        r++;
    }
    int n = clear_lines();
    lines = lines + n;
    score = score + points[n] * (level + 1);
    level = lines / 10;
    can_hold = true;
    new_piece();
}

void draw_ghost(Picture& img) {
    int gy = py;
    while (fits(piece, px, gy + 1)) {
        gy++;
    }
    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (piece[r][c] == 1) {
                int x = board_x + (px + c) * cell;
                int y = board_y + (gy + r) * cell;
                fill_rect(img, x + 2, y + 2, cell - 4, cell - 4, colours[type]);
                fill_rect(img, x + 4, y + 4, cell - 8, cell - 8, empty_cell);
            }
            c++;
        }
        r++;
    }
}

void draw_game(Picture& img) {
    fill_rect(img, 0, 0, img.W, img.H, background);
    draw_board(img);
    if (!game_over) {
        draw_ghost(img);
    }
    draw_piece(img);
    draw_panel(img);
    draw_left(img);
    if (game_over) {
        fill_rect(img, board_x, 250, 10 * cell, 90, black);
        draw_text(img, "GAME OVER", board_x + 60, 265, 3, white);
        draw_text(img, "PRESS R", board_x + 99, 305, 2, white);
    }
    else if (paused) {
        fill_rect(img, board_x, 270, 10 * cell, 50, black);
        draw_text(img, "PAUSED", board_x + 87, 284, 3, white);
    }
}

int main() {
    img.W = 660;
    img.H = 600;
    srand(time(0));

    cout << "left and right arrows: move" << endl;
    cout << "up arrow: rotate" << endl;
    cout << "down arrow: fall faster" << endl;
    cout << "space: drop" << endl;
    cout << "C: hold" << endl;
    cout << "P: pause   R: restart" << endl;
    cout << "Q: quit" << endl;
    start_game();

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();
        }
        if (is_key_pressed('R')) {
            start_game();
        }
        if (is_key_pressed('P') && !game_over) {
            if (paused) {
                paused = false;
                last_fall = get_time();
            }
            else {
                paused = true;
            }
        }

        if (!game_over && !paused) {
            if (is_key_pressed(263) && fits(piece, px - 1, py)) {
                px--;
            }
            if (is_key_pressed(262) && fits(piece, px + 1, py)) {
                px++;
            }
            if (is_key_pressed(265)) {
                rotate_piece();
            }
            if (is_key_pressed('C') && can_hold) {
                hold_piece();
            }
            if (is_key_pressed(32)) {
                while (fits(piece, px, py + 1)) {
                    py++;
                }
                land_piece();
                last_fall = get_time();
            }

            double delay = 0.8 - level * 0.07;
            if (delay < 0.1) {
                delay = 0.1;
            }
            if (is_key_down(264)) {
                delay = 0.05;
            }
            if (get_time() - last_fall >= delay) {
                if (fits(piece, px, py + 1)) {
                    py++;
                }
                else {
                    land_piece();
                }
                last_fall = get_time();
            }
        }

        draw_game(img);
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
