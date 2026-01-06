#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <time.h>
typedef struct {
    char nome[30];
    int velocita;
    int resistenza;
}Renna;
int main(void) {
    int fd[2];
    pid_t pid;
    if (pipe(fd) == -1) {
        perror("Pipe");
        exit(1);
    }
    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }
    ////figlio elfo
    ///
    if (pid == 0) {
        close(fd[0]);
        srand(time(NULL));
        int num = 5 + rand() % 8;
        for (int i = 0; i < num; i++) {

            Renna renna;
            strcpy(renna.nome, "Renna");
            renna.velocita = 50 + rand() % 51;
            renna.resistenza = 1 + rand() % 10;
            write(fd[1], &renna, sizeof(Renna));
        }
        Renna sentinella;
        sentinella.velocita = -1;
        write(fd[1], &sentinella, sizeof(Renna));
        close(fd[1]);

    }else {
        close(fd[1]);
        Renna *renna=NULL;
        int count=0;
        while (1) {
            Renna r;
            read(fd[0], &r, sizeof(r));
            if (r.velocita == -1) {
                break;
            }
            renna=realloc(renna,(count+1)*sizeof(Renna));// realloc serve per ingrandire l'array dinamico quando arriva una nuova renna,
            renna[count]=r;
            count++;
        }
        close(fd[0]);
        wait(NULL);

        int max=0;
        for (int i = 0; i < count; i++) {
            printf("Renna %d -> velocita: %d km/h, resistenza: %d\n",
                   i + 1,renna[i].velocita,renna[i].resistenza);
        }
        for (int i = 1; i < count; i++) {
            if (renna[i].velocita > renna[max].velocita) {
                max = i;
            }
        }
        printf("\n%s guidera la slitta con velocita %d km/h\n",renna[max].nome,renna[max].velocita);
        free(renna);
        return 0;
    }
}