/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_pattern1.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frapp <frapp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/09 22:18:30 by frapp             #+#    #+#             */
/*   Updated: 2024/10/09 22:18:31 by frapp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static inline void	flush_buffer(t_printf *restrict const data)
{
	int	write_val;

	write_val = write(data->fd, data->buffer.buffer, data->buffer.i);
	if (write_val == -1)
		data->return_val = -1;
	data->return_val += data->buffer.i;
	data->buffer.i = 0;
}

void	ft_printf_str(t_printf *restrict const data, const char *str)
{
	int				buffer_i;
	char			*buffer;

	buffer = data->buffer.buffer;
	buffer_i = data->buffer.i;
	while (*str)
	{
		buffer[buffer_i++] = *(str++);
		if (buffer_i == FT_PRINTF_BUFFER_SIZE)
		{
			data->buffer.i = buffer_i;
			buffer_i = 0;
			flush_buffer(data);
			if (data->return_val == -1)
				return ;
		}
	}
	data->buffer.i = buffer_i;
}

static int	pattern2(t_printf *restrict const data)
{
	unsigned long long int	nb;

	if (*(data->format) == 'd' || *(data->format) == 'i') {
		ft_printf_di(data, va_arg(data->arg, int));
	} else if (*(data->format) == 'f') {
		ft_printf_f(data);
	} else if (*(data->format) == 'u' || *(data->format) == 'X' || *(data->format) == 'x') {
		nb = va_arg(data->arg, unsigned);
		if (*(data->format) == 'u')
			ft_printf_unsigned(data, "0123456789", 10, nb);
		else if (*(data->format) == 'X')
			ft_printf_unsigned(data, "0123456789ABCDEF", 16, nb);
		else
			ft_printf_unsigned(data, "0123456789abcdef", 16, nb);
	} else if (*(data->format) == 'l') {
		if (data->format[1] == 'u') {
			ft_printf_unsigned(data, "0123456789", 10, va_arg(data->arg, long unsigned));
		} else if (data->format[1] == 'd' || data->format[1] == 'i') {
			ft_printf_di(data, va_arg(data->arg, long int));
		} else if (data->format[1] == 'l') {
			if (data->format[2] == 'u') {
				ft_printf_unsigned(data, "0123456789", 10, va_arg(data->arg, long long unsigned));
			} else if (data->format[2] == 'i' || data->format[2] == 'd') {
				ft_printf_di(data, va_arg(data->arg, long long int));
			} else {
				data->return_val= -1;
				return 2;
			}
			return 3;
		} else {
			data->return_val = -1;
			return 1;
		}
		return 2;
	} else if (*(data->format) == 'c') {
		data->buffer.buffer[data->buffer.i++] = va_arg(data->arg, int);
	} else if (*(data->format) == '%') {
		data->buffer.buffer[data->buffer.i++] = '%';
	} else {
		data->return_val = -1;
	}
	return 1;
}

//assumes data->format[0] to be the format specifier after a '%'
//assumes atleast 1 space in the output buffer
int	pattern(t_printf *restrict const data)
{
	const char				*str;
	unsigned long long int	nb;

	if (*(data->format) == 's')
	{
		str = va_arg(data->arg, char *);
		if (!str)
			ft_printf_str(data, "(null)");
		else
			ft_printf_str(data, str);
	}
	else if (*(data->format) == 'p')
	{
		nb = va_arg(data->arg, unsigned long long);
		if (!nb)
			ft_printf_str(data, "(nil)");
		else
		{
			ft_printf_str(data, "0x");
			ft_printf_unsigned(data, "0123456789abcdef", 16, nb);
		}
	}
	else
		return pattern2(data);
	return 1;
}
