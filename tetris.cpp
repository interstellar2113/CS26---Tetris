// Roll number: BSCS26094

#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.

const int cell = 28;
const int board_x = 20;
const int board_y = 20;
const int panel_x = 320;

int board[20][10];

int background[3] = {20, 20, 30};
int grid_line[3] = {45, 45, 60};
int empty_cell[3] = {30, 30, 42};
int panel_colour[3] = {32, 32, 48};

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
            col++;
        }
        row++;
    }
}

void draw_panel(Picture& img) {
    fill_rect(img, panel_x, board_y, 160, 20 * cell, panel_colour);
}

void draw_game(Picture& img) {
    fill_rect(img, 0, 0, img.W, img.H, background);
    draw_board(img);
    draw_panel(img);
}

int main() {
    img.W = 500;
    img.H = 600;

    cout << "Q: quit" << endl;

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();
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
