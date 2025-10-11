#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#include <string.h>
#include <linux/limits.h>
#include <bits/local_lim.h>

#include "input_setup.h"

char* setup_cwd() {
/* Current Directory. Updates string to track cwd */
	long dir_size = PATH_MAX;
	char *current_directory = NULL;
	current_directory = getcwd(current_directory, dir_size); //do i need to free this?
	return current_directory;
}

char* input_setup(long max_input_size) {
/* Terminal Input setup. Sets up string to track input */
	char *input_capture = (char *)malloc(max_input_size);

	if (input_capture == NULL) {
		perror("malloc in input_setup");
		exit(1);
	}
	return input_capture;
}

short input_verification(char *first_token) {
/* Takes input string, tokenizes and returns short denoting option select */
	if (!strcmp(first_token, "bg")) {
		return -1;
	}
	else if (!strcmp(first_token, "cd")) {
		return 1;
	}
	else if (!strcmp(first_token, "bglist")) {
		return 2;
	}
	else {
		return 0; //this means it should be a foreground command or something else
	}
}

int count_and_tokenize(char *count_input) {

	int tok_count = 0;
	char *tok = strtok(count_input, " \n");
	while (tok != NULL) {
		tok_count += 1;
		tok = strtok(NULL, " \n");
	}
	return (tok_count);
}

char** create_token_array(char *input_cpy, int array_length) {
/* this function creates an array of arguments from input for execvp() */
	char *token = strtok(input_cpy, " \n");
	char **input_tokens = (char **)malloc((array_length+1) * sizeof(char *));
	if (input_tokens == NULL) {
		perror("malloc in create_token_array");
		exit(1);
	}
	int i = 0;
	while (token != NULL) {
		input_tokens[i] = token;
		i += 1;
		token = strtok(NULL, " \n");
	}
	return input_tokens;
}

char* build_prompt(char *username, char *hostname, char *cwd) {
/* Creates input prompt string for readline() */
	int prompt_len = strlen(username) + strlen(hostname) + strlen(cwd);
	char *prompt = (char *)malloc(sizeof(char)*(prompt_len+10));
	strcpy(prompt, username);
	strcat(prompt, "@");
	strcat(prompt, hostname);
	strcat(prompt, ":");
	strcat(prompt, cwd);
	strcat(prompt, " > ");
	return prompt;
}

