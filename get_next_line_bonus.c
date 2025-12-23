/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 12:00:00 by acaldeir          #+#    #+#             */
/*   Updated: 2025/11/18 12:00:00 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

// Reads a line from the file descriptor 'fd' and returns it.
// Bonus: Supports multiple file descriptors simultaneously.
char	*get_next_line(int fd)
{
	static char	*storage[1024];
	char		*buffer;
	ssize_t		bytes_read;
	char		*temp;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(storage[fd]), storage[fd] = NULL, NULL);
	bytes_read = 1;
	while (bytes_read > 0 && (!storage[fd] || !ft_strchr(storage[fd], '\n')))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read <= 0)
			break ;
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(storage[fd], buffer);
		free(storage[fd]);
		storage[fd] = temp;
	}
	free(buffer);
	if (bytes_read < 0)
		return (free(storage[fd]), storage[fd] = NULL, NULL);
	return (extract_line(&storage[fd]));
}

//TESTING MAIN AND HELPER FUNCTIONS
//===============================================
/* 
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd1;
    int     fd2;
    char    *line;

    // Open two different files
    fd1 = open("file1.txt", O_RDONLY);
    fd2 = open("file2.txt", O_RDONLY);

    // Read from fd1
    line = get_next_line(fd1);
    printf("File 1, Line 1: %s", line);
    free(line);

    // Read from fd2
    line = get_next_line(fd2);
    printf("File 2, Line 1: %s", line);
    free(line);

    // Read from fd1 again (continues from where it left off)
    line = get_next_line(fd1);
    printf("File 1, Line 2: %s", line);
    free(line);

    close(fd1);
    close(fd2);
    return (0);
} */
