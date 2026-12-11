#pragma once

#include "player.h"
#include "grid.h"

std::pair<int, std::pair<int, int>> find_way_first(Grid& grid, int x, int y, int ox, int oy);
std::pair<int, std::pair<int, int>> find_way_second(Grid& grid, int x, int y, int ox, int oy);
std::pair<bool, std::pair<int, int>>  find_best_fence(const Player& player2, const Player& player1, Grid& grid, int min_way, int pl_2_best_path);

class Game {
    public:
    void choose_a_move(Player& player1, Player& player2, Grid& grid);
    std::pair<int, std::pair<int, int>> find_best_way(bool player1, Grid& grid, int x, int y, int ox, int oy);
    Player Player1{Role::First};
    Player Player2{Role::Second};
    Grid field{};
};
