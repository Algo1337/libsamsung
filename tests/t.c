// gcc t.c lib/samsung.o -lfsl $(python3-config --cflags --embed --ldflags)
#include "samsung.h"

#include <stdio.h>

int main(int argc, char **argv)
{
    if(argc < 2)
    {
        printf("Usage: %s TV_IP\n", argv[0]);
        return 1;
    }

    samsung_tv tv;

    if(samsung_tv_init(&tv, "/home/algo/tv-token.txt", argv[1]) != 0)
        return 1;

    samsung_tv_volume_up(&tv);

    // Other commands:
    // samsung_tv_volume_down(&tv);
    // samsung_tv_mute(&tv);
    // samsung_tv_home(&tv);

    samsung_tv_close(&tv);

    return 0;
}
