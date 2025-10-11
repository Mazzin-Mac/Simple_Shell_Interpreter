Basic Functions:
	README.txt connects code to rubric
	Submission compiles with simple makefile by calling "make" in cli
	Executable produced is called "ssi"
	"ssi" can be executed with ./ssi input in cli and shows proper prompt
	ssi exits by pressing Ctrl-D at empty prompt

Foreground Execution:
	ssi can execute commands with no additonal parameters
	ssi can execute command swith parameters and outputs correctly
	ssi can execute long running programs and terminate them with Ctrl-c
	ssi can execute external programs, and prints message if the program doesnt exist.

Changing directories:
	ssi can use bg to execute programs in background
	ssi can accept input while performing background jobs
	ssi can use bglist to show all background jobs currently running
	ssi outputs proper background termination message
	ssi can update background jobs correctly, terminated jobs are removed from list

Code Quality:
	code is decomposed into seperate .c and .h files corresponding to function roles.
	Comments are useful and not overdone, explaining more confusing components
	Variable names relfect their use or purpose
	One global variable used for interrupt handler.
	Return values from system calls are checked and handled appropriately.

