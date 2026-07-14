#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <sys/stat.h>

#define EXT_LEN 10
#define MAX_PATH_LEN 1024

void strip_newline(char *str)
{
    size_t len = strlen(str);
    if (len > 0 && str[len-1] == '\n')
        str[len-1] = '\0';
}

char *get_filename_ext(char *filename)
{
    char *dot = strrchr(filename, '.');
    if (!dot || dot == filename) return "";
    return dot + 1;
}

int main()
{
    FILE *pread = popen("ls", "r");
    char buffer[MAX_PATH_LEN];
    struct stat st;

    while (fgets(buffer, sizeof(buffer), pread) != NULL)
    {
        strip_newline(buffer);

        if (stat(buffer, &st) != 0)
        {
            perror(buffer);
            continue;
        }

        if (!S_ISREG(st.st_mode))
        {
            continue;
        }

        char *ext = get_filename_ext(buffer);
        if (strlen(ext) == 0)
        {
            continue;
        }

        char dirname[64];

        snprintf(dirname, sizeof(dirname), "bloat_%s", ext);
        mkdir(dirname, 0755);

        char dest[MAX_PATH_LEN + 64];
        snprintf(dest, sizeof(dest), "%s/%s", dirname, buffer);

        if (rename(buffer, dest) != 0)
        {
            perror("rename");
        }
        else
        {
            printf("Move %s -> %s\n", buffer, dest);
        }
    }

    pclose(pread);
    return 0;
}
