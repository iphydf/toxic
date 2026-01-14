#include "curses.h"
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_BUFFER 1024
#define INPUT_BUFFER_SIZE 4096

/* Globals */
WINDOW *stdscr = NULL;
int LINES = 25;
int COLS = 80;
int COLORS = 256;
int COLOR_PAIRS = 256;

static char input_queue[INPUT_BUFFER_SIZE];
static int input_head = 0;
static int input_tail = 0;

/* Helper to allocate window lines */
static void alloc_window_lines(WINDOW *win) {
    win->_line = malloc(sizeof(chtype*) * win->_maxy);
    for (int i = 0; i < win->_maxy; i++) {
        win->_line[i] = malloc(sizeof(chtype) * win->_maxx);
        for (int j = 0; j < win->_maxx; j++) {
            win->_line[i][j] = ' ';
        }
    }
}

/* Helper to free window lines */
static void free_window_lines(WINDOW *win) {
    if (win->_line) {
        for (int i = 0; i < win->_maxy; i++) {
            free(win->_line[i]);
        }
        free(win->_line);
    }
}

WINDOW *initscr(void) {
    if (stdscr) return stdscr;
    stdscr = malloc(sizeof(WINDOW));
    memset(stdscr, 0, sizeof(WINDOW));
    stdscr->_maxy = LINES;
    stdscr->_maxx = COLS;
    alloc_window_lines(stdscr);
    return stdscr;
}

int endwin(void) {
    if (stdscr) {
        free_window_lines(stdscr);
        free(stdscr);
        stdscr = NULL;
    }
    return OK;
}

int refresh(void) { return OK; }
int clear(void) { return wclear(stdscr); }
int cbreak(void) { return OK; }
int noecho(void) { return OK; }
int nonl(void) { return OK; }
int keypad(WINDOW *win, bool bf) { return OK; }
int nodelay(WINDOW *win, bool bf) { return OK; }
void timeout(int delay) {}
int curs_set(int visibility) { return OK; }
int beep(void) { return OK; }

bool has_colors(void) { return true; }
int start_color(void) { return OK; }
int init_pair(short pair, short f, short b) { return OK; }
int init_color(short color, short r, short g, short b) { return OK; }
int assume_default_colors(int f, int b) { return OK; }

WINDOW *newwin(int nlines, int ncols, int begin_y, int begin_x) {
    WINDOW *win = malloc(sizeof(WINDOW));
    memset(win, 0, sizeof(WINDOW));
    win->_maxy = nlines == 0 ? LINES : nlines;
    win->_maxx = ncols == 0 ? COLS : ncols;
    win->_begy = begin_y;
    win->_begx = begin_x;
    alloc_window_lines(win);
    return win;
}

int delwin(WINDOW *win) {
    if (!win) return ERR;
    /* If subwin, don't free lines as they point to parent (not implemented fully here for simplicity, we alloc separate buffers for subwins in this mock to avoid complex memory management) */
    free_window_lines(win);
    free(win);
    return OK;
}

/* For this mock, subwin creates a separate window for simplicity, 
   ignoring the shared memory aspect of real ncurses subwins. 
   Tests usually verify output by checking specific windows. */
WINDOW *subwin(WINDOW *orig, int nlines, int ncols, int begin_y, int begin_x) {
    return newwin(nlines, ncols, begin_y, begin_x);
}

int mvwin(WINDOW *win, int y, int x) {
    if (!win) return ERR;
    win->_begy = y;
    win->_begx = x;
    return OK;
}

int wresize(WINDOW *win, int lines, int columns) {
    // Realloc not implemented for mock, tests shouldn't trigger this often or we can just leak/realloc
    return OK; 
}

int getcurx(WINDOW *win) { return win ? win->_curx : ERR; }

int waddch(WINDOW *win, const chtype ch) {
    if (!win) return ERR;
    if (win->_cury >= win->_maxy || win->_curx >= win->_maxx) return ERR;
    
    char c = (char)(ch & 0xFF);
    if (c == '\n') {
        win->_cury++;
        win->_curx = 0;
    } else if (c == '\r') {
        win->_curx = 0;
    } else {
        win->_line[win->_cury][win->_curx] = ch;
        win->_curx++;
        if (win->_curx >= win->_maxx) {
            win->_curx = 0;
            win->_cury++;
        }
    }
    return OK;
}

int mvwaddch(WINDOW *win, int y, int x, const chtype ch) {
    if (wmove(win, y, x) == ERR) return ERR;
    return waddch(win, ch);
}

int waddstr(WINDOW *win, const char *str) {
    while (*str) {
        waddch(win, *str++);
    }
    return OK;
}

int waddnwstr(WINDOW *win, const wchar_t *wstr, int n) {
    if (!win || !wstr) return ERR;
    int i = 0;
    while (*wstr && (n == -1 || i < n)) {
        waddch(win, (chtype)*wstr++);
        i++;
    }
    return OK;
}

int wprintw(WINDOW *win, const char *fmt, ...) {
    va_list args;
    char buf[MAX_BUFFER];
    va_start(args, fmt);
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wformat-nonliteral"
    vsnprintf(buf, MAX_BUFFER, fmt, args);
#pragma clang diagnostic pop
    va_end(args);
    return waddstr(win, buf);
}

int mvwprintw(WINDOW *win, int y, int x, const char *fmt, ...) {
    if (wmove(win, y, x) == ERR) return ERR;
    va_list args;
    char buf[MAX_BUFFER];
    va_start(args, fmt);
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wformat-nonliteral"
    vsnprintf(buf, MAX_BUFFER, fmt, args);
#pragma clang diagnostic pop
    va_end(args);
    return waddstr(win, buf);
}

int wmove(WINDOW *win, int y, int x) {
    if (!win) return ERR;
    if (y < 0 || x < 0 || y >= win->_maxy || x >= win->_maxx) return ERR;
    win->_cury = y;
    win->_curx = x;
    return OK;
}

int wclear(WINDOW *win) {
    if (!win) return ERR;
    for (int i = 0; i < win->_maxy; i++) {
        for (int j = 0; j < win->_maxx; j++) {
            win->_line[i][j] = ' ';
        }
    }
    win->_cury = 0;
    win->_curx = 0;
    return OK;
}

int werase(WINDOW *win) { return wclear(win); }
int wrefresh(WINDOW *win) { return OK; }
int wnoutrefresh(WINDOW *win) { return OK; }
int doupdate(void) { return OK; }
int wbkgd(WINDOW *win, chtype ch) { return OK; }
int wattron(WINDOW *win, int attrs) { return OK; }
int wattroff(WINDOW *win, int attrs) { return OK; }

int box(WINDOW *win, chtype verch, chtype horch) {
    // Simple box implementation
    if (!win) return ERR;
    wborder(win, verch, verch, horch, horch, 0, 0, 0, 0);
    return OK;
}

int wborder(WINDOW *win, chtype ls, chtype rs, chtype ts, chtype bs, chtype tl, chtype tr, chtype bl, chtype br) {
    if (!win) return ERR;
    // Draw logic omitted for brevity, just OK
    return OK;
}

int mvwhline(WINDOW *win, int y, int x, chtype ch, int n) {
    if (wmove(win, y, x) == ERR) return ERR;
    for (int i = 0; i < n; i++) waddch(win, ch);
    return OK;
}

int mvwvline(WINDOW *win, int y, int x, chtype ch, int n) {
    if (wmove(win, y, x) == ERR) return ERR;
    // vline moves y down
    int cy = win->_cury;
    int cx = win->_curx;
    for (int i = 0; i < n; i++) {
        if (cy + i < win->_maxy) {
            win->_line[cy + i][cx] = ch;
        }
    }
    return OK;
}

int touchwin(WINDOW *win) { return OK; }
int scrollok(WINDOW *win, bool bf) { return OK; }

/* Input Handling */
void fake_ncurses_inject_input(const char *input) {
    while (*input && ((input_tail + 1) % INPUT_BUFFER_SIZE) != input_head) {
        input_queue[input_tail] = *input++;
        input_tail = (input_tail + 1) % INPUT_BUFFER_SIZE;
    }
}

int getch(void) {
    if (input_head == input_tail) return ERR;
    int ch = input_queue[input_head];
    input_head = (input_head + 1) % INPUT_BUFFER_SIZE;
    return ch;
}

int wgetch(WINDOW *win) { return getch(); }
int ungetch(int ch) { return OK; } /* Not implemented */

#ifdef HAVE_WIDECHAR
int wget_wch(WINDOW *win, wint_t *wch) {
    int ch = getch();
    if (ch == ERR) return ERR;
    *wch = ch;
    return OK;
}
#endif

/* Inspection */
char fake_ncurses_get_char_at(WINDOW *win, int y, int x) {
    if (!win || y < 0 || y >= win->_maxy || x < 0 || x >= win->_maxx) return 0;
    return (char)(win->_line[y][x] & 0xFF);
}

void fake_ncurses_reset(void) {
    input_head = input_tail = 0;
    // Ideally clear stdscr
}


