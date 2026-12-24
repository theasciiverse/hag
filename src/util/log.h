#ifndef LOG_H
#define LOG_H
void session_log(char *kind, char *text);
void session_log_key(int key);
void session_log_state(int floor, int y, int x, int hp);
#endif
