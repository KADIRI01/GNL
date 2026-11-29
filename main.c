#include <stdio.h>
#include <fcntl.h>
#include "get_next_line.h"

int     main(void)
{
        int fd = open("./f.txt", 0);



        char *line = get_next_line(fd);
        printf("%s", line);
        free(line);

        line = get_next_line(fd);
        printf("%s", line);
        free(line);

        line = get_next_line(fd);
        printf("%s", line);
        free(line);

        line = get_next_line(fd);
        printf("%s", line);
        free(line);

        
        
        /*char *line = get_next_line(0);
        printf("%s", line);
        free(line);

        line = get_next_line(0);
        printf("%s", line);
        free(line);

        line = get_next_line(0);
        printf("%s", line);
        free(line);*/

}