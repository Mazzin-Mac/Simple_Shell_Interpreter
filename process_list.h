#ifndef PROCESS_LIST_H
#define PROCESS_LIST_H

typedef struct Bg_item {
	char input[MAX_INPUT];
	int pid;
	struct Bg_item *next;
	struct Bg_item *prev;
} Bg_item;

Bg_item* create_item(int process_pid, char *input_line);

Bg_item* insert_item(Bg_item **head, Bg_item **tail, int process_pic, char *input_line);

void delete_item(Bg_item **head, Bg_item **tail, int pid_delete);

void print_list(Bg_item *head);

#endif
