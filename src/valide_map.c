#include "cub3d.h"

int valid_begin_end(char *str)
{
    int i;

    i = 0;
    while (str[i])
    {
        if (str[i] != ' ' || str[i] != '1')
            return (0);
        i++;
    } 
    return (1);
}
