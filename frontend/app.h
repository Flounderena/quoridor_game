#pragma once
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Choice.H>
#include <memory>
#include <string>
#include "../backend/algorithm.h"

class Board;

class App : public Fl_Window {
    std::unique_ptr<Game> game = std::make_unique<Game>();
    Board* board{};
    Fl_Box *turn_box{}, *fences_box{}, *message_box{};
    Fl_Choice* mode_choice{};
    bool first_turn = true, vs_computer = true, finished = false;
    int wall_mode = 0;
    std::string message = "Выберите действие и нажмите на поле";
    Fl_Box *title_box{}, *mode_label{};
    Fl_Button *move_btn{}, *horiz_btn{}, *vert_btn{}, *restart_btn{};

    bool check_winner();
    void refresh();
    void after_move();
    void click_cell(int r, int c);
    void new_game();
    void layout();

public:
    App();
    void resize(int X, int Y, int W, int H) override;
    friend class Board;
};
