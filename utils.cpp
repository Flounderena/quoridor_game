#include "utils.h"
std::pair<int, std::pair<int, int>> bfs_pl_1(Grid& grid, int x, int y);
std::pair<int, std::pair<int, int>> bfs_pl_2(Grid& grid, int x, int y);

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
void Cell::unblock_right(){
    this->right = true;
}

// asks if player can go
bool Cell::if_up() {
    return this->up;
}
bool Cell::if_down() {
    return this->down;
}
bool Cell::if_left(){
    return this->left;
}
bool Cell::if_right() {
    return this->right;
}





// Grid

// create a fence

void Grid::block_cells(int x, int y, int a, int b, bool horizontal) {
    int left_up_x = std::min(x, a);
    int left_up_y = std::min(y, b);
    int right_down_x = x + a - left_up_x;
    int right_down_y = y + b - left_up_y;
    if (right_down_x - left_up_x  > 1 || right_down_y - left_up_y > 1) {
        throw Error(neighbor_fence_error);
    }
    if (right_down_x - left_up_x + right_down_y - left_up_y != 2) {
        throw (Error(diagonal_fence_error));
    }
    if (horizontal) {
        if (!this->go_right(left_up_x, left_up_y) &&  !this->go_right(right_down_x, left_up_y)) {
            throw (Error(fence_error));
        }
        if (!this->go_down(left_up_x, left_up_y) && !this->go_down(left_up_x, right_down_y)) {
            throw Error(fence_error);
        }
        this->grid[left_up_x][left_up_y].block_down();
        this->grid[left_up_x][right_down_y].block_down();
        this->grid[right_down_x][left_up_y].block_up();
        this->grid[right_down_x][right_down_y].block_up();
    }
    else {
        if (!this->go_down(left_up_x, left_up_y) &&  !this->go_down(left_up_x, right_down_y)) {
            throw (Error(fence_error));
        }
        if (!this->go_right(left_up_x, left_up_y) && !this->go_right(left_up_x, right_down_y)) {
            throw Error(fence_error);
        }
        this->grid[left_up_x][left_up_y].block_right();
        this->grid[left_up_x][right_down_y].block_left();
        this->grid[right_down_x][left_up_y].block_right();
        this->grid[right_down_x][right_down_y].block_left();
    }
} 


// delete a fence

void Grid::unblock_cells(int x, int y, int a, int b, bool horizontal) {
    int left_up_x = std::min(x, a);
    int left_up_y = std::min(y, b);
    int right_down_x = x + a - left_up_x;
    int right_down_y = y + b - left_up_y;

    if (horizontal) {
        this->grid[left_up_x][left_up_y].unblock_down();
        this->grid[left_up_x][right_down_y].unblock_down();
        this->grid[right_down_x][left_up_y].unblock_up();
        this->grid[right_down_x][right_down_y].unblock_up();
    }
    else {
        this->grid[left_up_x][left_up_y].unblock_right();
        this->grid[left_up_x][right_down_y].unblock_left();
        this->grid[right_down_x][left_up_y].unblock_right();
        this->grid[right_down_x][right_down_y].unblock_left();
    }
}


// asks if player can go to this direction
bool Grid::go_up(int x, int y) {
    return this->grid[x][y].if_up();
}

bool Grid::go_down(int x, int y) {
    return this->grid[x][y].if_down();
}
bool Grid::go_left(int x, int y){
    return this->grid[x][y].if_left();
}
bool Grid::go_right(int x, int y){
    return this->grid[x][y].if_right();
}

// sends the information about the cell
Cell& Grid::get_cell(int x, int y) {
    return this->grid[x][y];
}



// Player 

// moves player to this coordinates
void Player::move_pawn(int x, int y, Grid& grid) {
    if (x == this->x && y == this->y) throw (Error(same_cell_error));
    if (abs(this->x - x) > 1 || abs(this->y - y) > 1) {
        throw (Error(neighbor_cell_error));
    }
    if (abs(this->x - x) + abs(this->y - y) > 1) {
        throw (Error(diagonal_movement_error));
    }
    if (x == 0 || y == 0 || x == field_size + 1 || y == field_size + 1) {
        throw (Error (out_of_the_field_error));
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

// returns the coordinates of the player
std::pair<int, int> Player::get_position() {
    return std::make_pair(this->x, this->y);
}

// returns left fences in the inventory
int Player::get_fences_num() {
    return this->fences_num;
}

void Player::delete_fence(int first_x, int first_y, int second_x, int second_y, bool horizontal, Grid& grid) {
    this->fences_num += 1;
    grid.unblock_cells(first_x, first_y, second_x, second_y, horizontal);
}

// puts the fence on this coordinates
void Player::put_the_fence(bool first_player, Player& another_player, int first_x, int first_y, int second_x, int second_y, bool horizontal, Grid& grid){
    this->fences_num -= 1;
    grid.block_cells(first_x, first_y, second_x, second_y, horizontal);
    if (first_player) {
        std::pair<int, int> pos = this->get_position();
        std::pair<int, std::pair<int, int>> ways  = bfs_pl_1(grid, pos.first, pos.second);
        if (ways.first == -1) {
            this->delete_fence(first_x, first_y, second_x, second_y, horizontal, grid);
            throw Error(no_way_error);
        }
        pos = another_player.get_position();
        ways  = bfs_pl_2(grid, pos.first, pos.second);
        if (ways.first == -1) {
            this->delete_fence(first_x, first_y, second_x, second_y, horizontal, grid);
            throw Error(no_way_error);
        }
    }
    else {
        std::pair<int, int> pos = this->get_position();
        std::pair<int, std::pair<int, int>> ways  = bfs_pl_2(grid, pos.first, pos.second);
        if (ways.first == -1) {
            this->delete_fence(first_x, first_y, second_x, second_y, horizontal, grid);
            throw Error(no_way_error);
        }
        pos = another_player.get_position();
        ways  = bfs_pl_1(grid, pos.first, pos.second);
        if (ways.first == -1) {
            this->delete_fence(first_x, first_y, second_x, second_y, horizontal, grid);
            throw Error(no_way_error);
        }
    }
}
