/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouikan <ayouikan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 09:55:42 by ayouikan          #+#    #+#             */
/*   Updated: 2026/11/16 16:58:08 by ayouikan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>

static int ft_read(int fd , char **storge)
{
    char *buffer;
    char *tmp;
    int r_bytes;

    buffer = malloc(BUFFER_SIZE +1);
    if(!buffer)
        return -1;
    while(!ft_strchr(*storge,'\n'))
    {
        r_bytes = read(fd,buffer,BUFFER_SIZE);
        if(r_bytes < 0)
            return (free(buffer),-1);
        if(r_bytes == 0)
            break;
        buffer[r_bytes] = '\0';
        tmp = ft_strjoin(*storge,buffer);
        if(!tmp)
            return (free(buffer),-1);
        free(*storge);
        *storge = tmp;
    }
    free(buffer);
    return(0);
}
static char *find_line(char *storge)
{
    char *line;
    int i;

    i = 0;
    while(storge[i] && storge[i] != '\n')
        i++;
    if(storge[i] == '\n')
        i++;
    line = ft_substr(storge,0,i);    
    return line;
}
static char *up_storge(char *storge)
{
    char *up_storge;
    size_t end;
    size_t start;

    start = 0;
    while(storge[start] && storge[start] != '\n')
        start++;
    if(storge[start] == '\n')
        start++;
    end = ft_strlen(storge + start);
    up_storge = ft_substr(storge,start,end);
    free(storge);
    if(!up_storge || !up_storge[0])
    {
        free(up_storge);
        return NULL;
    }
    return up_storge;
}
char *get_next_line(int fd)
{
    static char *storge;
    char *line;

    if(fd < 0 || BUFFER_SIZE <= 0)
        return NULL;
    if(!storge)
        storge = ft_strdup("");
    if(!storge || ft_read(fd,&storge) < 0)
        return (free(storge),storge = NULL,NULL);
    if(!storge[0])
        return (free(storge),storge = NULL,NULL);
    line = find_line(storge);
    if(!line)
        return (free(storge),storge = NULL,NULL);
    storge = up_storge(storge);
    return(line);
}
#include <stdio.h>
int main ()
{
    int fd = open("hello.txt",O_RDONLY);
    printf("%s",get_next_line(fd));
    printf("%s",get_next_line(fd));
}