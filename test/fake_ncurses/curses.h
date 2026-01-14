#ifndef CURSES_H
#define CURSES_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <wchar.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ERR (-1)
#define OK (0)

/* Colors */
#define COLOR_BLACK   0
#define COLOR_RED     1
#define COLOR_GREEN   2
#define COLOR_YELLOW  3
#define COLOR_BLUE    4
#define COLOR_MAGENTA 5
#define COLOR_CYAN    6
#define COLOR_WHITE   7

/* Attributes */
#define A_NORMAL     0
#define A_BOLD       (1U << 8)
#define A_UNDERLINE  (1U << 9)
#define A_REVERSE    (1U << 10)
#define A_BLINK      (1U << 11)
#define A_DIM        (1U << 12)

#define COLOR_PAIR(n) ((unsigned long)(n) << 16)

/* Keys */
#define KEY_DOWN      0402
#define KEY_UP        0403
#define KEY_LEFT      0404
#define KEY_RIGHT     0405
#define KEY_HOME      0406
#define KEY_BACKSPACE 0407
#define KEY_F0        0410
#define KEY_F(n)      (KEY_F0+(n))
#define KEY_DC        0512
#define KEY_IC        0513
#define KEY_NPAGE     0522
#define KEY_PPAGE     0523
#define KEY_END       0550

/* ACS (Line Drawing) - simplified */
#define ACS_ULCORNER '+'
#define ACS_LLCORNER '+'
#define ACS_URCORNER '+'
#define ACS_LRCORNER '+'
#define ACS_RTEE     '+'
#define ACS_LTEE     '+'
#define ACS_BTEE     '+'
#define ACS_TTEE     '+'
#define ACS_HLINE    '-'
#define ACS_VLINE    '|'
#define ACS_PLUS     '+'

typedef unsigned long chtype;
typedef unsigned long attr_t;
typedef struct _win_st WINDOW;

/* Global variables */
extern WINDOW *stdscr;
extern int LINES;
extern int COLS;
extern int COLORS;
extern int COLOR_PAIRS;

/* Core functions */
WINDOW *initscr(void);
int endwin(void);
int refresh(void);
int clear(void);
int cbreak(void);
int noecho(void);
int nonl(void);
int keypad(WINDOW *win, bool bf);
int nodelay(WINDOW *win, bool bf);
void timeout(int delay);
int curs_set(int visibility);
int beep(void);

/* Color */
bool has_colors(void);
int start_color(void);
int init_pair(short pair, short f, short b);
int init_color(short color, short r, short g, short b);
int assume_default_colors(int f, int b);

/* Window management */
WINDOW *newwin(int nlines, int ncols, int begin_y, int begin_x);
int delwin(WINDOW *win);
WINDOW *subwin(WINDOW *orig, int nlines, int ncols, int begin_y, int begin_x);
int mvwin(WINDOW *win, int y, int x);
int wresize(WINDOW *win, int lines, int columns);

/* Macros for getmaxyx/getyx to match ncurses API which modifies arguments */
/* Initialize output vars to 0 if win is null to avoid -Wsometimes-uninitialized */
#define getmaxyx(win, y, x) do { if(win) { (y) = (win)->_maxy; (x) = (win)->_maxx; } else { (y) = 0; (x) = 0; } } while(0)
#define getyx(win, y, x)    do { if(win) { (y) = (win)->_cury; (x) = (win)->_curx; } else { (y) = 0; (x) = 0; } } while(0)

int getcurx(WINDOW *win);

/* Output */
int waddch(WINDOW *win, const chtype ch);
int mvwaddch(WINDOW *win, int y, int x, const chtype ch);
int waddstr(WINDOW *win, const char *str);
int waddnwstr(WINDOW *win, const wchar_t *wstr, int n);
int wprintw(WINDOW *win, const char *fmt, ...);
int mvwprintw(WINDOW *win, int y, int x, const char *fmt, ...);
int wmove(WINDOW *win, int y, int x);
int wclear(WINDOW *win);
int werase(WINDOW *win);
int wrefresh(WINDOW *win);
int wnoutrefresh(WINDOW *win);
int doupdate(void);
int wbkgd(WINDOW *win, chtype ch);
int wattron(WINDOW *win, int attrs);
int wattroff(WINDOW *win, int attrs);
int box(WINDOW *win, chtype verch, chtype horch);
int wborder(WINDOW *win, chtype ls, chtype rs, chtype ts, chtype bs, chtype tl, chtype tr, chtype bl, chtype br);
int mvwhline(WINDOW *win, int y, int x, chtype ch, int n);
int mvwvline(WINDOW *win, int y, int x, chtype ch, int n);
int touchwin(WINDOW *win);
int scrollok(WINDOW *win, bool bf);

/* Convenience macros */
#define move(y, x) wmove(stdscr, y, x)

/* Input */
int getch(void);
int wgetch(WINDOW *win);
int ungetch(int ch);
#ifdef HAVE_WIDECHAR
#include <wchar.h>
#include <wctype.h>
typedef unsigned int wint_t;
int wget_wch(WINDOW *win, wint_t *wch);
#endif

/* Internal struct exposed for macros */
struct _win_st {
    int _cury, _curx;
    int _maxy, _maxx;
    int _begy, _begx;
    int _flags;
    chtype **_line;
    WINDOW *_parent;
};

/* Mock Helper API */
void fake_ncurses_inject_input(const char *input);
void fake_ncurses_get_content(WINDOW *win, char *buffer, size_t size);
char fake_ncurses_get_char_at(WINDOW *win, int y, int x);
void fake_ncurses_reset(void);

#ifdef __cplusplus
}
#endif

#endif /* CURSES_H */
