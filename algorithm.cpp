#include "algorithm.h"
#include <queue>

// !!! bot always plays as a second player

// finds and counts min way for the first player, returns length and first coordinates to go to
// returns {-1, {-1, -1}} if there's no way and current position, if the player is already on the finish

std::pair<int, std::pair<int, int>> find_way_first(Grid& grid, int x, int y) {
    if (x == 1) return {0, {x, y}};
    std::vector<std::vector<bool>> visited(field_size + 2, std::vector<bool>(field_size + 2, false));
    std::queue<std::pair<int, int>> que;
    
    for (int i = 1; i <= field_size; ++i) {
        que.push({1, i});
        visited[1][i] = true;
    }
    
    int count = 0;
    std::pair<int, int> last_vis = {-1, -1};
    que.push({-1, -1});
    bool got_it = false;

    while (!que.empty()) {
        std::pair<int, int> cur = que.front();
        last_vis = cur;
        que.pop();

        if (cur.first == -1 && cur.second == -1) {
            if (que.empty()) break;
            count += 1;
            que.push({-1, -1});
            continue;
        }

        if (grid.go_up(cur.first, cur.second) && !visited[cur.first - 1][cur.second]) {
            visited[cur.first - 1][cur.second] = true;
            if (cur.first - 1 == x && cur.second == y) {
                ++count; got_it = true; last_vis = {cur.first, cur.second}; break;
            }
            que.push({cur.first - 1, cur.second});
        }

        if (grid.go_down(cur.first, cur.second) && !visited[cur.first + 1][cur.second]) {
            visited[cur.first + 1][cur.second] = true;
            if (cur.first + 1 == x && cur.second == y) {
                ++count; got_it = true; last_vis = {cur.first, cur.second}; break;
            }
            que.push({cur.first + 1, cur.second});
        }

        if (grid.go_left(cur.first, cur.second) && !visited[cur.first][cur.second - 1]) {
            visited[cur.first][cur.second - 1] = true;
            if (cur.first == x && cur.second - 1 == y) {
                ++count; got_it = true; last_vis = {cur.first, cur.second}; break;
            }
            que.push({cur.first, cur.second - 1});
        }

        if (grid.go_right(cur.first, cur.second) && !visited[cur.first][cur.second + 1]) {
            visited[cur.first][cur.second + 1] = true;
            if (cur.first == x && cur.second + 1 == y) {
                ++count; got_it = true; last_vis = {cur.first, cur.second}; break;
            }
            que.push({cur.first, cur.second + 1});
        }
    }

    if (!got_it) return {-1, {-1, -1}};
    return {count, last_vis};
}


// finds and counts min way for the second player, returns length and first coordinates to go to
// returns {-1, {-1, -1}} if there's no way and current position, if the player is already on the finish

std::pair<int, std::pair<int, int>> find_way_second(Grid& grid, int x, int y){
    if (x == field_size) return {0, {x, y}};
    
    std::vector<std::vector<bool>> visited(field_size + 2, std::vector<bool>(field_size + 2, false));
    std::queue<std::pair<int, int>> que;
    
    for (int i = 1; i <= field_size; ++i) {
        que.push({field_size, i});
        visited[field_size][i] = true;
    }
    
    int count = 0;
    std::pair<int, int> last_vis = {-1, -1};
    que.push({-1, -1}); 
    bool got_it = false;

    while (!que.empty()) {
        std::pair<int, int> cur = que.front();
        last_vis = cur;
        que.pop();

        if (cur.first == -1 && cur.second == -1) {
            if (que.empty()) break;
            count += 1;
            que.push({-1, -1});
            continue;
        }

        if (grid.go_up(cur.first, cur.second) && !visited[cur.first - 1][cur.second]) {
            visited[cur.first - 1][cur.second] = true;
            if (cur.first - 1 == x && cur.second == y) {
                ++count; got_it = true; last_vis = {cur.first, cur.second}; break;
            }
            que.push({cur.first - 1, cur.second});
        }

        if (grid.go_down(cur.first, cur.second) && !visited[cur.first + 1][cur.second]) {
            visited[cur.first + 1][cur.second] = true;
            if (cur.first + 1 == x && cur.second == y) {
                ++count; got_it = true; last_vis = {cur.first, cur.second}; break;
            }
            que.push({cur.first + 1, cur.second});
        }

        if (grid.go_left(cur.first, cur.second) && !visited[cur.first][cur.second - 1]) {
            visited[cur.first][cur.second - 1] = true;
            if (cur.first == x && cur.second - 1 == y) {
                ++count; got_it = true; last_vis = {cur.first, cur.second}; break;
            }
            que.push({cur.first, cur.second - 1});
        }

        if (grid.go_right(cur.first, cur.second) && !visited[cur.first][cur.second + 1]) {
            visited[cur.first][cur.second + 1] = true;
            if (cur.first == x && cur.second + 1 == y) {
                ++count; got_it = true; last_vis = {cur.first, cur.second}; break;
            }
            que.push({cur.first, cur.second + 1});
        }
    }

    if (!got_it) return {-1, {-1, -1}};
    return {count, last_vis};
}


std::pair<int, std::pair<int, int>> Game::find_best_way(bool player1, Grid& grid, int x, int y){
    if (player1) {
        return find_way_first(grid, x, y);
    }
    return find_way_second(grid, x, y);
}


// finds th best fence to put, returns the direction and coordinates of the high_left_cell
// if there's no such fence, returns {false, {-1, -1}}

std::pair<bool, std::pair<int, int>>  find_best_fence(const Player& player2, const Player& player1, Grid& grid, int min_way_1, int pl_2_best_path){
    std::pair<int, std::pair<int, int>> ans = {min_way_1, {-1, -1}};
    std::pair<int, int> pos = player1.get_position();
    std::pair<int, int> pos2 = player2.get_position();
    bool horiz = false;
    for (int i = 0; i < field_size + 1; ++i) {
        for (int j = 0; j < field_size + 1; ++j) {
            try { 
                grid.block_cells(i, j, i + 1, j + 1, true);
                std::pair<int, std::pair<int, int>> cur_res = find_way_first(grid, pos.first, pos.second);
                std::pair<int, std::pair<int, int>> ways = find_way_second(grid, pos2.first, pos2.second);

                if (ways.first != -1 && cur_res.first != -1 && ways.first - cur_res.first < pl_2_best_path - ans.first) {
                    ans.first = cur_res.first;
                    ans.second = {i, j};
                    horiz = true;
                    pl_2_best_path = ways.first;
                }
                grid.unblock_cells(i, j, i + 1, j + 1, true);
            }
            catch (const Error& e){
                if (e.contain != fence_error) {
                    throw;
                }
            }

            try {
                grid.block_cells(i, j, i + 1, j + 1, false);
                std::pair<int, std::pair<int, int>> cur_res = find_way_first(grid, pos.first, pos.second);
                std::pair<int, std::pair<int, int>> ways  = find_way_second(grid, pos2.first, pos2.second);

                if (ways.first != -1 && cur_res.first != -1 && ways.first - cur_res.first < pl_2_best_path - ans.first) {
                    ans.first = cur_res.first;
                    ans.second = {i, j};
                    horiz = false;
                    pl_2_best_path = ways.first;
                }
                grid.unblock_cells(i, j, i + 1, j + 1, false);
            }
            catch (const Error& e){
                if (e.contain != fence_error) {
                    throw;
                }
            }
        }
    }
    return {horiz, ans.second};
}

// chooses the best move for the computer

void Game::choose_a_move(Player& player1, Player& player2, Grid& grid) {
    std::pair<int, int> pos1 = player1.get_position();
    auto min_way_1 = find_way_first(grid, pos1.first, pos1.second);
    std::pair<int, int> pos2 = player2.get_position();
    auto min_way_2 = find_way_second(grid, pos2.first, pos2.second);
    if (min_way_1.first == 0 || min_way_2.first == 0) {
        throw Error(winner);
    }
    if (min_way_1.first == -1 || min_way_2.first == -1) {
        throw (Error(no_way_error));
    }
    if (player2.get_fences_num() > 0) {
        std::pair<int, std::pair<int, int>> chosen_fence = find_best_fence(player2, player1, grid, min_way_1.first, min_way_2.first);
        if (chosen_fence.second.first != -1 && chosen_fence.second.second != -1) {
            player2.put_the_fence(false, player1, chosen_fence.second.first, chosen_fence.second.second, 
                chosen_fence.second.first + 1, chosen_fence.second.second + 1, chosen_fence.first, grid);
            return;
        }
    }
    player2.move_pawn(min_way_2.second.first, min_way_2.second.second, grid);
}
