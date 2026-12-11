#include "backend/algorithm.h"

#include <iostream>
#include <string>
#include <utility>

static int passed = 0, failed = 0;

static void ok(const std::string& name) {
    ++passed;
    std::cout << "[PASS] " << name << "\n";
}

static void fail(const std::string& name, const std::string& detail = "") {
    ++failed;
    std::cerr << "[FAIL] " << name;
    if (!detail.empty()) std::cerr << "  ::  " << detail;
    std::cerr << "\n";
}

static void check(bool cond, const std::string& name,
                  const std::string& detail = "") {
    if (cond) ok(name);
    else      fail(name, detail);
}

template <typename F>
static void expect_error(F&& f, const std::string& expected,
                         const std::string& name) {
    try {
        f();
        fail(name, "expected error '" + expected + "', nothing was thrown");
    } catch (const Error& e) {
        if (e.contain == expected) ok(name);
        else fail(name, "expected '" + expected + "', got '" + e.contain + "'");
    } catch (const std::exception& e) {
        fail(name, "unexpected exception: " + std::string(e.what()));
    } catch (...) {
        fail(name, "unknown exception");
    }
}

template <typename F>
static void expect_no_error(F&& f, const std::string& name) {
    try { f(); ok(name); }
    catch (const Error& e) { fail(name, "unexpected error: '" + e.contain + "'"); }
    catch (...) { fail(name, "unknown exception"); }
}

void test_grid_borders() {
    Grid g;
    check(!g.go_up(1, 1),             "Grid: top border blocks up");
    check(!g.go_down(field_size, 1),  "Grid: bottom border blocks down");
    check(!g.go_left(1, 1),           "Grid: left border blocks left");
    check(!g.go_right(1, field_size), "Grid: right border blocks right");
    check(g.go_down(1, 1),            "Grid: inner cell can go down");
    check(g.go_right(5, 5),           "Grid: inner cell can go right");
}

void test_player_construction() {
    Player p1(Role::First), p2(Role::Second);
    int mid = field_size / 2 + field_size % 2;
    check(p1.get_position() == std::make_pair(field_size, mid),
          "Player1 starts at bottom center");
    check(p2.get_position() == std::make_pair(1, mid),
          "Player2 starts at top center");
    check(p1.get_fences_num() == start_fences_num, "Player1 has 10 fences");
    check(p2.get_fences_num() == start_fences_num, "Player2 has 10 fences");
}

void test_basic_moves() {
    Grid g;
    Player p1(5, 5), p2(1, 1);
    p1.move_pawn(4, 5, g, p2); check(p1.get_position() == std::make_pair(4, 5), "Move up");
    p1.move_pawn(5, 5, g, p2); check(p1.get_position() == std::make_pair(5, 5), "Move down");
    p1.move_pawn(5, 6, g, p2); check(p1.get_position() == std::make_pair(5, 6), "Move right");
    p1.move_pawn(5, 5, g, p2); check(p1.get_position() == std::make_pair(5, 5), "Move left");
}

void test_move_errors() {
    Grid g;
    Player p1(5, 5), p2(1, 1);

    expect_error([&]{ p1.move_pawn(5, 5, g, p2); }, same_cell_error,
                 "Move to the same cell");
    expect_error([&]{ p1.move_pawn(5, 7, g, p2); }, neighbor_cell_error,
                 "Move skipping a cell");
    expect_error([&]{ p1.move_pawn(6, 6, g, p2); }, diagonal_movement_error,
                 "Diagonal move");
    expect_error([&]{ p1.move_pawn(7, 7, g, p2); }, neighbor_cell_error,
                 "Far diagonal move");
    expect_error([&]{ p1.move_pawn(0, 5, g, p2); }, out_of_the_field_error,
                 "Move above top border");
    expect_error([&]{ p1.move_pawn(field_size + 1, 5, g, p2); }, out_of_the_field_error,
                 "Move below bottom border");
    expect_error([&]{ p1.move_pawn(5, 0, g, p2); }, out_of_the_field_error,
                 "Move past left border");
    expect_error([&]{ p1.move_pawn(5, field_size + 1, g, p2); }, out_of_the_field_error,
                 "Move past right border");
    expect_error([&]{ p1.move_pawn(1, 1, g, p2); }, neighbor_cell_error,
                 "Move onto opponent's cell");
}

void test_move_through_fence() {
    Grid g;
    Player p1(5, 5), p2(9, 9);
    g.block_cells(5, 4, 6, 5, true);
    expect_error([&]{ p1.move_pawn(6, 5, g, p2); }, go_to_the_fence_error,
                 "Move through a horizontal fence");
}

void test_jump_straight() {
    Grid g;
    Player p1(5, 5), p2(5, 4);
    p1.move_pawn(5, 3, g, p2);
    check(p1.get_position() == std::make_pair(5, 3),
          "Straight jump over opponent");
}

void test_jump_side_blocked_straight() {
    Grid g;
    Player p1(5, 5), p2(4, 5);
    g.block_cells(3, 5, 4, 6, true);
    p1.move_pawn(4, 4, g, p2);
    check(p1.get_position() == std::make_pair(4, 4),
          "Side jump allowed when straight jump is blocked");
}

void test_jump_side_fail() {
    Grid g;
    Player p1(5, 5), p2(4, 5);
    expect_error([&]{ p1.move_pawn(4, 4, g, p2); }, diagonal_movement_error,
                 "Side jump forbidden when straight jump is available");
}

void test_fence_placement() {
    Grid g;
    Player p1(5, 5), p2(9, 5);
    p1.put_the_fence(true, p2, 3, 3, 4, 4, true, g);
    check(!g.go_down(3, 3), "Horizontal fence: (3,3).down blocked");
    check(!g.go_down(3, 4), "Horizontal fence: (3,4).down blocked");
    check(!g.go_up(4, 3),   "Horizontal fence: (4,3).up blocked");
    check(!g.go_up(4, 4),   "Horizontal fence: (4,4).up blocked");
    check(g.go_down(3, 2),  "Horizontal fence does not affect adjacent column");
    check(p1.get_fences_num() == start_fences_num - 1, "Fence counter decreased");
}

void test_vertical_fence_placement() {
    Grid g;
    Player p1(5, 5), p2(9, 5);
    p1.put_the_fence(true, p2, 4, 3, 5, 4, false, g);
    check(!g.go_right(4, 3), "Vertical fence: (4,3).right blocked");
    check(!g.go_right(5, 3), "Vertical fence: (5,3).right blocked");
    check(!g.go_left(4, 4),  "Vertical fence: (4,4).left blocked");
    check(!g.go_left(5, 4),  "Vertical fence: (5,4).left blocked");
}

void test_fence_errors() {
    Grid g;
    Player p1(5, 5), p2(9, 5);
    p1.put_the_fence(true, p2, 3, 3, 4, 4, true, g);

    expect_error([&]{ p1.put_the_fence(true, p2, 3, 3, 4, 4, true, g); },
                 fence_error, "Duplicate fence");
    expect_error([&]{ p1.put_the_fence(true, p2, 3, 3, 5, 5, true, g); },
                 neighbor_fence_error, "Non-adjacent cells");
    expect_error([&]{ p1.put_the_fence(true, p2, 3, 3, 4, 3, true, g); },
                 diagonal_fence_error, "Cells in the same row");
    expect_error([&]{ p1.put_the_fence(true, p2, 3, 3, 3, 4, true, g); },
                 diagonal_fence_error, "Cells in the same column");
    expect_error([&]{ p1.put_the_fence(true, p2, -1, 3, 0, 4, true, g); },
                 out_of_the_field_error, "Fence outside the field (negative)");
    expect_error([&]{ p1.put_the_fence(true, p2, field_size + 2, 3,
                                       field_size + 3, 4, true, g); },
                 out_of_the_field_error, "Fence outside the field (too large)");
}

// Все 8 граничных комбинаций должны быть запрещены
void test_border_fences_forbidden() {
    Grid g;
    Player p1(5, 5), p2(9, 5);

    // горизонтальные на верхней / нижней границе
    expect_error([&]{ p1.put_the_fence(true, p2, 0, 5, 1, 6, true, g); },
                 fence_error, "Horizontal fence on top border");
    expect_error([&]{ p1.put_the_fence(true, p2, field_size, 5,
                                       field_size + 1, 6, true, g); },
                 fence_error, "Horizontal fence on bottom border");
    // горизонтальные на левой / правой границе
    expect_error([&]{ p1.put_the_fence(true, p2, 4, 0, 5, 1, true, g); },
                 fence_error, "Horizontal fence on left border");
    expect_error([&]{ p1.put_the_fence(true, p2, 4, field_size,
                                       5, field_size + 1, true, g); },
                 fence_error, "Horizontal fence on right border");

    // вертикальные на верхней / нижней границе
    expect_error([&]{ p1.put_the_fence(true, p2, 0, 4, 1, 5, false, g); },
                 fence_error, "Vertical fence on top border");
    expect_error([&]{ p1.put_the_fence(true, p2, field_size, 4,
                                       field_size + 1, 5, false, g); },
                 fence_error, "Vertical fence on bottom border");
    // вертикальные на левой / правой границе
    expect_error([&]{ p1.put_the_fence(true, p2, 5, 0, 6, 1, false, g); },
                 fence_error, "Vertical fence on left border");
    expect_error([&]{ p1.put_the_fence(true, p2, 5, field_size,
                                       6, field_size + 1, false, g); },
                 fence_error, "Vertical fence on right border");

    // угловые
    expect_error([&]{ p1.put_the_fence(true, p2, 0, 0, 1, 1, true, g); },
                 fence_error, "Fence in the corner");

    check(p1.get_fences_num() == start_fences_num,
          "Rejected border fences did not spend a fence");
}

void test_no_way() {
    // Полное окружение (2,2) внутренними заборами — без граничных.
    Grid g;
    Player p1(2, 2), p2(9, 5);

    expect_no_error([&]{ p2.put_the_fence(false, p1, 1, 1, 2, 2, true,  g); },
                    "Fence 1 (up of player1)");
    expect_no_error([&]{ p2.put_the_fence(false, p1, 2, 2, 3, 3, true,  g); },
                    "Fence 2 (down of player1)");
    expect_no_error([&]{ p2.put_the_fence(false, p1, 2, 1, 3, 2, false, g); },
                    "Fence 3 (left of player1)");
    expect_error([&]{ p2.put_the_fence(false, p1, 1, 2, 2, 3, false, g); },
                 no_way_error,
                 "Fence 4 (right of player1) -> no_way_error");

    check(g.go_right(2, 2),
          "Enclosing fence rolled back (right of (2,2) restored)");
}

void test_no_fences_left() {
    Grid g;
    Player p1(5, 5), p2(9, 5);

    int coords[10][4] = {
        {2,1,3,2}, {2,3,3,4}, {2,5,3,6}, {2,7,3,8},
        {5,1,6,2}, {5,3,6,4}, {5,5,6,6}, {5,7,6,8},
        {7,1,8,2}, {7,3,8,4}
    };
    for (int i = 0; i < 10; ++i) {
        p1.put_the_fence(true, p2,
                         coords[i][0], coords[i][1],
                         coords[i][2], coords[i][3], true, g);
    }
    check(p1.get_fences_num() == 0, "All 10 fences spent");

    expect_error([&]{ p1.put_the_fence(true, p2, 4, 1, 5, 2, true, g); },
                 no_fences_left, "No fences left -> no_fences_left");
}

void test_unblock_errors() {
    Grid g;
    expect_error([&]{ g.unblock_cells(5, 5, 6, 6, true); },
                 fence_not_exist_error, "Removing nonexistent horizontal fence");
    expect_error([&]{ g.unblock_cells(5, 5, 6, 6, false); },
                 fence_not_exist_error, "Removing nonexistent vertical fence");

    // угол
    expect_error([&]{ g.unblock_cells(0, 0, 1, 1, true);  },
                 not_deletable_fence, "Removing a corner fence");
    expect_error([&]{ g.unblock_cells(0, 0, 1, 1, false); },
                 not_deletable_fence, "Removing a corner fence (vertical)");

    // все остальные грани
    expect_error([&]{ g.unblock_cells(0, 3, 1, 4, false); },
                 not_deletable_fence, "Removing vertical fence on top border");
    expect_error([&]{ g.unblock_cells(field_size, 3, field_size + 1, 4, false); },
                 not_deletable_fence, "Removing vertical fence on bottom border");
    expect_error([&]{ g.unblock_cells(3, 0, 4, 1, true); },
                 not_deletable_fence, "Removing horizontal fence on left border");
    expect_error([&]{ g.unblock_cells(3, field_size, 4, field_size + 1, true); },
                 not_deletable_fence, "Removing horizontal fence on right border");

    // некорректная геометрия
    expect_error([&]{ g.unblock_cells(5, 5, 7, 7, true); },
                 neighbor_fence_error, "Removing non-adjacent cells");
    expect_error([&]{ g.unblock_cells(5, 5, 5, 6, true); },
                 diagonal_fence_error, "Removing cells in the same column");
}

void test_find_way_at_finish() {
    Grid g;
    auto r1 = find_way_first(g, 1, 5, 5, 5);
    check(r1.first == 0, "find_way_first: 0 if player already at finish");
    check(r1.second == std::make_pair(1, 5),
          "find_way_first: returns current position");

    auto r2 = find_way_second(g, field_size, 5, 5, 5);
    check(r2.first == 0, "find_way_second: 0 if player already at finish");
    check(r2.second == std::make_pair(field_size, 5),
          "find_way_second: returns current position");
}

void test_find_way_counts() {
    Grid g;
    auto r1 = find_way_first(g, 2, 5, 5, 5);
    check(r1.first == 1, "find_way_first: length 1 from (2,5)");

    auto r2 = find_way_first(g, 3, 5, 5, 5);
    check(r2.first == 2, "find_way_first: length 2 from (3,5)");

    auto r3 = find_way_first(g, 5, 5, 9, 5);
    check(r3.first == 4, "find_way_first: length 4 from (5,5)");
    check(r3.second == std::make_pair(4, 5),
          "find_way_first: first step is up");

    auto r4 = find_way_second(g, 8, 5, 5, 5);
    check(r4.first == 1, "find_way_second: length 1 from (8,5)");

    auto r5 = find_way_second(g, 5, 5, 1, 5);
    check(r5.first == 4, "find_way_second: length 4 from (5,5)");
    check(r5.second == std::make_pair(6, 5),
          "find_way_second: first step is down");
}

void test_find_way_no_path() {
    // окружение (2,2) внутренними заборами
    Grid g;
    g.block_cells(1, 1, 2, 2, true);
    g.block_cells(2, 2, 3, 3, true);
    g.block_cells(2, 1, 3, 2, false);
    g.block_cells(1, 2, 2, 3, false);

    auto r1 = find_way_first(g, 2, 2, 9, 5);
    check(r1.first == -1, "find_way_first: -1 if no path exists");
    check(r1.second == std::make_pair(-1, -1),
          "find_way_first: {-1,{-1,-1}} when no path");
}

void test_find_way_second_no_path() {
    Grid g;
    g.block_cells(1, 1, 2, 2, true);
    g.block_cells(2, 2, 3, 3, true);
    g.block_cells(2, 1, 3, 2, false);
    g.block_cells(1, 2, 2, 3, false);

    auto r = find_way_second(g, 2, 2, 9, 5);
    check(r.first == -1, "find_way_second: -1 if no path exists");
}

void test_choose_a_move_winner_p1() {
    Game g;
    Player p1(1, 5), p2(5, 5);
    expect_error([&]{ g.choose_a_move(p1, p2, g.field); },
                 winner, "choose_a_move: winner if Player1 is at finish");
}

void test_choose_a_move_winner_p2() {
    Game g;
    Player p1(5, 5), p2(9, 5);
    expect_error([&]{ g.choose_a_move(p1, p2, g.field); },
                 winner, "choose_a_move: winner if Player2 is at finish");
}

void test_choose_a_move_no_way() {
    Game g;
    Player p1(2, 2), p2(5, 5);

    g.field.block_cells(1, 1, 2, 2, true);
    g.field.block_cells(2, 2, 3, 3, true);
    g.field.block_cells(2, 1, 3, 2, false);
    g.field.block_cells(1, 2, 2, 3, false);

    expect_error([&]{ g.choose_a_move(p1, p2, g.field); },
                 no_way_error,
                 "choose_a_move: no_way if Player1 is enclosed");
}

void test_choose_a_move_runs() {
    Game g;
    auto p2_before = g.Player2.get_position();
    int  f_before  = g.Player2.get_fences_num();

    expect_no_error([&]{ g.choose_a_move(g.Player1, g.Player2, g.field); },
                    "choose_a_move runs without error from initial position");

    bool moved  = g.Player2.get_position()      != p2_before;
    bool placed = g.Player2.get_fences_num()    <  f_before;
    check(moved || placed,
          "choose_a_move: Player2 either moved or placed a fence");
}

void test_choose_a_move_takes_immediate_win() {
    Game g;
    g.Player1 = Player(2, 1);
    g.Player2 = Player(field_size - 1, 1);
    const int fences_before = g.Player2.get_fences_num();

    g.choose_a_move(g.Player1, g.Player2, g.field);

    check(g.Player2.get_position() == std::make_pair(field_size, 1),
          "choose_a_move: bot takes the winning step");
    check(g.Player2.get_fences_num() == fences_before,
          "choose_a_move: winning step does not spend a fence");
}

void test_find_best_way() {
    Grid g;
    Game game;
    auto r1 = game.find_best_way(true,  g, 5, 5, 9, 5);
    check(r1.first == 4, "find_best_way(player1) returns 4");
    auto r2 = game.find_best_way(false, g, 5, 5, 1, 5);
    check(r2.first == 4, "find_best_way(player2) returns 4");
}

int main() {
    std::cout << "=========== Running tests ===========\n";

    try {
        test_grid_borders();
        test_player_construction();
        test_basic_moves();
        test_move_errors();
        test_move_through_fence();
        test_jump_straight();
        test_jump_side_blocked_straight();
        test_jump_side_fail();

        test_fence_placement();
        test_vertical_fence_placement();
        test_fence_errors();
        test_border_fences_forbidden();   // было test_valid_border_fence
        test_no_way();
        test_no_fences_left();
        test_unblock_errors();

        test_find_way_at_finish();
        test_find_way_counts();
        test_find_way_no_path();
        test_find_way_second_no_path();

        test_choose_a_move_winner_p1();
        test_choose_a_move_winner_p2();
        test_choose_a_move_no_way();
        test_choose_a_move_runs();
        test_choose_a_move_takes_immediate_win();
        test_find_best_way();
    } catch (const Error& e) {
        std::cerr << "\nUNCAUGHT ERROR: " << e.what() << "\n";
        ++failed;
    } catch (const std::exception& e) {
        std::cerr << "\nUNCAUGHT EXCEPTION: " << e.what() << "\n";
        ++failed;
    } catch (...) {
        std::cerr << "\nUNKNOWN UNCAUGHT EXCEPTION\n";
        ++failed;
    }

    std::cout << "\n=========== Result ===========\n";
    std::cout << "Passed : " << passed << "\n";
    std::cout << "Failed : " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
