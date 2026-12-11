#pragma once

#include <string>
#include <exception>
#include <utility>

const int start_fences_num = 10;
const int field_size = 9;

const std::string fence_error = "You can't put a fence here";
const std::string neighbor_fence_error = "You can put fences only on the neighboring cells";
const std::string diagonal_fence_error = "Choose the diagonal cells";

const std::string same_cell_error = "It's the same cell";
const std::string neighbor_cell_error = "You can move only on the neighbor cell";
const std::string diagonal_movement_error = "You can't move diagonal";
const std::string out_of_the_field_error = "You're out of the field";
const std::string go_to_the_fence_error = "There's a fence";
const std::string fence_not_exist_error = "There's no fence";
const std::string not_deletable_fence = "You can't delete this fence";

const std::string no_way_error = "You've left me no choice(";
const std::string winner = "We've already have a winner!";
const std::string no_fences_left = "You have no fences left";

struct Error : public std::exception {
    explicit Error(std::string err) : contain(std::move(err)) {}
    const char* what() const noexcept override { return contain.c_str(); }
    std::string contain;
};
