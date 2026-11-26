#include <assert.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>
#include "get_next_line.h"

static void	check_line(int fd, const char *expected)
{
	char	*line;

	line = get_next_line(fd);
	if (!expected)
	{
		assert(line == NULL);
		return ;
	}
	assert(line != NULL);
	if (strcmp(line, expected) != 0)
	{
		fprintf(stderr, "FAIL: got [%s], expected [%s]\n", line, expected);
		free(line);
		exit(1);
	}
	free(line);
}

static void	test_regular_edge_cases(void)
{
	int	fd;

	/* 1. Empty file */
	fd = open("t_empty.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
	check_line(fd, NULL);
	check_line(fd, NULL);
	close(fd);
	unlink("t_empty.txt");

	/* 2. Only newlines & no trailing newline at EOF */
	fd = open("t_lines.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
	write(fd, "\n\nLastLineNoNewline", 19);
	close(fd);
	fd = open("t_lines.txt", O_RDONLY);
	check_line(fd, "\n");
	check_line(fd, "\n");
	check_line(fd, "LastLineNoNewline");
	check_line(fd, NULL);
	close(fd);
	unlink("t_lines.txt");
}

static void	test_pipe_partial_reads(void)
{
	int		pfd[2];
	pid_t	pid;

	assert(pipe(pfd) == 0);
	pid = fork();
	assert(pid >= 0);
	if (pid == 0)
	{
		close(pfd[0]);
		write(pfd[1], "Part1-", 6);
		usleep(15000);
		write(pfd[1], "Part2\nSecond", 12);
		usleep(15000);
		write(pfd[1], "EOF", 3);
		close(pfd[1]);
		exit(0);
	}
	close(pfd[1]);
	check_line(pfd[0], "Part1-Part2\n");
	check_line(pfd[0], "SecondEOF");
	check_line(pfd[0], NULL);
	close(pfd[0]);
	waitpid(pid, NULL, 0);
}

static void	test_socket_and_special_fds(void)
{
	int	sv[2];
	int	fd;
	int	dup_fd;

	/* 1. Unix domain socket */
	assert(socketpair(AF_UNIX, SOCK_STREAM, 0, sv) == 0);
	write(sv[1], "SockLine1\nSockLine2", 19);
	shutdown(sv[1], SHUT_WR);
	check_line(sv[0], "SockLine1\n");
	check_line(sv[0], "SockLine2");
	check_line(sv[0], NULL);
	close(sv[0]);
	close(sv[1]);

	/* 2. /dev/null */
	fd = open("/dev/null", O_RDONLY);
	check_line(fd, NULL);
	close(fd);

	/* 3. Directory FD (read() returns -1 EISDIR) & invalid FDs */
	fd = open(".", O_RDONLY);
	check_line(fd, NULL);
	close(fd);
	check_line(-1, NULL);
	check_line(999, NULL);

	/* 4. Unlinked file + dup2() */
	fd = open("t_unlinked.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
	write(fd, "Ghost1\nGhost2\n", 14);
	lseek(fd, 0, SEEK_SET);
	unlink("t_unlinked.txt");
	dup_fd = dup2(fd, 42);
	close(fd);
	check_line(dup_fd, "Ghost1\n");
	check_line(dup_fd, "Ghost2\n");
	check_line(dup_fd, NULL);
	close(dup_fd);
}

int	main(int argc, char **argv)
{
	char	*line;

	if (argc == 2 && strcmp(argv[1], "--stdin") == 0)
	{
		while ((line = get_next_line(0)) != NULL)
		{
			printf("STDIN: %s", line);
			free(line);
		}
		return (0);
	}
	test_regular_edge_cases();
	test_pipe_partial_reads();
	test_socket_and_special_fds();
	printf("All automated FD tests passed for BUFFER_SIZE=%d!\n", BUFFER_SIZE);
	return (0);
}