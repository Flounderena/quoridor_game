#pragma once

#include <vector>
#include "cell.h"
#include "constants.h"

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

    static bool inside(int x, int y);
    bool can_step(int ax, int ay, int bx, int by) const;
    bool can_reach(int ax, int ay, int bx, int by, int ox, int oy) const;

private:
    std::vector<std::vector<Cell>> grid{ field_size + 2, std::vector<Cell>{field_size + 2} };
    void put_vertical_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y);
    void put_horizontal_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y);
    void validate_fence_border(int left_up_x, int left_up_y, int right_down_x, int right_down_y, bool horizontal) const;
    void del_vertical_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y);
    void del_horizontal_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y);
    bool del_border_cell(int left_up_x, int left_up_y, int right_down_x, int right_down_y, bool horizontal);
};
