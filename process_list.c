#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#include <string.h>
#include <linux/limits.h>
#include <bits/local_lim.h>

#include "process_list.h"

Bg_item* create_item(int process_pid, char *input_line) {
/* Creates Bg_item structs to be used in list insert function */
	Bg_item *new_item = (Bg_item*)malloc(sizeof(Bg_item));
	new_item->pid = process_pid;
	strncpy(new_item->input, input_line, MAX_INPUT);
	new_item->next = NULL;
	new_item->prev = NULL;

	return new_item;
}

Bg_item* insert_item(Bg_item **head, Bg_item **tail, int process_pid, char *input_line) {
/* Insert background process item into double linked list,
	ordered smallest pid to largest pid. */
	Bg_item *new_item = create_item(process_pid, input_line);

	// Empty list insert first item
	if (*head == NULL) {
		*head = new_item;
		*tail = new_item;
		return new_item;
	}

	// New item has the smallest pid
	if (process_pid < (*head)->pid) {
		new_item->next = *head;
		(*head)->prev = new_item;
		*head = new_item;
		return new_item;
	}

	Bg_item *cur = *head;
	// Iterate list, stop when found proper order placement
	while (cur->next != NULL && cur->next->pid < process_pid) {
		cur = cur->next;
	}
	new_item->next = cur->next;
	new_item->prev = cur;
	cur->next = new_item;

	// Check if new item becomes tail or not.
	if (new_item->next != NULL) {
		new_item->next->prev = new_item;
	}
	else {
		*tail = new_item;
	}
	return new_item;
}


void delete_item(Bg_item **head, Bg_item **tail, int pid_delete) {
	// Confirm that list isnt empty
	if (head == NULL || *head == NULL) {
		return;
	}

	// Iterate list until runs out or find item to delete
	Bg_item *cur = *head;
	while (cur != NULL && cur->pid != pid_delete) {
		cur = cur->next;
	}

	if (cur == NULL) {
		return;
	}

	// connect list before removing item
	if (cur == *head) {
		*head = cur->next;
		if (*head != NULL) {
			(*head)->prev = NULL;
		} else {
			*tail = NULL; // list empty
		}
	}

	else if (cur == *tail) {
		*tail = cur->prev;
		if (*tail != NULL) {
			(*tail)->next = NULL;
		}
	} else {
		cur->prev->next = cur->next;
		cur->next->prev = cur->prev;
	}

	free(cur);
}


void print_list(Bg_item *head) {
	int count = 0;
	Bg_item *cur = head;
	while (cur != NULL) {
		printf("%d: %s\n", cur->pid, cur->input);
		cur = cur->next;
		count += 1;
	}
	printf("Total Background jobs: %d\n", count);
}

