#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

#define BSIZE 30

int main()
{
	char *line;
	int fd = open("new.txt", O_RDWR | O_CREAT);

	int i = 10;
	while ((line = get_next_line(fd)) && i--)
	{
		printf("%s", line);
		free(line);
	}
	free(line);
	return 0;
}
