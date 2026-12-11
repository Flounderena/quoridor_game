#include "player.h"
#include "algorithm.h"
#include <cmath>

// moves player to this coordinates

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
    grid.unblock_cells(first_x, first_y, second_x, second_y, horizontal);
    this->fences_num += 1;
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
