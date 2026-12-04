#include "utils.h"
#include "algorithm.h"


// Cell

// block cells ways
void Cell::block_down() {
    this->down = false;
}

void Cell::block_up() {
    this->up = false;
}

void Cell::block_left() {
    this->left = false;
}

void Cell::block_right() {
    this->right = false;
}


// unblock cells ways
void Cell::unblock_down() {
    this->down = true;
}
void Cell::unblock_up() {
    this->up = true;
}
void Cell::unblock_left() {
    this->left = true;
}
void Cell::unblock_right() {
    this->right = true;
}

// asks if player can go
bool Cell::if_up() const {
    return this->up;
}
bool Cell::if_down() const {
    return this->down;
}
bool Cell::if_left() const {
    return this->left;
}
bool Cell::if_right() const {
    return this->right;
}


// Grid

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
        put_vertical_fence(left_up_x, left_up_y, right_down_x, right_down_y);
        return true;
    }
    if (right_down_y == 1 || right_down_y == field_size + 1) {
        if (!horizontal) {
            throw Error(fence_error);
        }
        if (!this->go_down(left_up_x, left_up_y) || !this->go_down(left_up_x, right_down_y)) {
            throw (Error(fence_error));
        }
        put_horizontal_fence(left_up_x, left_up_y, right_down_x, right_down_y);
        return true;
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
        if (!this->go_right(left_up_x, left_up_y) || !this->go_right(right_down_x, left_up_y)) {
            throw (Error(fence_error));
        }
        if (!this->go_down(left_up_x, left_up_y) || !this->go_down(left_up_x, right_down_y)) {
            throw Error(fence_error);
        }
        this->put_horizontal_fence (left_up_x, left_up_y, right_down_x, right_down_y);
    }
    else if (!border) {
        if (!this->go_down(left_up_x, left_up_y) || !this->go_down(left_up_x, right_down_y)) {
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
            throw (Error(fence_error));
        }
        del_vertical_fence(left_up_x, left_up_y, right_down_x, right_down_y);
        return true;
    }
    if (right_down_y == 1 || right_down_y == field_size + 1) {
        if (!horizontal) {
            throw Error(not_deletable_fence);
        }
        if (!(!this->go_down(left_up_x, left_up_y) && !this->go_down(left_up_x, right_down_y))) {
            throw (Error(fence_error));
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



// Player 

// moves player to this coordinates
void Player::move_pawn(int x, int y, Grid& grid) {
    if (x == this->x && y == this->y) throw (Error(same_cell_error));
    if (std::abs(this->x - x) > 1 || std::abs(this->y - y) > 1) {
        throw (Error(neighbor_cell_error));
    }
    if (std::abs(this->x - x) + std::abs(this->y - y) > 1) {
        throw (Error(diagonal_movement_error));
    }
    if (x <= 0 || y <= 0 || x >= field_size + 1 || y >= field_size + 1) {
        throw (Error(out_of_the_field_error));
    }
    if (x < this->x) {
        if (!grid.go_up(this->x, this->y)) throw (Error(go_to_the_fence_error));
    }
    if (x > this->x) {
        if (!grid.go_down(this->x, this->y)) throw (Error(go_to_the_fence_error));
    }
    if (y < this->y) {
        if (!grid.go_left(this->x, this->y)) throw (Error(go_to_the_fence_error));
    }
    if (y > this->y) {
        if (!grid.go_right(this->x, this->y)) throw (Error(go_to_the_fence_error));
    }
    this->x = x;
    this->y = y;
}

void Player::move_pawn(int x, int y, Grid& grid, const Player& another_player) {
    auto other = another_player.get_position();

    auto inside = [](int x, int y) {
        return x >= 1 && x <= field_size && y >= 1 && y <= field_size;
    };

    auto can_step = [&](int ax, int ay, int bx, int by) {
        if (!inside(ax, ay) || !inside(bx, by)) return false;

        if (bx == ax - 1 && by == ay) return grid.go_up(ax, ay);
        if (bx == ax + 1 && by == ay) return grid.go_down(ax, ay);
        if (bx == ax && by == ay - 1) return grid.go_left(ax, ay);
        if (bx == ax && by == ay + 1) return grid.go_right(ax, ay);

        return false;
    };

    if (!inside(x, y)) throw Error(out_of_the_field_error);
    if (x == this->x && y == this->y) throw Error(same_cell_error);
    if (x == other.first && y == other.second)
        throw Error(neighbor_cell_error);

    int dx = other.first - this->x;
    int dy = other.second - this->y;

    int mx = x - this->x;
    int my = y - this->y;

    bool adjacent = std::abs(dx) + std::abs(dy) == 1;

    if (std::abs(mx) + std::abs(my) == 1) {
        if (!can_step(this->x, this->y, x, y))
            throw Error(go_to_the_fence_error);
    } else if (adjacent && can_step(this->x, this->y, other.first, other.second)) {
        int bx = other.first + dx;
        int by = other.second + dy;

        bool straight_available =
            inside(bx, by) && can_step(other.first, other.second, bx, by);

        bool straight_jump = x == bx && y == by;

        bool side_jump =
            (dx != 0 && x == other.first && std::abs(y - other.second) == 1) ||
            (dy != 0 && y == other.second && std::abs(x - other.first) == 1);

        if (straight_jump) {
            if (!can_step(other.first, other.second, x, y))
                throw Error(go_to_the_fence_error);
        }
        else if (side_jump) {
            if (straight_available)
                throw Error(diagonal_movement_error);

            if (!can_step(other.first, other.second, x, y))
                throw Error(go_to_the_fence_error);
        }
        else if (std::abs(mx) == 1 && std::abs(my) == 1) {
            throw Error(diagonal_movement_error);
        }
        else {
            throw Error(neighbor_cell_error);
        }
    }
    else if (std::abs(mx) == 1 && std::abs(my) == 1) {
        throw Error(diagonal_movement_error);
    }
    else {
        throw Error(neighbor_cell_error);
    }

    this->x = x;
    this->y = y;
}

// returns the coordinates of the player
std::pair<int, int> Player::get_position() const{
    return std::make_pair(this->x, this->y);
}

// returns left fences in the inventory
int Player::get_fences_num() const {
    return this->fences_num;
}

void Player::delete_fence(int first_x, int first_y, int second_x, int second_y, bool horizontal, Grid& grid) {
    this->fences_num += 1;
    grid.unblock_cells(first_x, first_y, second_x, second_y, horizontal);
}

// puts the fence on this coordinates
void Player::put_the_fence(bool first_player, Player& another_player,
                           int first_x, int first_y,
                           int second_x, int second_y,
                           bool horizontal, Grid& grid) {
    if (this->fences_num <= 0) throw Error(no_fences_left);
    grid.block_cells(first_x, first_y, second_x, second_y, horizontal);
    this->fences_num -= 1;

    std::pair<int, int> my_pos   = this->get_position();
    std::pair<int, int> other_pos = another_player.get_position();

    if (first_player) {
        auto my_way = find_way_first(grid, my_pos.first, my_pos.second,
                                     other_pos.first, other_pos.second);
        if (my_way.first == -1) {
            this->delete_fence(first_x, first_y, second_x, second_y, horizontal, grid);
            throw Error(no_way_error);
        }
        auto other_way = find_way_second(grid, other_pos.first, other_pos.second,
                                         my_pos.first, my_pos.second);
        if (other_way.first == -1) {
            this->delete_fence(first_x, first_y, second_x, second_y, horizontal, grid);
            throw Error(no_way_error);
        }
    }
    else {
        auto my_way = find_way_second(grid, my_pos.first, my_pos.second,
                                      other_pos.first, other_pos.second);
        if (my_way.first == -1) {
            this->delete_fence(first_x, first_y, second_x, second_y, horizontal, grid);
            throw Error(no_way_error);
        }
        auto other_way = find_way_first(grid, other_pos.first, other_pos.second,
                                        my_pos.first, my_pos.second);
        if (other_way.first == -1) {
            this->delete_fence(first_x, first_y, second_x, second_y, horizontal, grid);
            throw Error(no_way_error);
        }
    }
}
