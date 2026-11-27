#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    //Відкриваємо файл для запису
    FILE *file = fopen("KI-251_Domashenko.txt", "w");
    if (file == NULL) {
        perror("Помилка відкриття файлу");
        return 1;
    }

    //Записуємо інформацію про батьківський процес до виклику fork,
    //щоб уникнути дублювання буферів у пам'яті
    fprintf(file, "Role: parent, PID: %d\n", getpid());
    fflush(file); //Примусово скидаємо буфер у файл перед fork()

    pid_t pid = fork();

    if (pid < 0) {
        //Помилка створення процесу
        perror("Помилка виклику fork()");
        fclose(file);
        return 1;
    } else if (pid == 0) {
        //Код дочірнього процесу
        fprintf(file, "Role: child, PID: %d\n", getpid());
        fflush(file);
        fclose(file);

        //Підставляємо сюди з нашого варіанту $B
        char *args[] = {"wget", "cs.stu.cn.ua", NULL};
        execvp(args[0], args);

        //Якщо execvp повернув керування то сталася помилка
        perror("Помилка виконання команди (execvp)");
        exit(1);
    } else {
        //Код батьківського процесу
        int status;
        if (waitpid(pid, &status, 0) == -1) {
            perror("Помилка очікування waitpid()");
            fclose(file);
            return 1;
        }

        //Перевірка, чи успішно завершився дочірній процес
        if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
            fprintf(stderr, "Дочірній процес завершився з кодом помилки: %d\n", WEXITSTATUS(status));
        }

        fclose(file);
    }

    return 0;
}
