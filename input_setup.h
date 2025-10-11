#ifndef INPUT_SETUP_H
#define INPUT_SETUP_H

char* setup_cwd();

char* input_setup(long max_input_size);

short input_verification(char *first_token);

int count_and_tokenize(char *count_input);

char** create_token_array(char *input_cpy, int array_length);

char* build_prompt(char *username, char *hostname, char *cwd);

#endif
