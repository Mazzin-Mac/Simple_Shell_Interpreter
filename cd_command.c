#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#include <string.h>
#include <linux/limits.h>
#include <bits/local_lim.h>

#include "cd_command.h"

short cd_command(char *token) {
/* return 1 for home dir, -1 for fail, 0 for anything else  */

	token = strtok(NULL, "\n");
	char *home_dir = getenv("HOME");

	if (token == NULL) {
		return chdir(home_dir);
	}
	else if (strcmp(token, " ") == 0 || strcmp(token, "~") == 0) {
		return chdir(home_dir);
	}
	else if (token[0] == '~') {
	// Used for commands like "cd ~/some_file" this will replace '~' with home dir
		char *new_path = (char *)malloc(strlen(home_dir) + strlen(token));
		if (new_path == NULL) {
			perror("malloc in cd_command");
			exit(1);
		}
		strcpy(new_path, home_dir);
		strcat(new_path, token+1);
		short return_val = chdir(new_path);
		free(new_path);
		return return_val;
	}
	else {
		//printf("chdir command gets: '%s'\n", token);
		return chdir(token);
	}
}

