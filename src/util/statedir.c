#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#define MAKE_DIR(path) _mkdir(path)
#else
#include <sys/types.h>
#include <sys/stat.h>
#define MAKE_DIR(path) mkdir(path, 0755)
#endif
#include "statedir.h"

#define PATH_LENGTH 1024

static char path[PATH_LENGTH + 64];

/* Where the file name belongs: in $XDG_STATE_HOME/hag, else in
 * %LOCALAPPDATA%\hag on Windows and ~/.local/state/hag elsewhere. The
 * folder is made when it is missing. */
char *state_path(char *name)
{
    char *base = getenv("XDG_STATE_HOME");
    char *under = "/hag/";
    char *c;

    if (!base || !*base) {
#ifdef _WIN32
        base = getenv("LOCALAPPDATA");
#else
        base = getenv("HOME");
        under = "/.local/state/hag/";
#endif
    }
    if (!base || !*base || strlen(base) + strlen(name) > PATH_LENGTH) {
        return name;
    }
    sprintf(path, "%s%s", base, under);
    for (c = path + 1; *c; c++) {
        if (*c == '/' || *c == '\\') {
            char slash = *c;
            *c = '\0';
            MAKE_DIR(path);
            *c = slash;
        }
    }
    strcat(path, name);
    return path;
}
