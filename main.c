#include <stdio.h>
#include <fcntl.h>
#include "get_next_line.h"

int     main(void)
{
       /* int fd = open(".", O_RDONLY | O_DIRECTORY);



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
        free(line);*/
	char	*s = malloc(6);

	int	fd = open("./test.txt", O_RDWR | O_CREAT| O_TRUNC, 0644);
	write(fd,"hello",5);
	write(fd,"\0",1);
	lseek(fd,0,SEEK_SET);
	int i = read(fd,s,(ssize_t)-1);
	printf("%s\n%d",s,i);
       
        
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
