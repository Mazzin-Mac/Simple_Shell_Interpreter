#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#include <string.h>
#include <linux/limits.h>
#include <bits/local_lim.h>

#include "process_list.h"
#include "execute_commands.h"


int foreground_command(int input_length, char **input_array) {

	char *command = input_array[0];
	char *args[input_length+1];
	for (int i=0; i<input_length; i++) {
		args[i] = input_array[i];
	}
	args[input_length] = NULL;

	pid_t pid = fork();
	if (pid == 0) {
	// Child process, run execvp()
		signal(SIGINT, SIG_DFL); // Set Ctrl-C signal to default settings for foreground process
		// Check if execvp failed due to faulty inputs
		if (execvp(command, args) == -1) {
			printf("%s: No such file or directory\n", command);
			exit(1);
		}
		return 0;
	}
	else if (pid > 0) {
	// Parent process, wait for command to run.
		int status;
		pid_t result = waitpid(pid, &status, 0);
		if (result == -1) {
			perror("waitpid failed");
			exit(1);
		}
		return 0;
	}
	else {
	// Fork failed
		perror("fork");
		return -1;
	}
}

int background_command(int input_length, char **input_array, Bg_item **head, Bg_item **tail, char *cmd_input) {

	if (input_length <= 1) {
		printf("Bg command called on nothing\n");
		return -1;
	}

	char *command = input_array[1];

	char *args[input_length];
	for (int i=0; i<input_length-1; i++) {
		args[i] = input_array[i+1];
	}
	args[input_length-1] = NULL;

	pid_t pid = fork();
	if (pid == 0) {
	// Child process, run execvp()
		printf("\n");
		// Check if execvp failed due to faulty inputs
		if (execvp(command, args) == -1) {
			printf("%s: No such file or directory\n", command);
			exit(1);
		}
		return 0;
	}
	else if (pid > 0) {
		// Insert process info into background process list
		insert_item(head, tail, pid, cmd_input);
		return pid;
	}
	else {
	// Fork failed
		perror("fork");
		return -1;
	}
}

