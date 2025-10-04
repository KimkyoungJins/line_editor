#include <stdio.h>

int print(char **buf);  		// file printf
int del (char **buf);			// delete
int save (char **buf);			// file save
int change (char **b);		// file change
int insert(char **buf);			// insert somthing
int quit(char **buf);			// quit file
int status(char **buf);			// status of file


FILE * process_cmd_args(int, char **);
char ** read_init_buffer (FILE *);
CMD get_cmd(char);


// enum type for functions, assign numbers
typedef enum { PRINT = 0, DEL, SAVE, CHANGE, INSERT, QUIT, STATUS} CMD;
				

// main function 
// the parameter is that array of pointer 
int main(int argc, char **argv[]){

	int(*exec_cmd[](char **) = {print, del, save, change, insert, quit, status};
	char prompt = "*";


	// open file and change prompt
	FILE * fp = process_cmd_args(argc, argv, & prompt);
	chat **buffer = read_init_buffer(fp);
	int ret = 0;

	while(ret >= 0) {



	}


	


	return 0;
}
