/*
 * 21900066 Kim Kyung Jin
 * System programming line editor 
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>


// enum type for functions, assign numbers
typedef enum { PRINT = 0, DEL, SAVE, CHANGE, INSERT, QUIT, STATUS} CMD;

FILE *gfp = NULL;

// I dont know why here it is in main fuc.
const char *msg[] = {
	"file suecess"
};

char **buffer = NULL;


int get_total_lines(char **buf);	// get total line
int print(char **buf);  		// file printf
int del (char **buf);			// delete
int save (char **buf);			// file save
int change (char **b);			// file change
int insert(char **buf);			// insert somthing
int quit(char **buf);			// quit file
int status(char **buf);			// status of file

FILE * process_cmd_args(int argc, char **argv, char *prompt);	// execute the cammand order add parameter prompt;
							
char ** read_init_buffer (FILE *);	// read init buffer	
CMD get_cmd(char prompt);			// get the cmd from the user


// main function 
// the parameter is that array of pointer 
int main(int argc, char *argv[]){

	int(*exec_cmd[])(char **) = {print, del, save, change, insert, quit, status};

	// Basic comman
	char prompt = '*';
	
	// open file and change prompt
	FILE * fp = process_cmd_args(argc, argv, &prompt);

	char **buffer = read_init_buffer(fp);

	int ret = 0;

	while(ret >= 0) {     		// read command and execute
		CMD cmd = get_cmd (prompt);
		if (cmd >= 0 && cmd < STATUS + 1){
			ret = (exec_cmd[cmd])(buffer);
		} else {
			printf("invalid command \n");
			ret = 0;
		}


		if(ret > 0){
			printf("%s\n", msg[ret]);
		}
	}
	return 0;
}




int save(char **buf){

	if(gfp == NULL) {
		printf("file not found\n");
		return 0;
	}

	rewind(gfp);

	if(ftruncate(fileno(gfp), 0) != 0) {
		printf("Error");
		return 0;
	}

	for (int i = 0; buf[i] != NULL; i++){
		fputs(buf[i], gfp);
	}	

	printf("file saved\n");
	return 0;

}

// execute the cammand order
// return FILE pointer Type
// using <, > for argc, increase stability
// starting with edit, ./edit should be same..
FILE * process_cmd_args(int argc, char **argv, char *prompt){

	FILE *fp = NULL;

	if(argc < 3) {
		printf("You inserted wrong command!!\n");
		return NULL;
	}

	

	// eidt, ./edit should e handled sam
	if(strcmp(argv[1], "edit") != 0 ) {
		printf("You inserted wrong command!\n");
		return NULL;
	}
	

	// open the file!!
	fp = fopen(argv[2], "r+");

	if(fp == NULL){
		fp = fopen(argv[2], "w+");
		if(fp == NULL) {
			printf("Failed to open file!!");
			return NULL;
		}
	}


	if(argc > 4 && strcmp(argv[3], "-p") == 0) {

		if(strlen(argv[4]) == 1){
			*prompt = argv[4][0];
		} else {
			printf("Invalid pormpt\n");
	
		}
	}

       	return fp;
}



char **read_init_buffer(FILE *fp){

	char **buffer = NULL;
	char *line = NULL;
	size_t len = 0;
	ssize_t read;
	int line_count = 0;

	if (fp == NULL)
		return NULL;

	while((read = getline(&line, &len ,fp)) != -1){
		buffer = (char **)realloc(buffer, (line_count + 1) * sizeof(char*));

		if(buffer == NULL) {
			printf("memory faild");
			return NULL;
		}

		buffer[line_count] = strdup(line);
		line_count++;
	}

	free(line);
	buffer = (char **)realloc(buffer, (line_count + 1) * sizeof(char *));
	buffer[line_count] = NULL;

	return buffer;
}


// get the lenth of the cmd
// using switch 
CMD get_cmd(char prompt){

	char input[256];
	printf("%c ", prompt);

	if(fgets(input, sizeof(input), stdin) == NULL){
		return QUIT;
	}

	switch (input[0]){

		case 'q':
			return QUIT;
		case 's':
			return STATUS;
		case 'p':
			return PRINT;
		case 'd':
			return DEL;
		case 'w':
			return SAVE;
		case 'i':
			return INSERT;
		default:
			return -1;
	}
	return 0; 
}


// print the text contnts
int print(char **buf) {
	 if (buf == NULL) {
        	printf("Buffer is empty.\n");
	        return 0;
   	 }

	 for (int i = 0; buf[i] != NULL; i++) {
        	printf("%d: %s", i + 1, buf[i]);
   	 }
    return 0;
}

///print th status 

int status(char **buf){
	int count = 0;
	while(buf[count] != NULL) {
		count++;
	}

	printf("total line is the %d", count);
	return 0;

}

int quit(char **buf){


	if(buf != NULL){
		for(int i = 0; buf[i] != NULL; i++){
			free(buf[i]);
		}

		free(buf);
	}
	printf("quit\n");
	return -1;
}

int del(char **buf) {
	int line_num;

	 printf("Enter line number to delete: ");

	 if (scanf("%d", &line_num) != 1) {
		 printf("Invalid input.\n");
	        while (getchar() != '\n'); // Clear input buffer
        return 0;
	 }

	    while (getchar() != '\n'); // Clear input buffer

	    int line_count = 0;

	    while (buf[line_count] != NULL) {
	        line_count++;
	    }

	    if (line_num < 1 || line_num > line_count) {
	        printf("Invalid line number.\n");
	        return 0;
	    }

	    free(buf[line_num - 1]);

	    for (int i = line_num - 1; i < line_count; i++) {
	        buf[i] = buf[i + 1];
	    }

	    buf = (char **)realloc(buf, line_count * sizeof(char*));

	    printf("Line %d deleted successfully.\n", line_num);

    return 0;
}

int change(char **b) {

	int line_num;

       	printf("Enter line number to change: ");

	 if (scanf("%d", &line_num) != 1) {

         printf("Invalid input.\n");

         while (getchar() != '\n'); // Clear input buffer
				    //
        return 0;
    }

	    while (getchar() != '\n'); // Clear input buffer

	    int line_count = 0;

	    while (b[line_count] != NULL) {
	        line_count++;
	    }

	    if (line_num < 1 || line_num > line_count) {
	        printf("Invalid line number.\n");
	        return 0;
	    }

	    char *new_line = NULL;

	    size_t len = 0;

	    printf("Enter new line content: ");

	    if (getline(&new_line, &len, stdin) == -1) {
	       	free(new_line);
	        printf("Error reading input.\n");
	        return 0;
    }

	    free(b[line_num - 1]);
	    b[line_num - 1] = strdup(new_line);
	    free(new_line);

    printf("Line %d changed successfully.\n", line_num);
    return 0;
}






int insert(char **buf) {
	 int line_num;
	 char *line = NULL;
  	 size_t len = 0;
    
    // Replace the call to get_total_lines with a manual count
	int total_lines = 0;

	if (buf != NULL) {

        while (buf[total_lines] != NULL) {
            total_lines++;
        }

	}
    
        printf("Enter line number to insert at: ");

        if (scanf("%d", &line_num) != 1) {
           printf("Invalid input.\n");
           while (getchar() != '\n');
           return 0;
        }

       while (getchar() != '\n');

       if (line_num < 1 || line_num > total_lines + 1) {
           printf("Invalid line number.\n");
           return 0;
       }

       char *new_line = NULL;

       size_t new_line_len = 0;

       printf("Enter new line content: ");

       if (getline(&new_line, &new_line_len, stdin) == -1) {

           free(new_line);

           printf("Error reading input.\n");

           return 0;
    }

       char **new_buffer = (char **)realloc(buf, (total_lines + 2) * sizeof(char*));

       if (new_buffer == NULL) {

           printf("Memory allocation failed.\n");

           free(new_line);

           return -1;
       }

    // Update the local buf pointer to point to the new memory block
       buf = new_buffer;

       for (int i = total_lines; i >= line_num; i--) {
           buf[i + 1] = buf[i];
       }

       buf[line_num - 1] = strdup(new_line);
       buf[total_lines + 1] = NULL;
       free(new_line);

       printf("Line inserted successfully at line %d.\n", line_num);
       return 0;
}
