
#include "get_next_line.h"

ssize_t read_file(int fd, char *buffer, ssize_t buffer_size)
{
    ssize_t n_bytes;

    n_bytes = read(fd, buffer, buffer_size);
    return n_bytes;
}

ssize_t nl_in_save(char *save) // Il faut que save soit nulle terminée
{
    ssize_t i;
    if (!save)
        return (-1);
    
    i = 0;
    while (save[i])
    {
        if (save[i] == '\n')
            return (i); // l'index exact de la newline
        i++;
    }
    return (-1);
}

char *return_and_clean(char **save, ssize_t nl_index)
{
    char *res;
    char *temp;

    res = malloc(sizeof(char) * (nl_index + 2));
    if (!res)
    {
        return (NULL);
    }
    ft_memcpy(res, *save, nl_index + 1);
    res[nl_index + 1] = '\0';
    temp = ft_strdup(&(*save)[nl_index + 1]);
    if (!temp)
    {
        free(res);
        return (NULL);
    }
    free(*save);
    *save = temp;
    return (res);
}

char *ft_add_buffer(char *save, char *buffer, int n_bytes)
{
    char *temp;
    if (save == NULL)
        return (ft_strjoin("", buffer, n_bytes));
    temp = ft_strjoin(save, buffer, n_bytes);
    if (!temp)
        return (NULL);
    free(save);
    save = temp;
    return (save);
}

char *get_next_line(int fd)
{
    char buffer[BUFFER_SIZE];
    static char *save;
    char *res;
    if (save && save [0] && nl_in_save(save) != -1)
        return (return_and_clean(&save, nl_in_save(save)));
    ssize_t n_bytes = read_file(fd, buffer, BUFFER_SIZE);
    ssize_t nl_index = nl_in_save(save);
    while (nl_index == -1 && n_bytes > 0)
    {
        save = ft_add_buffer(save, buffer, n_bytes);
        if (!save)
            return (NULL);
        nl_index = nl_in_save(save);
        if (nl_index != -1)
            return (return_and_clean(&save, nl_index));
        n_bytes = read_file(fd, buffer, BUFFER_SIZE);
    }
    if (nl_index != -1)
        return (return_and_clean(&save, nl_index));
    if (save != NULL && save[0] != '\0')
    {
        res = ft_strdup(save);
        if (!res)
            return (NULL);
        free(save);
        save = NULL;
        return (res);
    }
    return (NULL);
}
#include <fcntl.h>

int main(int ac, char **av)
{
    int i = 0;
    char *res;
    if (ac != 3)
        return -1;
    int fd = open(av[1], O_RDONLY);
    if (fd != -1)
    {
        while(i++ < atoi(av[2]))
        {
            res = get_next_line(fd);
            if (!res)
            {
                printf("%d\n", i);
                break;
            }
            printf("%d :\t|%s", i, res);
            free(res);
        }
    }
    return (0);
}






