/*
 *
 * 21900066 Kim Kyung Jin
 * System programming line editor 
 *
 */

#include <stdio.h>
#include <string.h>

int print(char **buf);  		// file printf
int del (char **buf);			// delete
int save (char **buf);			// file save
int change (char **b);			// file change
int insert(char **buf);			// insert somthing
int quit(char **buf);			// quit file
int status(char **buf);			// status of file

FILE * process_cmd_args(int, char **);	// execute the cammand order
char ** read_init_buffer (FILE *);	// read init buffer
CMD get_cmd(char);			// get the cmd from the user


// enum type for functions, assign numbers
typedef enum { PRINT = 0, DEL, SAVE, CHANGE, INSERT, QUIT, STATUS} CMD;
				

// main function 
// the parameter is that array of pointer 
int main(int argc, char **argv[]){

	int(*exec_cmd[])(char **) = {print, del, save, change, insert, quit, status};

	// Basic command
	char prompt = "*";
	
	// open file and change prompt
	FILE * fp = process_cmd_args(argc, argv, & prompt);

	char **buffer = read_init_buffer(fp);

	int ret = 0;

	while(ret >= 0) {     		// read command and execute
		CMD cmd = get_cmd (prompt);
		ret = (exec_cmd[cmd])(buffer);

		if(ret > 0){
			printf("%s\n", msg[ret]);
		}
	}

	return 0;
}

i

// execute the cammand order
// return FILE pointer Type
// for the more stable program, you will need to upgrade.
FILE * process_cmd_args(int argc, char **argv, char *prompt){

	FILE *fp;

	// if the command is not "edit"
	if(strcmp(argv[0], "edit") != 0){
		printf("You inserted wrong command!!\n");

		// exit the program
		return NULL;
	}

	fp = fopen(argv[1], "r+");

	if(fp == NULL){
		fp = fopen(argv[1], "w+");
	}

       	return fp;
}
