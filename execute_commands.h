#ifndef EXECUTE_COMMANDS_H
#define EXECUTE_COMMANDS_H

int foreground_command(int input_length, char **input_array);

int background_command(int input_length, char **input_array, Bg_item **head, Bg_item **tail, char *cmd_input);

#endif
