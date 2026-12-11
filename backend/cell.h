#pragma once

// a cell of the field, contains for freedoms (or no), where you can (or can't) go

class Cell {
public:
    Cell() {
        left = true;
        right = true;
        up = true;
        down = true;
    }
    ~Cell() = default;

    void block_down();
    void block_up();
    void block_left();
    void block_right();

    void unblock_down();
    void unblock_up();
    void unblock_left();
    void unblock_right();

    bool if_up() const;
    bool if_down() const;
    bool if_left() const;
    bool if_right() const;

private:
    bool left, right, up, down;
};
