/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 18:20:03 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/01/24 11:23:36 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	check_line(char *stock)
{
	int	i;

	i = 0;
	while (stock && stock[i])
	{
		if (stock[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

char	*get_line(char *stock, int pos)
{
	char	*line;
	int		i;

	i = 0;
	if (stock[i] == '\0')
		return (NULL);
	line = malloc(sizeof(char) * pos + 2);
	if (!line)
		return (NULL);
	while (i <= pos)
	{
		line[i] = stock[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*ft_strjoin(char *s1, char *s2)
{
	char	*str;
	int		i;
	int		j;

	if (!s1)
	{
		s1 = malloc(sizeof(char) * 1);
		if (!s1)
			return (NULL);
		s1[0] = '\0';
	}
	str = malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!str)
		return (free(s1), NULL);
	i = -1;
	while (s1[++i])
		str[i] = s1[i];
	j = 0;
	while (s2[j])
		str[i++] = s2[j++];
	str[i] = '\0';
	free(s1);
	return (str);
}

char	*clean_stock(char *stock, int pos)
{
	char	*new_stock;
	int		i;
	int		len;

	i = 0;
	len = ft_strlen(stock) - pos - 1;
	if (len <= 0)
	{
		free(stock);
		return (NULL);
	}
	new_stock = malloc(sizeof(char) * len + 1);
	if (!new_stock)
		return (NULL);
	pos++;
	while (stock[pos])
		new_stock[i++] = stock[pos++];
	new_stock[i] = '\0';
	free(stock);
	return (new_stock);
}

char	*get_next_line(int fd)
{
	static char	*stock;
	char		*buffer;
	char		*line;
	int			nbyte;
	int			pos;

	buffer = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	nbyte = 1;
	while (check_line(stock) == -1 && nbyte != 0)
	{
		nbyte = read(fd, buffer, BUFFER_SIZE);
		if (nbyte == -1)
			return (free(buffer), NULL);
		buffer[nbyte] = '\0';
		stock = ft_strjoin(stock, buffer);
	}
	free(buffer);
	pos = check_line(stock);
	if (pos == -1)
		pos = ft_strlen(stock) - 1;
	line = get_line(stock, pos);
	stock = clean_stock(stock, pos);
	return (line);
}
