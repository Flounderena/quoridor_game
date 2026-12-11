#include "cell.h"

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
