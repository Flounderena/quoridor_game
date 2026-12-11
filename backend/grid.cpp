#include "grid.h"
#include <algorithm>

// asks if player can go to this direction
bool Grid::go_up(int x, int y) const{
    return this->grid[x][y].if_up();
}

bool Grid::go_down(int x, int y) const{
    return this->grid[x][y].if_down();
}
bool Grid::go_left(int x, int y) const{
    return this->grid[x][y].if_left();
}
bool Grid::go_right(int x, int y) const{
    return this->grid[x][y].if_right();
}

// sends the information about the cell
const Cell& Grid::get_cell(int x, int y) const{
    return this->grid[x][y];
}

// create a fence

void Grid::put_vertical_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y){
    this->grid[left_up_x][left_up_y].block_right();
    this->grid[left_up_x][right_down_y].block_left();
    this->grid[right_down_x][left_up_y].block_right();
    this->grid[right_down_x][right_down_y].block_left();
}

void Grid::put_horizontal_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y){
    this->grid[left_up_x][left_up_y].block_down();
    this->grid[left_up_x][right_down_y].block_down();
    this->grid[right_down_x][left_up_y].block_up();
    this->grid[right_down_x][right_down_y].block_up();
}

bool Grid::put_border_cell(int left_up_x, int left_up_y, int right_down_x, int right_down_y, bool horizontal) {
    if ((left_up_x == 0 || left_up_x == field_size) && (right_down_y == 1 || right_down_y == field_size + 1)) {
        throw Error(fence_error);
    }
    if (left_up_x == 0 || left_up_x == field_size) {
        if (horizontal) {
            throw Error(fence_error);
        }
        if (!this->go_right(left_up_x, left_up_y) || !this->go_right(right_down_x, left_up_y)) {
            throw (Error(fence_error));
        }
    }
    if (right_down_y == 1 || right_down_y == field_size + 1) {
        if (!horizontal) {
            throw Error(fence_error);
        }
        if (!this->go_down(left_up_x, left_up_y) || !this->go_down(left_up_x, right_down_y)) {
            throw (Error(fence_error));
        }
    }
    return false;
}

void Grid::block_cells(int x, int y, int a, int b, bool horizontal) {
    if (x < 0 || x > field_size + 1 || y < 0 || y > field_size + 1 ||
    a < 0 || a > field_size + 1 || b < 0 || b > field_size + 1) {
        throw Error(out_of_the_field_error);
    }
    int left_up_x = std::min(x, a);
    int left_up_y = std::min(y, b);
    int right_down_x = x + a - left_up_x;
    int right_down_y = y + b - left_up_y;

    if (right_down_x - left_up_x > 1 || right_down_y - left_up_y > 1) {
        throw Error(neighbor_fence_error);
    }
    if (right_down_x - left_up_x + right_down_y - left_up_y != 2) {
        throw (Error(diagonal_fence_error));
    }
    bool border = put_border_cell(left_up_x, left_up_y, right_down_x, right_down_y, horizontal);
    if (!border && horizontal) {
        if (!this->go_right(left_up_x, left_up_y) && !this->go_right(right_down_x, left_up_y)) {
            throw (Error(fence_error));
        }
        if (!this->go_down(left_up_x, left_up_y) || !this->go_down(left_up_x, right_down_y)) {
            throw Error(fence_error);
        }
        this->put_horizontal_fence (left_up_x, left_up_y, right_down_x, right_down_y);
    }
    else if (!border) {
        if (!this->go_down(left_up_x, left_up_y) && !this->go_down(left_up_x, right_down_y)) {
            throw (Error(fence_error));
        }
        if (!this->go_right(left_up_x, left_up_y) || !this->go_right(right_down_x, left_up_y)) {
            throw Error(fence_error);
        }
        this->put_vertical_fence (left_up_x, left_up_y, right_down_x, right_down_y);
    }
}

// delete a fence

void Grid::del_horizontal_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y){
    this->grid[left_up_x][left_up_y].unblock_down();
    this->grid[left_up_x][right_down_y].unblock_down();
    this->grid[right_down_x][left_up_y].unblock_up();
    this->grid[right_down_x][right_down_y].unblock_up();
}

void Grid::del_vertical_fence (int left_up_x, int left_up_y, int right_down_x, int right_down_y){
    this->grid[left_up_x][left_up_y].unblock_right();
    this->grid[left_up_x][right_down_y].unblock_left();
    this->grid[right_down_x][left_up_y].unblock_right();
    this->grid[right_down_x][right_down_y].unblock_left();
}

bool Grid::del_border_cell(int left_up_x, int left_up_y, int right_down_x, int right_down_y, bool horizontal) {
    if ((left_up_x == 0 || left_up_x == field_size) && (right_down_y == 1 || right_down_y == field_size + 1)) {
        throw Error(not_deletable_fence);
    }
    if (left_up_x == 0 || left_up_x == field_size) {
        if (horizontal) {
            throw Error(not_deletable_fence);
        }
        if (!(!this->go_right(left_up_x, left_up_y) && !this->go_right(right_down_x, left_up_y))) {
            throw (Error(not_deletable_fence));
        }
        del_vertical_fence(left_up_x, left_up_y, right_down_x, right_down_y);
        return true;
    }
    if (right_down_y == 1 || right_down_y == field_size + 1) {
        if (!horizontal) {
            throw Error(not_deletable_fence);
        }
        if (!(!this->go_down(left_up_x, left_up_y) && !this->go_down(left_up_x, right_down_y))) {
            throw (Error(not_deletable_fence));
        }
        del_horizontal_fence(left_up_x, left_up_y, right_down_x, right_down_y);
        return true;
    }
    return false;
}

void Grid::unblock_cells(int x, int y, int a, int b, bool horizontal) {
    if (x < 0 || x > field_size + 1 || y < 0 || y > field_size + 1 ||
    a < 0 || a > field_size + 1 || b < 0 || b > field_size + 1) {
        throw Error(out_of_the_field_error);
    }
    int left_up_x = std::min(x, a);
    int left_up_y = std::min(y, b);
    int right_down_x = x + a - left_up_x;
    int right_down_y = y + b - left_up_y;

    if (right_down_x - left_up_x > 1 || right_down_y - left_up_y > 1) {
        throw Error(neighbor_fence_error);
    }
    if (right_down_x - left_up_x + right_down_y - left_up_y != 2) {
        throw (Error(diagonal_fence_error));
    }

    bool border = del_border_cell(left_up_x, left_up_y, right_down_x, right_down_y, horizontal);
    if (horizontal && !border) {
        if (!(!this->go_down(left_up_x, left_up_y) && !this->go_down(left_up_x, right_down_y))) {
            throw (Error(fence_not_exist_error));
        }
        this->del_horizontal_fence(left_up_x, left_up_y, right_down_x, right_down_y);
    }
    else if (!border) {
        if (!(!this->go_right(left_up_x, left_up_y) && !this->go_right(right_down_x, left_up_y))) {
            throw (Error(fence_not_exist_error));
        }
        this->del_vertical_fence(left_up_x, left_up_y, right_down_x, right_down_y);
    }
}
