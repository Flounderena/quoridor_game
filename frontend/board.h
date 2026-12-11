#pragma once
#include <FL/Fl_Widget.H>

class App;

class Board : public Fl_Widget {
    App* app;
public:
    Board(int x, int y, int w, int h, App* a);
    void resize(int X, int Y, int W, int H) override;
    void draw() override;
    int handle(int e) override;
};
