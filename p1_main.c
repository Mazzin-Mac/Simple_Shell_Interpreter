#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#include <string.h>
#include <linux/limits.h>
#include <bits/local_lim.h>

#include <readline/readline.h>
//#include <readline/history.h>

#include "input_setup.h"
#include "cd_command.h"
#include "process_list.h"
#include "execute_commands.h"

volatile int sigint_received = 0;

void sigint_handler(int signum) {
/* Used GNU Readline documentation on readline functions
	This is used to handle Ctrl-C and move to new line */
	printf("\n");

	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();

}

void check_background_processes(Bg_item **head, Bg_item **tail) {
/* Check before each prompt loop to see what processes terminated */
	Bg_item *cur = *head;
	while (cur != NULL) {
		int status;
		pid_t result = waitpid(cur->pid, &status, WNOHANG);
		if (result == -1) {
			perror("waitpid");
			exit(1);
		}
		else if (result > 0) {
			printf("%d: %s has terminated.\n", cur->pid, cur->input);
			delete_item(head, tail, cur->pid);
		}
		cur = cur->next;
	}
}

int main(int argc, char *argv[]) {
	int active = 1; // 0 indicated inactive, otherwise active (for testing)

	/* CWD and INPUT setup */
	char *cwd = setup_cwd();
	long max_input_size = MAX_INPUT;

	/* multiple input copies so that strtok can be used carefree */
	char *input = input_setup(max_input_size);
	char *input_backup = input_setup(max_input_size);
	char *input_array_backup = input_setup(max_input_size);
	char *process_input_record = input_setup(max_input_size);


	/* begin prompt setup */
	char *username = getlogin();
	if (username == NULL) {
		printf("failed to allocate mem. Setting default username.\n");
		username = "username";
	}

	char hostname[HOST_NAME_MAX+1];
	gethostname(hostname, HOST_NAME_MAX);

	int input_token_count = 0;

	/* List and Signal handler setup */
	Bg_item *head = NULL;
	Bg_item *tail = NULL;

	signal(SIGINT, sigint_handler);


	/* Begin CLI */
	while (active != 0) {
		check_background_processes(&head, &tail);
		char *prompt = build_prompt(username, hostname, cwd);
		char *input = readline(prompt);

		// ctrl-d and empty prompt then close cli
		if (input == NULL) {
			printf("closing cli...\n");
			active = 0;
			break;
		}

		// User pressed enter and it was blank.
		if (*input == '\0') {
			free(input);
			continue;
		}

		// Ctrl-C was pressed without foreground process
		if (sigint_received) {
			printf("\n");
			sigint_received = 0;
			continue;
		}


		// Populate input backups
		strncpy(input_backup, input, MAX_INPUT);
		strncpy(input_array_backup, input, MAX_INPUT);
		strncpy(process_input_record, input, MAX_INPUT);
		process_input_record[strcspn(process_input_record, "\n")] = 0;

		input_token_count = count_and_tokenize(input_backup);
		char **array = create_token_array(input_array_backup, input_token_count); // need to free this

		char *tok_ptr = strtok(input, " \n"); //get first input command argument
		if (tok_ptr != NULL) {
			short command_type = input_verification(tok_ptr);

			int cd_status;
			switch(command_type) {
				case -1:
				// bg process case
				strtok(process_input_record, " ");
				char *bg_input = strtok(NULL, "");
				background_command(input_token_count, array, &head, &tail, bg_input);
				break;

				case 1:
				// cd command case
				cd_status = cd_command(tok_ptr);
				if (cd_status == -1) {
					printf("Something went wrong!\n");
				} else {
					free(cwd);
					cwd = NULL;
					cwd = setup_cwd();
				}
				break;

				case 2:
				// bglist case
				print_list(head);
				break;

				default:
				// regular command or other
				foreground_command(input_token_count, array);
				break;
			}
		}
		/* Free all relevant alocated memory below */
		free(array);
	}
	free(cwd);
	free(input);
	free(input_backup);
	free(input_array_backup);
	free(process_input_record);
	return(0);
}

