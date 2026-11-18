/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouikan <ayouikan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 15:03:12 by ayouikan          #+#    #+#             */
/*   Updated: 2026/11/16 15:21:53 by ayouikan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t  ft_strlen(const char *s)
{
        size_t  i;

        i = 0;
        while (s[i])
                i++;
        return (i);
}
void    *ft_memcpy(void *dest, const void *src, size_t n)
{
        size_t                          i;
        const unsigned char     *str;
        unsigned char           *destr;

        i = 0;
        str = (const unsigned char *) src;
        destr = (unsigned char *) dest;
        while (i < n)
        {
                destr[i] = str[i];
                i++;
        }
        return (dest);
}
size_t  ft_strlcat(char *dest, const char *src, size_t dsize)
{
        size_t  i;
        size_t  j;
        size_t  dest_len;
        size_t  src_len;

        dest_len = ft_strlen(dest);
        src_len = ft_strlen(src);
        i = 0;
        j = dest_len;
        if (dest_len >= dsize)
                return (src_len + dsize);
        while (src[i] && j + 1 < dsize)
        {
                dest[j++] = src[i++];
        }
        if (dsize > dest_len)
                dest[j] = '\0';
        return (dest_len + src_len);
}
char    *ft_strjoin(char const *s1, char const *s2)
{
        char    *join;
        size_t  len1;
        size_t  len2;

        if (!s1 || !s2)
                return (NULL);
        len1 = ft_strlen(s1);
        len2 = ft_strlen(s2);
        join = malloc(len1 + len2 + 1);
        if (!join)
                return (NULL);
        ft_memcpy(join, s1, len1);
        join[len1] = '\0';
        ft_strlcat(join, s2, len1 + len2 + 1);
        return (join);
}
char    *ft_strchr(const char *s, int c)
{
        int     i;

        i = 0;
        while (s[i])
        {
                if (s[i] == (unsigned char)c)
                        return ((char *) &s[i]);
                i++;
        }
        if (s[i] == (unsigned char)c)
                return ((char *)&s[i]);
        return (NULL);
}
char    *ft_substr(char const *s, unsigned int start, size_t len)
{
        unsigned int    s_len;
        size_t                  i;
        size_t                  sub_len;
        char                    *sub;

        if (!s)
                return (NULL);
        i = 0;
        s_len = ft_strlen(s);
        if (start > s_len)
                sub_len = 0;
        else if (len > s_len - start)
                sub_len = s_len - start;
        else
                sub_len = len;
        sub = malloc(sub_len + 1);
        if (!sub)
                return (NULL);
        while (i < sub_len)
        {
                sub[i] = s[start + i];
                i++;
        }
        sub[i] = '\0';
        return (sub);
}
char	*ft_strdup(const char *s)
{
	char	*str;
	int		i;

	i = 0;
	str = malloc(ft_strlen(s) + 1);
	if (!str)
		return (NULL);
	while (s[i])
	{
		str[i] = s[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}