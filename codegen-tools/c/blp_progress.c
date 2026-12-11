#include "blp_progress.h"

static blp_progress_callback g_callback = 0;

void blp_set_progress_callback(blp_progress_callback cb)
{
    g_callback = cb;
}

void blp_progress(int g, int total)
{
    if (g_callback) {
        g_callback(g, total);
    }
}
