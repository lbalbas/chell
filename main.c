#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>

#define CHELL_RL_BUFSIZE 1024
#define CHELL_TOK_BUFSIZE 64
#define CHELL_TOK_DELIM " \t\r\n\a"

char *chell_read_line(void) {
    int bufsize = CHELL_RL_BUFSIZE;
    int position = 0;
    char *buffer = malloc(sizeof(char) * bufsize);
    int c;

    if(!buffer) {
        fprintf(stderr, "chell: allocation error\n");
        exit(EXIT_FAILURE);
    }

    while(1) {
        c = getchar();

        if(c == EOF || c == '\n') {
            buffer[position] = '\0';
            return buffer;
        } else {
            buffer[position] = c;
        }

        position++;
        if(position >= bufsize) {
            bufsize += CHELL_RL_BUFSIZE;
            buffer = realloc(buffer, bufsize);
            if(!buffer) {
                fprintf(stderr, "chell: allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
    }
}

char **chell_split_line(char *line){
    int bufsize = CHELL_TOK_BUFSIZE, position = 0;
    char **tokens = malloc(bufsize * sizeof(char*));
    char *token;

    if(!tokens){
        fprintf(stderr, "chell: alloc error\n");
        exit(EXIT_FAILURE);
    }

    token = strtok_s(line, CHELL_TOK_DELIM);
    while (token != NULL){
        tokens[position] = token;
        position ++;

        if(position >= bufsize){
            bufsize += CHELL_TOK_BUFSIZE;
            tokens = realloc(tokens, bufsize * sizeof(char));
            if (!tokens) {
                   fprintf(stderr, "lsh: allocation error\n");
                   exit(EXIT_FAILURE);
            }
        }
        token = strtok_s(line, CHELL_TOK_DELIM);
    }
    tokens[position] = NULL;
    return tokens;
}

int chell_launch(char **args){
    pid_t pid, wpid;
    int status;

    pid = fork()
    if (pid == 0){
        if(execvp(args[0], args) == -1){
            perror("chell")
        }
        exit(EXIT_FAILURE)
    }else if(pid < 0){
        perror("chell")
    }else {
        do{
            wpid = waitpid(pid, &status, WUNTRACED)
        }while (!WIFEXITED(status) && !WIFSIGNALED(status))
    }
    return 1;
}

void chell_loop(void) {
    char * line;
    char **args;
    int status;

    do {
        printf("> ");
        line = chell_read_line();
        args = chell_split_line(line);
        status = chell_execute(args);

        free(line);
        free(args);
    }while (status);
}

int main(int argc, char **argv) {
    chell_loop();

    return EXIT_SUCCESS;
}
