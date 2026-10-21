# quoridor_game
the code for qouridor game for one or two players
Backend:
utils.h
contains the description and declaration of 3 classes, 1 struct and constant variables:
1. Struct Error to make try/catch block easier to use
2. Class Cell -- describes the field cell, has four freedoms and shows, in wich direction the player can go
3. Class Grid -- game field, the table of Cells, its size = field_size + 2
4. Class Player -- the player itself, contains the position on the field in (x, y) coordinates and the number of fences left in the inventory. The game is not made for 3 and more players. So it is only for two or for one (with the computer).

utils.cpp
It splits in three parts for every class.
First is Cell: the description of the methods of the class
1. void Cell::block_left() (right, up, down) -- blocks stated freedom
2. void Cell::unblock_left() (right, up, down) -- unblocks stated freedom
3. bool Cell::if_left() (right, up, down) -- asks if there's opportynity to go to the stated direction

Second is Grid: the description of the methods of the class
1. void Grid::block_cells(int first_x, int first_y, int second_x, int second_y, bool horizontal) -- puts the fence on the field
2. void unblock_cells(int first_x, int first_y, int second_x, int second_y, bool horizontal) -- deletes the fence from the field
3. bool go_up(int x, int y) (down, left, right) -- returns if the player can go to the stated direction
4. Cell& get_cell(int x, int y) -- returns Cell on the stated coordinates

Third is Player: the description of the methods of the class
1. void move_pawn(int x, int y, Grid& grid) -- changes the coordinates of the player to stated if it is possible
2. std::pair<int, int> get_position() -- returns the position of the player
3. int get_fences_num() -- returns the amount of the fences in the inventory
4. void put_the_fence(bool first_player, Player& another_player, int first_x, int first_y, int second_x, int second_y, bool horizontal, Grid& grid) -- puts the fence to the field (like players step), it's important to interact with field through the player
5. void delete_fence(int first_x, int first_y, int second_x, int second_y, bool horizontal, Grid& grid) -- deletes the fence from the field (like players step)


algorithm.cpp
The code for the computer to play with user. User always plays as a first_player and computer as a second_player.
Functions:
1. std::pair<int, std::pair<int, int>> bfs_pl_1(Grid& grid, int x, int y) -- finds the shortest way and the first step for player_1, returns {len, {x, y}} if there's a way and {-1, {-1, -1}} if there isn't
2. std::pair<int, std::pair<int, int>> bfs_pl_2(Grid& grid, int x, int y) -- finds the shortest way and the first step for player_1, returns {len, {x, y}} if there's a way and {-1, {-1, -1}} if there isn't
3. std::pair<bool, std::pair<int, int>>  find_best_fence(Player& player2, Player& player1, Grid& grid, int min_way) -- finds the best place for the fence, returns {horizontal, {x, y}}, where {x, y} -- coordinates of the high_left cell (the second cell is {x + 1, y + 1}) and {false, {-1, -1}} if there's no beneficial place for the fence
4. void choose_a_move(Player& player1, Player& player2, Grid& grid) -- makes a step for the player_2 (computer)

