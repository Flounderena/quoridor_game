#pragma once

#include <utility>
#include "grid.h"
#include "constants.h"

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
