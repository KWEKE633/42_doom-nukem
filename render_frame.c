/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_frame.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enkwak <enkwak@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 15:10:04 by enkwak            #+#    #+#             */
/*   Updated: 2025/10/08 19:52:07 by enkwak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

// void	draw_floor_ceiling(t_complete *game)
// {
// 	int	x;
// 	int	y;

// 	y = 0;
// 	while (y < HEIGHT / 2)
// 	{
// 		x = 0;
// 		while (x < WIDTH)
// 		{
// 			my_mlx_pixel_put(&game->img, x, y, game->ceiling_color);
// 			x++;
// 		}
// 		y++;
// 	}
// 	while (y < HEIGHT)
// 	{
// 		x = 0;
// 		while (x < WIDTH)
// 		{
// 			my_mlx_pixel_put(&game->img, x, y, game->floor_color);
// 			x++;
// 		}
// 		y++;
// 	}
// }

// render_frame.c

// render_frame.c

void	draw_floor_ceiling(t_complete *game)
{
	int		y;
	int		x;
	float	ray_dir_x0;
	float	ray_dir_y0;
	float	ray_dir_x1;
	float	ray_dir_y1;
	float	p;
	float	pos_z;
	float	row_distance;
	float	floor_step_x;
	float	floor_step_y;
	float	floor_x;
	float	floor_y;
	int		tx;
	int		ty;
	int		color;

	y = 0;
	while (y < HEIGHT)
	{
		// 最も左(x=0)と最も右(x=WIDTH)の光線を計算
		ray_dir_x0 = game->player.dir_x - game->player.plane_x;
		ray_dir_y0 = game->player.dir_y - game->player.plane_y;
		ray_dir_x1 = game->player.dir_x + game->player.plane_x;
		ray_dir_y1 = game->player.dir_y + game->player.plane_y;

		// 現在のyピクセルは、画面の中心からどれくらいの位置にあるか
		// p < 0 は天井、 p > 0 は床
		p = y - HEIGHT / 2.0 - game->player.pitch;

		// カメラのZ座標。上下移動に対応させる場合はここも変更する
		pos_z = 0.5 * HEIGHT;

		// 水平方向の距離を計算
		row_distance = pos_z / p;

		// 各ステップでの移動量を計算
		floor_step_x = row_distance * (ray_dir_x1 - ray_dir_x0) / WIDTH;
		floor_step_y = row_distance * (ray_dir_y1 - ray_dir_y0) / WIDTH;

		// 現在のyにおける、最も左のピクセルの実際の座標
		floor_x = game->player.x + row_distance * ray_dir_x0;
		floor_y = game->player.y + row_distance * ray_dir_y0;

		x = 0;
		while (x < WIDTH)
		{
			// 座標を整数に変換し、テクスチャのサイズでラップアラウンドさせる
			tx = (int)(game->floor->width * (floor_x - (int)floor_x)) & (game->floor->width - 1);
			ty = (int)(game->floor->height * (floor_y - (int)floor_y)) & (game->floor->height - 1);

			// 次のピクセルのために座標を更新
			floor_x += floor_step_x;
			floor_y += floor_step_y;

			// 天井か床かを判断してテクスチャから色を取得
			if (p < 0)
				color = get_pixel_color(game->ceiling, tx, ty);
			else
				color = get_pixel_color(game->floor, tx, ty);
			
			my_mlx_pixel_put(&game->img, x, y, color);
			x++;
		}
		y++;
	}
} //doom

void	clear_image(t_complete *game)
{
	if (game->img.img)
		mlx_destroy_image(game->mlxpointer, game->img.img);
	game->img.img = mlx_new_image(game->mlxpointer, WIDTH, HEIGHT);
	game->img.addr = mlx_get_data_addr(game->img.img, &game->img.bpp,
			&game->img.line_length, &game->img.endian);
}

int	render_frame(t_complete *game)
{
	t_mini	min;	

	ft_memset(&min, 0, sizeof(t_mini));
	clear_image(game);
	draw_floor_ceiling(game);
	raycast(game);
	draw_sprites(game);
	draw_minimap(game, min);
	draw_minimap_player(game);
	mlx_put_image_to_window(game->mlxpointer, game->winpointer, game->img.img,
		0, 0);
	return (0);
}
