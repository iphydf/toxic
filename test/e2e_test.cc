#include <gtest/gtest.h>
#include "../src/toxic.h"
#include "fake_ncurses/curses.h"

// Access hidden globals or externs if necessary
extern WINDOW *stdscr;

TEST(E2E, InitAndDraw) {
    // Basic test to verify we can link and call ncurses functions through the fake
    initscr();
    mvwaddch(stdscr, 5, 5, 'X');
    EXPECT_EQ(fake_ncurses_get_char_at(stdscr, 5, 5), 'X');
    endwin();
}
