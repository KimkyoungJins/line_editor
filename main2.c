#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

// enum type for functions, assign numbers
typedef enum { PRINT = 0, DEL, SAVE, CHANGE, INSERT, QUIT, STATUS} CMD;

const char *msg[] = {
	"file suecess"
};

// 전역 변수
FILE *g_fp = NULL;
int g_insert_mode = 0; // 0: command mode, 1: insert mode

int print(char **buf);
int del (char **buf);
int save (char **buf);
int change (char **b);
int insert(char **buf);
int quit(char **buf);
int status(char **buf);
CMD get_cmd(char prompt);

FILE * process_cmd_args(int argc, char **argv, char *prompt);
char ** read_init_buffer (FILE *);

// main function
int main(int argc, char *argv[]){

	int(*exec_cmd[])(char **) = {print, del, save, change, insert, quit, status};
    
    char prompt = '*';
    g_fp = process_cmd_args(argc, argv, &prompt);
    
    if (g_fp == NULL) {
        return 1;
    }
    
    char **buffer = read_init_buffer(g_fp);
    
    int ret = 0;
    
    while(ret >= 0) {
        CMD cmd = get_cmd(prompt);
        
        if (g_insert_mode) {
            // 삽입 모드일 때
            insert(buffer); // 계속해서 입력을 받아 버퍼에 추가
        } else {
            // 명령 모드일 때
            if (cmd >= 0 && cmd <= STATUS){
                ret = (exec_cmd[cmd])(buffer);
            } else {
                printf("invalid command \n");
                ret = 0;
            }
        }
        
        if(ret > 0){
            printf("%s\n", msg[ret]);
        }
    }
    
    if(g_fp) {
        fclose(g_fp);
    }
    return 0;
}


FILE * process_cmd_args(int argc, char **argv, char *prompt){

	FILE *fp = NULL;

	if(argc < 3) {
		printf("Usage: ./main edit <filename> [-p <prompt>]\n");
		return NULL;
	}

	if(strcmp(argv[1], "edit") != 0) {
		printf("You inserted wrong command!\n");
		return NULL;
	}
	
	fp = fopen(argv[2], "r+");

	if(fp == NULL){
		fp = fopen(argv[2], "w+");
		if(fp == NULL) {
			printf("Failed to open file!!\n");
			return NULL;
		}
	}

	if(argc > 4 && strcmp(argv[3], "-p") == 0) {
		if(strlen(argv[4]) == 1){
			*prompt = argv[4][0];
		} else {
			printf("Invalid prompt\n");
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
        char **new_buffer = (char **)realloc(buffer, (line_count + 1) * sizeof(char*));
        if(new_buffer == NULL) {
            printf("memory faild");
            free(line);
            if(buffer) {
                for(int i = 0; i < line_count; i++) free(buffer[i]);
                free(buffer);
            }
            return NULL;
        }
        buffer = new_buffer;
        buffer[line_count] = strdup(line);
        line_count++;
	}

	free(line);
    buffer = (char **)realloc(buffer, (line_count + 1) * sizeof(char *));
    if (buffer) {
        buffer[line_count] = NULL;
    }

	return buffer;
}


CMD get_cmd(char prompt){
    char input[256];
    
    if (g_insert_mode) {
        printf("> ");
    } else {
        printf("%c ", prompt);
    }

    if (fgets(input, sizeof(input), stdin) == NULL) {
        return QUIT;
    }
    
    char *end = input + strlen(input) - 1;
    while (end >= input && isspace((unsigned char)*end)) {
        *end-- = '\0';
    }

    if (g_insert_mode) {
        if (strcmp(input, ".") == 0) {
            g_insert_mode = 0;
            return -1;
        }
        return INSERT;
    }
    
    char cmd_char;
    int items_read;

    items_read = sscanf(input, "%c", &cmd_char);
    if (items_read == 1) {
        switch (cmd_char) {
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
                g_insert_mode = 1;
                return INSERT;
            default:
                return -1;
        }
    }
    return -1;
}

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

int status(char **buf){
	int count = 0;
	if (buf == NULL) {
		printf("total line is 0.\n");
		return 0;
	}
	while(buf[count] != NULL) {
		count++;
	}
	printf("Total line is %d.\n", count);
	return 0;
}

int quit(char **buf){
	if(buf != NULL){
		for(int i = 0; buf[i] != NULL; i++){
			free(buf[i]);
		}
		free(buf);
	}
	if (g_fp) {
		fclose(g_fp);
		g_fp = NULL;
	}
	printf("Quitting program. Goodbye!\n");
	return -1;
}

int save(char **buf){
    if (g_fp == NULL) {
        printf("file not found\n");
        return 0;
    }
    
    rewind(g_fp);
    
    if(ftruncate(fileno(g_fp), 0) != 0) {
        printf("Error\n");
        return 0;
    }

    for (int i = 0; buf[i] != NULL; i++){
        fputs(buf[i], g_fp);
    }
    
    printf("file saved\n");
    return 0;
}

int del(char **buf) {
    int line_num;
    printf("Enter line number to delete: ");
    if (scanf("%d", &line_num) != 1) {
        printf("Invalid input. Please enter a number.\n");
        while (getchar() != '\n');
        return 0;
    }
    while (getchar() != '\n');

    if (buf == NULL) {
        printf("Buffer is empty.\n");
        return 0;
    }
    
    int line_count = 0;
    while (buf[line_count] != NULL) {
        line_count++;
    }

    if (line_num < 1 || line_num > line_count) {
        printf("Invalid line number. Must be between 1 and %d.\n", line_count);
        return 0;
    }

    free(buf[line_num - 1]);
    for (int i = line_num - 1; i < line_count; i++) {
        buf[i] = buf[i + 1];
    }

    char **new_buffer = (char **)realloc(buf, line_count * sizeof(char*));
    if (new_buffer == NULL && line_count > 0) {
        printf("Memory reallocation failed.\n");
        return 0;
    }
    buf = new_buffer;

    printf("Line %d deleted successfully.\n", line_num);
    return 0;
}

int change(char **b) {
    int line_num;
    printf("Enter line number to change: ");
    if (scanf("%d", &line_num) != 1) {
        printf("Invalid input. Please enter a number.\n");
        while (getchar() != '\n');
        return 0;
    }
    while (getchar() != '\n');

    if (b == NULL) {
        printf("Buffer is empty.\n");
        return 0;
    }
    
    int line_count = 0;
    while (b[line_count] != NULL) {
        line_count++;
    }

    if (line_num < 1 || line_num > line_count) {
        printf("Invalid line number. Must be between 1 and %d.\n", line_count);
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
    int line_num = 0; // 삽입 모드에서는 라인 번호가 의미 없으므로 0으로 초기화
    
    char *new_line = NULL;
    size_t len = 0;
    
    // get_cmd에서 이미 입력을 받았으므로, 바로 버퍼에 추가하는 로직을 실행
    ssize_t read = getline(&new_line, &len, stdin);
    if (read == -1 || strcmp(new_line, ".\n") == 0) {
        if (new_line) free(new_line);
        g_insert_mode = 0;
        return 0;
    }

    int line_count = 0;
    if (buf != NULL) {
        while (buf[line_count] != NULL) {
            line_count++;
        }
    }
    
    char **new_buffer = (char **)realloc(buf, (line_count + 2) * sizeof(char*));
    if (new_buffer == NULL) {
        printf("Memory allocation failed.\n");
        free(new_line);
        return -1;
    }
    buf = new_buffer;
    
    // 항상 마지막에 추가 (append)
    buf[line_count] = strdup(new_line);
    buf[line_count + 1] = NULL;
    free(new_line);
    
    return 0;
}
