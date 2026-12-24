#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "log.h"

/* Session log, to stderr: LOG_LEVEL=info for every message of the game,
 * debug for the keys as well. Off without it. */
static int log_level(void)
{
    static int level = -1;
    char *env;

    if (level < 0) {
        env = getenv("LOG_LEVEL");
        level = 0;
        if (env && !strcmp(env, "info")) {
            level = 1;
        } else if (env && (!strcmp(env, "debug") || !strcmp(env, "trace"))) {
            level = 2;
        }
    }
    return level;
}

static void log_stamp(char *kind)
{
    char stamp[32];
    time_t now = time(NULL);

    strftime(stamp, sizeof(stamp), "%Y-%m-%dT%H:%M:%S", localtime(&now));
    fprintf(stderr, "%s %s ", stamp, kind);
}

void session_log(char *kind, char *text)
{
    if (log_level() < 1) {
        return;
    }
    log_stamp(kind);
    fprintf(stderr, "%s\n", text);
    fflush(stderr);
}

void session_log_key(int key)
{
    if (log_level() < 2) {
        return;
    }
    log_stamp("key");
    fprintf(stderr, "%d\n", key);
    fflush(stderr);
}

/* where the hero stands as the game waits for a key */
void session_log_state(int floor, int y, int x, int hp)
{
    if (log_level() < 2) {
        return;
    }
    log_stamp("state");
    fprintf(stderr, "floor %d y %d x %d hp %d\n", floor + 1, y, x, hp);
    fflush(stderr);
}
