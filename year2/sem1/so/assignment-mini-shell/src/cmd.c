// SPDX-License-Identifier: BSD-3-Clause

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#include "cmd.h"
#include "utils.h"

#define READ		0
#define WRITE		1

extern char **__environ;

/**
 * Internal function to free argv
 */
static void free_argv(char **argv, int size) {
	for (int i = 0; i < size; i++) {
		free(argv[i]);
	}
	free(argv);
}

/**
 * Internal function to free files usefull data
 */
static void free_file_names(FILE *in, FILE *out, FILE *err, char *in_name, char *out_name, char *err_name) {
	if (in) {
		fclose(in);
	}
	if (out) {
		fclose(out);
	}
	if (err && strcmp(err_name, out_name)) {
		fclose(err);
	}
	if (in_name) {
		free(in_name);
	}
	if (out_name) {
		free(out_name);
	}
	if (err_name) {
		free(err_name);
	}
}

/**
 * Internal function to free aux
 */
static void free_aux(command_t *father) {
	if (father && father->aux) {
		free(father->aux);
		father->aux = NULL;
	}
}

/**
 * Internal change-directory command.
 */
static bool shell_cd(char **argv, int size, char *in_name, char *out_name, char *err_name, int io_flags) {
	int ret = 0;
	FILE *in = NULL, *out = NULL, *err = NULL;
	char *mode = io_flags ? "a" : "w";
	if (in_name) {
		in = fopen(in_name, "r");
		if (!in) {
			free_argv(argv, size);
			return -1;
		}
	}
	if (out_name) {
		out = fopen(out_name, mode);
	}
	if (err_name && !strcmp(err_name, out_name)) {
		err = out;
	} else if (err_name) {
		err = fopen(err_name, mode);
	}
	if (size == 2) {
		ret = chdir(argv[1]);
		if (ret == -1) {
			if (err_name) {
				fprintf(err, "no such file or directory\n");
			} else {
				fprintf(stderr, "no such file or directory\n");
			}
		}
	}
	free_argv(argv, size);
	free_file_names(in, out, err, in_name, out_name, err_name);
	return ret;
}

/**
 * Internal pwd command
 */
static bool shell_pwd(char **argv, int size, char *in_name, char *out_name, char *err_name, int io_flags, int out_fd) {
	char cwd[1000] = {0};
	FILE *in = NULL, *out = NULL, *err = NULL;
	char *mode = io_flags ? "a" : "w";
	if (in_name) {
		in = fopen(in_name, "r");
		if (!in) {
			free_argv(argv, size);
			free_file_names(in, out, err, in_name, out_name, err_name);
			return -1;
		}
	}
	if (out_name) {
		out = fopen(out_name, mode);
	}
	if (err_name && !strcmp(err_name, out_name)) {
		err = out;
	} else if (err_name) {
		err = fopen(err_name, mode);
	}
	getcwd(cwd, 1000);
	if (out_name) {
		fprintf(out, "%s\n", cwd);
	} else if (out_fd == -1) {
		printf("%s\n", cwd);
	} else {
		strcat(cwd, "\n");
		write(out_fd, cwd, strlen(cwd));
	}
	free_argv(argv, size);
	free_file_names(in, out, err, in_name, out_name, err_name);
	return 0;
}

/**
 * Internal exit/quit command.
 */
static int shell_exit(void) {
	return 0;
}

/**
 * Parse a simple command (internal, environment variable assignment,
 * external command).
 */
static int parse_simple(simple_command_t *s, int level, command_t *father) {
	int status, size;
	char *mode = s->io_flags ? "a" : "w";
	if (s->verb->next_part) {
		char *expression = get_word(s->verb);
		char *equal = strstr(expression, "=");
		*equal = 0;
		if (equal) {
			int ret = setenv(expression, equal + 1, 1);
			free(expression);
			return ret;
		} else {
			free(expression);
			return -1;
		}
	}
	char **argv = get_argv(s, &size);
	if (!strcmp(argv[0], "exit") || !strcmp(argv[0], "quit")) {
		free_argv(argv, size);
		free_aux(father);
		exit(shell_exit());
	} else if (!strcmp(argv[0], "pwd")) {
		return shell_pwd(argv, size, s->in ? get_word(s->in) : NULL,
				s->out ? get_word(s->out) : NULL, s->err ? get_word(s->err) : NULL, s->io_flags,
				level == 1 ? ((int*) father->aux)[1] : -1);
	} else if (!strcmp(argv[0], "cd")) {
		return shell_cd(argv, size, s->in ? get_word(s->in) : NULL,
				s->out ? get_word(s->out) : NULL, s->err ? get_word(s->err) : NULL, s->io_flags);
	}
	int pid = fork();
	switch (pid) {
	case 0:
		if (s->in) {
			FILE *f = fopen(get_word(s->in), "r");
			if (!f) {
				exit(-1);
			}
			dup2(f->_fileno, 0);
		} else if (level == 2) {
			dup2(((int*) father->aux)[0], 0);
		}
		if (s->out && s->in == s->out) {
			dup2(0, 1);
		} else if (s->out) {
			FILE *f = fopen(get_word(s->out), mode);
			dup2(f->_fileno, 1);
		} else if (level == 1) {
			dup2(((int*) father->aux)[1], 1);
		} else if (level == 2 && father->up && father->up->aux) {
			dup2(((int*) father->up->aux)[1], 1);
		}
		if (s->err && s->out == s->err) {
			dup2(1, 2);
		} else if (s->err) {
			FILE *f = fopen(get_word(s->err), mode);
			dup2(f->_fileno, 2);
		}
		exit(execvp(argv[0], argv));
		break;

	default:
		waitpid(pid, &status, 0);
		free_argv(argv, size);
		if (WIFEXITED(status)) {
			int ret = WEXITSTATUS(status);
			if (ret == 255) {
				char *command = get_word(s->verb);
				if (s->err) {
					FILE *f = fopen(get_word(s->err), mode);
					fprintf(f, "Execution failed for '%s'\n", command);
					fclose(f);
				} else {
					fprintf(stderr, "Execution failed for '%s'\n", command);
				}
				free(command);
				return -1;
			} else {
				return ret;
			}
		} else {
			return -1;
		}
		break;
	}
}

/**
 * Process two commands in parallel, by creating two children.
 * If level == 3 process in paralel for pipe
 * (It can be runned not in parallel but for big files buffers for pipes
 * are too smalls and in parallel data is writen and geted back (readed) concurently)
 */
static bool run_in_parallel(command_t *cmd1, command_t *cmd2, int level,
		command_t *father) {
	int status1, status2;
	int pid1 = fork();
	switch (pid1) {
	case 0:
		if (level == 3) {
			close(((int*) father->aux)[0]);
		}
		exit(parse_command(cmd1, level != 3 ? 0 : 1, father));
		break;

	default:
		if (level == 3) {
			close(((int*) father->aux)[1]);
		}
		int pid2 = fork();
		switch (pid2) {
		case 0:
			exit(parse_command(cmd2, level != 3 ? 0 : 2, father));
			break;

		default:
			waitpid(pid1, &status1, 0);
			waitpid(pid2, &status2, 0);
			if (level == 3) {
				close(((int*) father->aux)[0]);
			}
			if (WIFEXITED(status1) && WIFEXITED(status2)) {
				int ret1 = WEXITSTATUS(status1);
				int ret2 = WEXITSTATUS(status2);
				return level != 3 ? (!ret1 && !ret2 ? true : false)
					: (!ret2 ? true : false);
			} else {
				return false;
			}
			break;
		}
		break;
	}
}

/**
 * Run commands by creating an anonymous pipe (cmd1 | cmd2).
 */
static bool run_on_pipe(command_t *cmd1, command_t *cmd2, int level,
		command_t *father) {
	father->aux = calloc(2, sizeof(int));
	pipe(father->aux);
	int ret = run_in_parallel(cmd1, cmd2, 3, father) ? 0 : -1;
	free_aux(father);
	return ret ? false : true;
}

/**
 * Parse and execute a command.
 */
int parse_command(command_t *c, int level, command_t *father) {
	if (c->op == OP_NONE) {
		return parse_simple(c->scmd, level, father);
	}
	int ret, ret1;
	bool succes;

	switch (c->op) {
	case OP_SEQUENTIAL:
		ret = parse_command(c->cmd1, 0, c);
		ret1 = parse_command(c->cmd2, 0, c);
		if (!ret && !ret1) {
			return 0;
		} else {
			return ret1 != 0 ? ret1 : ret;
		}
		break;

	case OP_PARALLEL:
		succes = run_in_parallel(c->cmd1, c->cmd2, 0, c);
		return succes ? 0 : -1;
		break;

	case OP_CONDITIONAL_NZERO:
		ret = parse_command(c->cmd1, 0, c);
		if (ret) {
			return parse_command(c->cmd2, 0, c);
		} else {
			return ret;
		}
		break;

	case OP_CONDITIONAL_ZERO:
		ret = parse_command(c->cmd1, 0, c);
		if (!ret) {
			return parse_command(c->cmd2, 0, c);
		} else {
			return ret;
		}
		break;

	case OP_PIPE:
		succes = run_on_pipe(c->cmd1, c->cmd2, 0, c);
		return succes ? 0 : -1;
		break;

	default:
		return SHELL_EXIT;
	}
}
