#ifndef BUFFER_SIZE
#define BUFFER_SIZE 1024
#endif

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

char	*ft_strjoin(char const *s1, char const *s2, ssize_t buffer_size);
char *ft_strdup(const char *s);
void	*ft_memcpy(void *dest, const void *src, size_t n);
