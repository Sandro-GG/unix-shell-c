#include <stdio.h>
#include <string.h>
#include <unistd.h> // fork, exec
#include <sys/wait.h> // wait
#include <sys/types.h>
#include <stdlib.h>

int main() {
    char text[999];
    char *args[64];
    const char s[] = ",.():;!? ";

    while(1) {
        printf("my_shell> ");
        fflush(stdout);

        fgets(text, 999, stdin);
        text[strcspn(text, "\r\n")] = '\0';

        int i = 0;
        char *token;
        token = strtok(text, s);
        while (token != NULL && i < 63) {
            args[i] = token;
            i++;
            token = strtok(NULL, s);
        }
        args[i] = NULL;

        if (args[0] == NULL) continue;
        if (!strcmp(args[0], "exit")) break;

        pid_t pidOrZero = fork();
        if (pidOrZero == 0) {
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        } else {
            wait(NULL);
        }
    }

    return 0;
}