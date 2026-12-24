#ifndef GUI_H
#define GUI_H
#include <ncurses.h>
#include <panel.h>
#include <string.h>
#include <stdio.h>
#include "player.h"

void init_wins(WINDOW ** wins);
void layout_wins(WINDOW ** wins);
void resize_wins(WINDOW ** wins);
void win_show(WINDOW * win);
void print_in_window(WINDOW * win, int starty, int startx, int width,
                     char *string, chtype color, bool mid);
void print_stats(struct player *p, WINDOW * wins2, int floor_tick);
void print_action(void);
void add_action(char *s);
void initialize_actions(WINDOW * win);
void resize_actions(void);
char gui_prompt(char *prompt, char *answer);
void gui_set_prompt_window(WINDOW * win);
int get_scroll(void);
void set_scroll(int scroll);
#endif
