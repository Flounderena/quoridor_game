#include "board.h"
#include "app.h"
#include "algorithm.h"
#include <FL/fl_draw.H>
#include <FL/Fl.H>

Board::Board(int x, int y, int w, int h, App* a)
    : Fl_Widget(x, y, w, h), app(a) {}

void Board::resize(int X, int Y, int W, int H) {
    int s = W < H ? W : H;
    Fl_Widget::resize(X, Y, s, s);
}

void Board::draw() {
    const int cell = w() / field_size;
    fl_color(fl_rgb_color(248, 246, 238));
    fl_rectf(x(), y(), w(), h());

    for (int r = 1; r <= field_size; ++r) {
        for (int c = 1; c <= field_size; ++c) {
            fl_color((r + c) % 2 ? fl_rgb_color(232, 224, 207) : fl_rgb_color(245, 239, 226));
            int px = x() + (c - 1) * cell;
            int py = y() + (r - 1) * cell;
            fl_rectf(px, py, cell, cell);
            fl_color(fl_rgb_color(185, 176, 159));
            fl_rect(px, py, cell, cell);
        }
    }

    const Grid& g = app->game->field;

    fl_color(fl_rgb_color(112, 70, 37));
    fl_line_style(FL_SOLID, 9);

    for (int r = 1; r < field_size; ++r) {
        for (int c = 1; c < field_size; ++c) {
            if (!g.go_down(r, c) && !g.go_down(r, c + 1))
                fl_line(x() + (c - 1) * cell + 4, y() + r * cell,
                        x() + (c + 1) * cell - 4, y() + r * cell);
        }
    }

    for (int r = 1; r < field_size; ++r) {
        for (int c = 1; c < field_size; ++c) {
            if (!g.go_right(r, c) && !g.go_right(r + 1, c))
                fl_line(x() + c * cell, y() + (r - 1) * cell + 4,
                        x() + c * cell, y() + (r + 1) * cell - 4);
        }
    }

    fl_line_style(0);

    auto pawn = [&](Player& p, Fl_Color color) {
        auto pos = p.get_position();
        int cx = x() + (pos.second - 1) * cell + cell / 2;
        int cy = y() + (pos.first - 1) * cell + cell / 2;

        int d = cell / 2;
        if (d < 4) d = 4;

        fl_color(color);
        fl_pie(cx - d / 2, cy - d / 2, d, d, 0, 360);
        fl_color(FL_WHITE);
        fl_arc(cx - d / 2, cy - d / 2, d, d, 0, 360);
    };

    pawn(app->game->Player1, fl_rgb_color(48, 105, 190));
    pawn(app->game->Player2, fl_rgb_color(190, 65, 58));

    fl_color(FL_BLACK);
    fl_rect(x(), y(), w(), h());
}

int Board::handle(int e) {
    if (e != FL_PUSH || Fl::event_button() != FL_LEFT_MOUSE) {
        return Fl_Widget::handle(e);
    }

    int c = (Fl::event_x() - x()) / (w() / field_size) + 1;
    int r = (Fl::event_y() - y()) / (h() / field_size) + 1;
    if (r >= 1 && r <= field_size && c >= 1 && c <= field_size) {
        app->click_cell(r, c);
    }
    return 1;
}
