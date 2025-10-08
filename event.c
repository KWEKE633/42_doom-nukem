/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enkwak <enkwak@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 14:15:42 by enkwak            #+#    #+#             */
/*   Updated: 2025/10/08 16:55:55 by enkwak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int	controls_working(int command, t_complete *game)
{
	int	works;

	works = 0;
	if (command == 65307)
		exit_point(game);
	if (command == 119)
		works = move_forward(game);
	if (command == 115)
		works = move_backward(game);
	if (command == 97)
		works = move_left(game);
	if (command == 100)
		works = move_right(game);
	if (command == 65361)
		works = rotate_left(game);
	if (command == 65363)
		works = rotate_right(game);
	if (works)
		render_frame(game);
	return (1);
}

// event.c

int	handle_mouse(int x, int y, t_complete *game)
{
	int		dx;
	int		dy;
	double	rot_speed;
	double	old_dir_x;
	double	old_plane_x;

	dx = x - (WIDTH / 2);
	dy = y - (HEIGHT / 2);
	if (dx == 0 && dy == 0)
		return (0);
	mlx_mouse_move(game->mlxpointer, game->winpointer, WIDTH / 2, HEIGHT / 2);
	// 水平方向の回転（左右の視点移動）
	rot_speed = -dx * MOUSE_SENSITIVITY_X;
	old_dir_x = game->player.dir_x;
	old_plane_x = game->player.plane_x;
	game->player.dir_x = game->player.dir_x * cos(rot_speed)
		- game->player.dir_y * sin(rot_speed);
	game->player.dir_y = old_dir_x * sin(rot_speed)
		+ game->player.dir_y * cos(rot_speed);
	game->player.plane_x = game->player.plane_x * cos(rot_speed)
		- game->player.plane_y * sin(rot_speed);
	game->player.plane_y = old_plane_x * sin(rot_speed)
		+ game->player.plane_y * cos(rot_speed);
	// 垂直方向の視点移動 (Pitch)
	game->player.pitch -= dy * MOUSE_SENSITIVITY_Y;
	if (game->player.pitch > PITCH_LIMIT)
		game->player.pitch = PITCH_LIMIT;
	if (game->player.pitch < -PITCH_LIMIT)
		game->player.pitch = -PITCH_LIMIT;
	return (0);
}
