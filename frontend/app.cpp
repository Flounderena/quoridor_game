#include "app.h"
#include "board.h"
#include <FL/fl_draw.H>

bool App::check_winner() {
    if (game->Player1.get_position().first == 1) {
        finished = true; message = "Победил игрок 1!"; return true;
    }
    if (game->Player2.get_position().first == field_size) {
        finished = true;
        message = vs_computer ? "Победил компьютер!" : "Победил игрок 2!";
        return true;
    }
    return false;
}

void App::refresh() {
    turn_box->copy_label(finished ? "Игра окончена"
                                  : (first_turn ? "Ход: игрок 1"
                                                : (vs_computer ? "Ход: компьютер" : "Ход: игрок 2")));
    std::string s = "Стены: " + std::to_string(game->Player1.get_fences_num()) +
                    " / " + std::to_string(game->Player2.get_fences_num());
    fences_box->copy_label(s.c_str());
    message_box->copy_label(message.c_str());
    board->redraw();
}

void App::after_move() {
    if (check_winner())
        return;

    if (vs_computer && first_turn) {
        first_turn = false;
        try {
            game->choose_a_move(game->Player1, game->Player2, game->field);
            if (!check_winner())
                first_turn = true;
        } catch (const Error& e) {
            message = std::string("Ошибка компьютера: ") + e.what();
            finished = true;
        }
    } else {
        first_turn = !first_turn;
    }
}

void App::click_cell(int r, int c) {
    if (finished || (vs_computer && !first_turn)) return;
    Player& player = first_turn ? game->Player1 : game->Player2;
    Player& other  = first_turn ? game->Player2 : game->Player1;
    try {
        if (!wall_mode)
            player.move_pawn(r, c, game->field, other);
        else {
            if (r >= field_size || c >= field_size)
                throw Error("Для стены выбери клетку в рядах и столбцах 1–8");
            player.put_the_fence(first_turn, other, r, c, r + 1, c + 1,
                                 wall_mode == 1, game->field);
        }
        message = wall_mode ? "Стена установлена" : "Ход выполнен";
        wall_mode = 0;
        after_move();
    } catch (const Error& e) {
        message = e.what();
    }
    refresh();
}

void App::new_game() {
    game = std::make_unique<Game>();
    first_turn = true;
    finished = false;
    wall_mode = 0;
    vs_computer = mode_choice->value() == 0;
    message = "Новая игра. Ходит игрок 1";
    refresh();
}

void App::layout() {
    int W = w(), H = h();
    int left = 24, top = 20, gap = 34, right = 24, bottom = 24;
    int panel_min = 210;

    int board_h = H - 82 - bottom;
    int board_w_max = W - left - gap - panel_min - right;
    int board_size = board_h < board_w_max ? board_h : board_w_max;
    if (board_size < 160) board_size = 160;

    int px = left + board_size + gap;
    int panel_w = W - px - right;
    if (panel_w < panel_min) panel_w = panel_min;

    int btn_h = 68, btn_gap = 14, by = 330;

    title_box->resize(left, top, board_size, 38);
    board->resize(left, 82, board_size, board_size);

    mode_label->resize(px, 80, panel_w, 26);
    mode_choice->resize(px, 108, panel_w, 30);
    turn_box->resize(px, 160, panel_w, 32);
    fences_box->resize(px, 196, panel_w, 30);
    message_box->resize(px, 236, panel_w, 76);

    move_btn->resize(px, by, panel_w, btn_h);
    by += btn_h + btn_gap;

    horiz_btn->resize(px, by, panel_w, btn_h);
    by += btn_h + btn_gap;

    vert_btn->resize(px, by, panel_w, btn_h);
    by += btn_h + btn_gap;

    restart_btn->resize(px, by, panel_w, btn_h);
}

App::App() : Fl_Window(1000, 660, "Коридор") {
    begin();
    board = new Board(24, 82, 522, 522, this);

    title_box = new Fl_Box(24, 20, 522, 38, "КОРИДОР");
    mode_label = new Fl_Box(580, 80, 210, 26, "Режим игры:");

    move_btn    = new Fl_Button(580, 330, 210, 36, "Перемещение");
    horiz_btn   = new Fl_Button(580, 374, 210, 36, "Поставить стену —");
    vert_btn    = new Fl_Button(580, 418, 210, 36, "Поставить стену |");
    restart_btn = new Fl_Button(580, 476, 210, 36, "Новая игра");

    move_btn->labelsize(20);
    horiz_btn->labelsize(20);
    vert_btn->labelsize(20);
    restart_btn->labelsize(20);

    mode_choice = new Fl_Choice(580, 108, 210, 30);
    mode_choice->add("Против компьютера");
    mode_choice->add("Два игрока");
    mode_choice->value(0);

    turn_box    = new Fl_Box(580, 160, 210, 32, "Ход: игрок 1");
    fences_box  = new Fl_Box(580, 196, 210, 30, "Стены: 10 / 10");
    message_box = new Fl_Box(580, 236, 210, 76, message.c_str());
    message_box->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_WRAP);

    title_box->labelsize(28);
    mode_label->labelsize(22);
    mode_choice->textsize(20);
    turn_box->labelsize(22);
    fences_box->labelsize(22);
    message_box->labelsize(20);

    move_btn->callback([](Fl_Widget*, void* p) {
        auto* a = static_cast<App*>(p);
        a->wall_mode = 0;
        a->message = "Выбрано перемещение";
        a->refresh();
    }, this);
    horiz_btn->callback([](Fl_Widget*, void* p) {
        auto* a = static_cast<App*>(p);
        a->wall_mode = 1;
        a->message = "Кликни по верхней левой клетке места для стены";
        a->refresh();
    }, this);
    vert_btn->callback([](Fl_Widget*, void* p) {
        auto* a = static_cast<App*>(p);
        a->wall_mode = 2;
        a->message = "Кликни по верхней левой клетке места для стены";
        a->refresh();
    }, this);
    restart_btn->callback([](Fl_Widget*, void* p) {
        static_cast<App*>(p)->new_game();
    }, this);
    end();

    size_range(1000, 660);
    resizable(board);

    layout();
    color(FL_WHITE);
    refresh();
}

void App::resize(int X, int Y, int W, int H) {
    Fl_Window::resize(X, Y, W, H);
    layout();
}
