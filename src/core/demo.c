#include <stdio.h>
#include <stdlib.h>
#include <curses.h>
#include "demo.h"
#include "args.h"
#include "statedir.h"

static void demo_write_header(void);
static void demo_read_header(void);

static FILE* read_from = 0;
static FILE* write_to = 0;

static int demo_speed = 300;

int demo_next(void)
{
    int move = 0;
    if (read_from) {
        fread(&move, sizeof(move), 1, read_from);
        napms(demo_speed);
    }
    if (!move) {
        move = getch();
    }
    if (write_to) {
        fwrite(&move, sizeof(move), 1, write_to);
    }
    return move;
}

static void demo_read_header()
{
    int demo_version;
    unsigned long s;
    fread(&demo_version, sizeof(demo_version), 1, read_from);
    fread(&s, sizeof(s), 1, read_from);
    /* TODO: fail if demo version is wrong */
    set_seed(s);
}


static void demo_write_header(void)
{
    unsigned long s = get_seed();
    int demo_version = DEMO_VERSION;
    fwrite(&demo_version, sizeof(demo_version), 1, write_to);
    fwrite(&s, sizeof(s), 1, write_to);
}

void demo_start(int mode, char* fname)
{
    if (!fname) {
        fname = mode == DEMO_NONE ? "" : state_path(DEMO_DEFAULT_FILE);
    }
    if (read_from) {
        fclose(read_from);
        read_from = 0;
    }
    if (write_to) {
        fclose(write_to);
        write_to = 0;
    }
    switch (mode) {
    default:
        break;
    case DEMO_REPLAY:
        read_from = fopen(fname, "rb");
        break;
    case DEMO_RECORD:
        write_to = fopen(fname, "wb");
        break;
    }
    if (mode != DEMO_NONE && !read_from && !write_to) {
        fprintf(stderr, "Cannot open the demo %s\n", fname);
        exit(EXIT_FAILURE);
    }
}

void demo_header()
{
    if (read_from) {
        demo_read_header();
    }
    if (write_to) {
        demo_write_header();
    }
}

void demo_set_speed(int s)
{
    demo_speed = s;
}
