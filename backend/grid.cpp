#include "grid.h"
#include <algorithm>
#include <cmath>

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

bool Grid::inside(int a, int b) {
    return a >= 1 && a <= field_size && b >= 1 && b <= field_size;
}

bool Grid::can_step(int ax, int ay, int bx, int by) const {
    if (!inside(ax, ay) || !inside(bx, by)) return false;
    if (bx == ax - 1 && by == ay) return go_up(ax, ay);
    if (bx == ax + 1 && by == ay) return go_down(ax, ay);
    if (bx == ax && by == ay - 1) return go_left(ax, ay);
    if (bx == ax && by == ay + 1) return go_right(ax, ay);
    return false;
}

bool Grid::can_reach(int ax, int ay, int bx, int by, int ox, int oy) const {
    if (!inside(ax, ay) || !inside(bx, by)) return false;
    if (bx == ox && by == oy) return false;
    if (std::abs(ax - bx) + std::abs(ay - by) == 1)
        return can_step(ax, ay, bx, by);
    if (std::abs(ax - ox) + std::abs(ay - oy) != 1) return false;
    if (!can_step(ax, ay, ox, oy)) return false;
    int dx = ox - ax, dy = oy - ay;
    int sx = ox + dx, sy = oy + dy;
    bool straight_ok = can_step(ox, oy, sx, sy);
    if (bx == sx && by == sy) return straight_ok;
    bool side = (dx != 0 && bx == ox && std::abs(by - oy) == 1) ||
                (dy != 0 && by == oy && std::abs(bx - ox) == 1);
    if (side) {
        if (straight_ok) return false;
        return can_step(ox, oy, bx, by);
    }
    return false;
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

void Grid::validate_fence_border(int left_up_x, int left_up_y, int right_down_x, int right_down_y, bool horizontal) const {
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
    validate_fence_border(left_up_x, left_up_y, right_down_x, right_down_y, horizontal);
    if (horizontal) {
        if (!this->go_right(left_up_x, left_up_y) && !this->go_right(right_down_x, left_up_y)) {
            throw (Error(fence_error));
        }
        if (!this->go_down(left_up_x, left_up_y) || !this->go_down(left_up_x, right_down_y)) {
            throw Error(fence_error);
        }
        this->put_horizontal_fence (left_up_x, left_up_y, right_down_x, right_down_y);
    }
    else {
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
