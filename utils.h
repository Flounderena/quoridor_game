#include <iostream>
#include <cmath>
#include <vector>
#include <string>
const int start_fences_num = 10;
const int field_size = 9;
const std::string fence_error = "You can't put a fence here";
const std::string neighbor_fence_error = "You can put fences only on the neighboring cells";
const std::string diagonal_fence_error = "Choose the diagonal cells";

const std::string same_cell_error = "It's the same cell";
const std::string neighbor_cell_error = "You can move only on the neighbor cell";
const std::string diagonal_movement_error = "You can't move diagonal";
const std::string out_of_the_field_error = "You're out of the field";
const std::string go_to_the_fence_error = "There's a fence";

const std::string no_way_error = "You've left me no choice(";





struct Error {
    Error(std::string err) {
        contain = err;
    }
    std::string contain;
};


// a cell of the field, contains for freedoms (or no), where you can (or can't) go

class Cell {
public:
    Cell() {
        left = true;
        right = true;
        up = true;
        down = true;
    }
    ~Cell() = default;

    void block_down();
    void block_up();
    void block_left();
    void block_right();

    void unblock_down();
    void unblock_up();
    void unblock_left();
    void unblock_right();

    bool if_up();
    bool if_down();
    bool if_left();
    bool if_right();

private:
    bool left, right, up, down;
};


// the gaming field

class Grid {
public:
    Grid() {
        int grid_size = grid.size();
        for (int i = 0; i < grid_size; ++i) {
            for (int j = 0; j < grid_size; ++j) {
                if (i == 0) {
                    grid[i][j].block_down();
                    grid[i + 1][j].block_up();
                }
                if (j == 0) {
                    grid[i][j].block_right();
                    grid[i][j + 1].block_left();
                }
                if (j == grid_size - 1) {
                    grid[i][j].block_left();
                    grid[i][j - 1].block_right();
                }
                if (i == grid_size - 1) {
                    grid[i][j].block_up();
                    grid[i - 1][j].block_down();
                }
            }
        }
    }
    ~Grid() = default;

    void block_cells(int first_x, int first_y, int second_x, int second_y, bool horizontal);
    void unblock_cells(int first_x, int first_y, int second_x, int second_y, bool horizontal);
    bool go_up(int x, int y);
    bool go_down(int x, int y);
    bool go_left(int x, int y);
    bool go_right(int x, int y);
    Cell& get_cell(int x, int y);

private:
    std::vector<std::vector<Cell>> grid{ field_size + 2, std::vector<Cell>{field_size + 2} };
};


// players class

class Player {
public:
    Player(int x_, int y_) {
        x = x_;
        y = y_;
        fences_num = start_fences_num;
        ++players;
    }
    Player() {
        if (players == 0) {
            x = 1;
            y = field_size / 2 + field_size % 2;
        }
        if (players == 1) {
            x = field_size;
            y = field_size / 2 + field_size % 2;
        }
        fences_num = start_fences_num;
        ++players;
    }

    void move_pawn(int x, int y, Grid& grid);
    std::pair<int, int> get_position();
    int get_fences_num();
    void put_the_fence(bool first_player, Player& another_player, int first_x, int first_y, int second_x, int second_y, bool horizontal, Grid& grid);
    void delete_fence(int first_x, int first_y, int second_x, int second_y, bool horizontal, Grid& grid);
private:
    int x, y, fences_num;
    inline static int players = 0;
};


