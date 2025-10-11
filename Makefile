ssi: p1_main.o cd_command.o input_setup.o process_list.o execute_commands.o
	gcc -o ssi p1_main.o cd_command.o input_setup.o process_list.o execute_commands.o -lreadline

p1_main.o: p1_main.c
	gcc -c p1_main.c

cd_command.o: cd_command.c cd_command.h
	gcc -c cd_command.c

input_setup.o: input_setup.c input_setup.h
	gcc -c input_setup.c

process_list.o: process_list.c process_list.h
	gcc -c process_list.c

execute_commands.o: execute_commands.c execute_commands.h
	gcc -c execute_commands.c

clean:
	rm -f *.o ssi
