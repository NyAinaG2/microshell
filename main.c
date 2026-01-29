#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

size_t	ft_count_cmd(char **argv)
{
	size_t count = 1;
	for (size_t i = 0; argv[i]; i++)
		if (!strcmp("|", argv[i]) || !strcmp(";", argv[i])) count++;
	return (count);
}

void	ft_init_exec(size_t *start, size_t *end, char **argv)
{;
	size_t i = *start;
	while (argv[i] && strcmp ("|", argv[i]) && strcmp(";", argv[i]))
		i++;
	*end = i;
}

void	ft_exec_child(size_t start, size_t end, char **argv, char **env)
{
	int i = 0;
	argv[end] = NULL;
	while (argv[i] && start <= end)
		argv[i++] = argv[start++];
	execve(argv[0], argv, env);
	write(2,"microshell: execve error\n", 25);
	exit (0);
}

int ft_cd(int argc, char **argv)
{
	if (argc != 3)
		return (write(2,"cd : cannot change dir\n", 23), 0);
	if (chdir(argv[2]) < 0)
		return (write(2,"chdir : cannot change dir\n", 26), 0);
	printf("%s\n", getcwd(NULL, 0));
	return (0);
}

int	main(int argc, char **argv, char **env)
{
	if (argc == 1) return (0);
	size_t cmd_count = ft_count_cmd(argv);
	if (cmd_count == 1 && !strcmp("cd", argv[1])) return (ft_cd(argc, argv));
	int pids[cmd_count];
	for (size_t i = 0; i < cmd_count; i++)
		pids[i] = -1;
	size_t start = 1;
	size_t end = 2;
	int	pipe_fd[2];
	int	read_fd = STDIN_FILENO;
	for (size_t i = 0; i < cmd_count; i++)
	{
		ft_init_exec(&start, &end, argv);
		if (argv[end] && !strcmp("|", argv[end]))
			if (pipe(pipe_fd) < 0) exit (1);
		pids[cmd_count] = fork();
		if (pids[cmd_count] < 0) exit(1);
		if (pids[cmd_count] == 0)
		{
			if (read_fd != STDIN_FILENO)
			{
				dup2(read_fd, STDIN_FILENO);
				close(read_fd);
			}
			if (argv[end] && !strcmp("|", argv[end]))
			{
				close(pipe_fd[0]);
				dup2(pipe_fd[1], STDOUT_FILENO);
				close(pipe_fd[1]);
			}
			ft_exec_child(start, end, argv, env);
		}
		if (read_fd != STDIN_FILENO)
			close(read_fd);
		if (argv[end] && !strcmp("|", argv[end]))
		{
			close(pipe_fd[1]);
			read_fd = pipe_fd[0];
		}
		start = end + 1;
	}
	for (size_t i = 0; i < cmd_count; i++)
		waitpid(pids[i], NULL, 0);
	return (0);
}
