#pragma once

#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
#include <exception>
#include <cstdlib>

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
const std::string fence_not_exist_error = "There's no fence";
const std::string not_deletable_fence = "You can't delete this fence";


const std::string no_way_error = "You've left me no choice(";
const std::string winner = "We've already have a winner!";
const std::string no_fences_left = "You have no fences left";




struct Error : public std::exception {
    explicit Error(std::string err) : contain(std::move(err)) {}
    const char* what() const noexcept override { return contain.c_str(); }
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

    bool if_up() const;
    bool if_down() const;
    bool if_left() const; 
    bool if_right() const;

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
    bool go_up(int x, int y) const;
    bool go_down(int x, int y) const;
    bool go_left(int x, int y) const;
    bool go_right(int x, int y) const;
    const Cell& get_cell(int x, int y) const;

private:
    std::vector<std::vector<Cell>> grid{ field_size + 2, std::vector<Cell>{field_size + 2} };
    void put_vertical_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y);
    void put_horizontal_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y);
    bool put_border_cell(int left_up_x, int left_up_y, int right_down_x, int right_down_y, bool horizontal);
    void del_vertical_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y);
    void del_horizontal_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y);
    bool del_border_cell(int left_up_x, int left_up_y, int right_down_x, int right_down_y, bool horizontal);

};


// players class
enum class Role {First, Second};


class Player {
public:

    Player(int x_, int y_) {
        x = x_;
        y = y_;
        fences_num = start_fences_num;
    }

    Player(Role r) {
        if (r == Role::First) {
            x = field_size;
            y = field_size / 2 + field_size % 2;
        }
        else {
            x = 1;
            y = field_size / 2 + field_size % 2;
        }
        fences_num = start_fences_num;
    }

    void move_pawn(int x, int y, Grid& grid);
    void move_pawn(int x, int y, Grid& grid, const Player& another_player);
    std::pair<int, int> get_position() const;
    int get_fences_num() const;
    void put_the_fence(bool first_player, Player& another_player, int first_x, int first_y, int second_x, int second_y, bool horizontal, Grid& grid);

private:
    int x, y, fences_num;
    void delete_fence(int first_x, int first_y, int second_x, int second_y, bool horizontal, Grid& grid);
};
