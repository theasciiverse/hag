#include <ncurses.h>
#include <panel.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "gui.h"
#include "player.h"
#include "item.h"
#include "list.h"
#include "key.h"
#include "demo.h"
#include "log.h"

#define ACTION_LENGTH  256
#define HISTORY_LENGTH 120

int junk;
int nelems;
int scroll_back;
char *statslist = " sdi";
WINDOW *prompt_window = 0;

char **actions;
char *str;
WINDOW *win;
WINDOW **all_wins;

void add_action(char *s)
{
    int i;
    int width;
    int count;
    int length = strlen(s);
    session_log("message", s);
    getmaxyx(win, junk, width);
    width -= 2; /* the border */
    if (width > ACTION_LENGTH - 1) {
        width = ACTION_LENGTH - 1;
    }
    count = length ? (length - 1) / width + 1 : 1;
    for (i = count; i < HISTORY_LENGTH; i++) {
        strcpy(actions[i - count], actions[i]);
    }
    for (i = 0; i < count; i++) {
        memset(actions[HISTORY_LENGTH - count + i], '\0', ACTION_LENGTH);
        strncpy(actions[HISTORY_LENGTH - count + i], s + width * i, width);
    }
    werase(win);
    print_action();
}

void initialize_actions(WINDOW * w)
{
    int i;
    win = w;
    actions = (char**)malloc(HISTORY_LENGTH * sizeof(char *));
    for (i = 0; i < HISTORY_LENGTH; i++) {
        actions[i] = (char*)malloc(ACTION_LENGTH * sizeof(char));
        memset(actions[i], '\0', ACTION_LENGTH);
    }
    resize_actions();
}

/* As many lines as the window shows, scrolled to the end */
void resize_actions(void)
{
    getmaxyx(win, nelems, junk);
    nelems -= 2;
    scroll_back = HISTORY_LENGTH - nelems;
}


/* Put all the windows */
void init_wins(WINDOW ** wins)
{
    int i;

    all_wins = wins;
    /*top left is the map, bottom the log, top right the stats */
    for (i = 0; i < 3; i++) {
        wins[i] = newwin(1, 1, 0, 0);
    }
    layout_wins(wins);
}

/* Fit the windows to the screen, at the start and when its size changes */
void layout_wins(WINDOW ** wins)
{
    int lines;
    int cols;
    int top;
    int i;

    getmaxyx(stdscr, lines, cols);
    if (lines < 12) {
        lines = 12;
    }
    if (cols < 20) {
        cols = 20;
    }
    top = lines * 3 / 4;
    for (i = 0; i < 3; i++) {
        wresize(wins[i], 1, 1);
        mvwin(wins[i], 0, 0);
    }
    /*HEIGHT WIDTH (order of inputs for wresize), then Y X for mvwin */
    wresize(wins[0], top, cols / 2);
    wresize(wins[1], lines - top, cols);
    mvwin(wins[1], top, 0);
    wresize(wins[2], top, cols - cols / 2);
    mvwin(wins[2], 0, cols / 2);
    for (i = 0; i < 3; i++) {
        werase(wins[i]);
        win_show(wins[i]);
    }
}

/* The terminal changed size */
void resize_wins(WINDOW ** wins)
{
#ifdef __PDCURSES__
    resize_term(0, 0);
#endif
    clear();
    refresh();
    layout_wins(wins);
    resize_actions();
    print_action();
}

/* Show the window with a border and a label */
void win_show(WINDOW * win)
{
    int width;
    getmaxyx(win, junk, width);

    box(win, 0, 0);
    mvwaddch(win, 2, 0, ACS_LTEE);
    mvwaddch(win, 2, width - 1, ACS_RTEE);
}

void print_stats(struct player *p, WINDOW * win2, int floor_tick)
{
    int y;
    char c[200];
    char *str = c;
    getmaxyx(win2, y, junk);

    sprintf(str, "Current HP: %d/%d\n", p->current_hp, p->max_hp);
    print_in_window(win2, 1, 1, y, str, 0, false);
    sprintf(str, "Strength: %d\n", p->strength);
    print_in_window(win2, 2, 1, y, str, 0, false);
    sprintf(str, "Dexterity: %d\n", p->dexterity);
    print_in_window(win2, 3, 1, y, str, 0, false);
    sprintf(str, "Intelligence: %d\n", p->intelligence);
    print_in_window(win2, 4, 1, y, str, 0, false);
    sprintf(str, "Luck: %d\n", p->luck);
    print_in_window(win2, 5, 1, y, str, 0, false);
    sprintf(str, "Experience: %d/%d\n", p->current_exp, p->max_exp);
    print_in_window(win2, 6, 1, y, str, 0, false);
    sprintf(str, "Current Level: %d\n", p->current_level);
    print_in_window(win2, 7, 1, y, str, 0, false);
    sprintf(str, "Current Item: %c %d\n", statslist[item_stat()],
            item_power());
    print_in_window(win2, 8, 1, y, str, 0, false);
    sprintf(str, "Turns: %d\n", floor_tick);
    print_in_window(win2, 9, 1, y, str, 0, false);
    sprintf(str, "\n");
    print_in_window(win2, 10, 1, y, str, 0, false);
    sprintf(str, "Key:\n");
    print_in_window(win2, 11, 1, y, str, 0, false);

    box(win2, 0, 0);
}

void print_action()
{
    int y;
    int i;
    char msg[100];
    int scrolled = scroll_back != HISTORY_LENGTH - nelems;
    getmaxyx(win, y, junk);

    for (i = scrolled; i < nelems && i + scroll_back < HISTORY_LENGTH; i++) {
        print_in_window(win, i + 1, 1, y, actions[i + scroll_back], 0, false);
    }

    if (scrolled) {
        sprintf(msg, "You are looking back %d lines.", HISTORY_LENGTH - scroll_back - nelems);
        print_in_window(win, 1, 1, y, msg, 0, false);
    }

    box(win, 0, 0);
}

char gui_prompt(char *prompt, char *answer)
{
    char response = -1;
    int key;
    if (!prompt_window || !answer) {
        return 0;
    }
    while (strchr(answer, response) == NULL) {
        add_action(prompt);
        print_action();
        update_panels();
        refresh();
        key = demo_next();
        if (key == KEY_RESIZE) {
            resize_wins(all_wins);
        }
        response = key > 0 && key < 128 ? key : -1;
    }
    return response;
}

void gui_set_prompt_window(WINDOW * win)
{
    prompt_window = win;
}

int get_scroll(void)
{
    return scroll_back;
}

void set_scroll(int scroll)
{
    int max = HISTORY_LENGTH - nelems;
    scroll_back = scroll < 0 ? 0 : scroll >= max ? max : scroll;
    werase(win);
    print_action();
}

void print_in_window(WINDOW * win, int starty, int startx, int width,
                     char *string, chtype color, bool mid)
{
    int length;
    int x;
    int y;
    float temp;

    if (win == NULL)
        win = stdscr;
    getyx(win, y, x);
    if (starty != 0)
        y = starty;
    if (width == 0)
        width = 80;

    length = strlen(string);
    if (mid) {
        temp = (width - length) / 2;
    } else {
        temp = 0;
        startx = 1;
    }
    x = startx + (int)temp;
    wattron(win, color);
    mvwprintw(win, y, x, "%s", string);
    wattroff(win, color);
    refresh();
}
