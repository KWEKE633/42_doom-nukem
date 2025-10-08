/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: enkwak <enkwak@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 13:06:11 by enkwak            #+#    #+#             */
/*   Updated: 2025/10/08 19:51:52 by enkwak           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int	get_pixel_color(t_texture *tex, int x, int y)
{
	char	*dst;

	dst = tex->addr + (y * tex->line_length + x * (tex->bits_per_pixel / 8));
	return (*(unsigned int *)dst);
}

t_texture	*get_texture_by_side(t_ray *ray, t_complete *game)
{
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			return (game->east);
		else
			return (game->west);
	}
	else
	{
		if (ray->ray_dir_y > 0)
			return (game->soth);
		else
			return (game->noth);
	}
}

void	draw_vertical_line(t_ray *ray, t_complete *game, int x)
{
	t_texture	*tex;
	t_rcast		r;

	tex = get_texture_by_side(ray, game);
	r.tex_x = (int)(ray->wall_x * (double)(tex->width));
	if ((ray->side == 0 && ray->ray_dir_x > 0) || (ray->side == 1
			&& ray->ray_dir_y < 0))
		r.tex_x = tex->width - r.tex_x - 1;
	r.step = 1.0 * tex->height / ray->line_height;
	r.tex_pos = (ray->draw_start - HEIGHT / 2 + ray->line_height / 2) * r.step;
	r.y = ray->draw_start;
	while (r.y < ray->draw_end)
	{
		r.tex_y = (int)r.tex_pos & (tex->height - 1);
		r.tex_pos += r.step;
		r.color = get_pixel_color(tex, r.tex_x, r.tex_y);
		my_mlx_pixel_put(&game->img, x, r.y, r.color);
		r.y++;
	}
}

void	calc_raydir(t_ray *ray, t_player *player, int x)
{
	ray->camera_x = 2 * x / (double)WIDTH - 1;
	ray->ray_dir_x = player->dir_x + player->plane_x * ray->camera_x;
	ray->ray_dir_y = player->dir_y + player->plane_y * ray->camera_x;
	ray->map_x = (int)player->x;
	ray->map_y = (int)player->y;
	ray->delta_dist_x = fabs(1 / ray->ray_dir_x);
	ray->delta_dist_y = fabs(1 / ray->ray_dir_y);
}

// スプライトを描画するメイン関数
void	draw_sprites(t_complete *game)
{
	int		i;
	double	sprite_x;
	double	sprite_y;
	double	inv_det;
	double	transform_x;
	double	transform_y;
	int		sprite_screen_x;
	int		sprite_height;
	int		draw_start_y;
	int		draw_end_y;
	int		sprite_width;
	int		draw_start_x;
	int		draw_end_x;
	int		stripe;
	int		tex_x;
	int		d;
	int		tex_y;
	int		color;

	// スプライトを距離でソートする (まだ実装しない)

	i = 0;
	while (i < game->num_sprites)
	{
		// プレイヤーからの相対座標
		sprite_x = game->sprites[i]->x - game->player.x;
		sprite_y = game->sprites[i]->y - game->player.y;

		// カメラ行列の逆行列を計算
		inv_det = 1.0 / (game->player.plane_x * game->player.dir_y - game->player.dir_x * game->player.plane_y);
		transform_x = inv_det * (game->player.dir_y * sprite_x - game->player.dir_x * sprite_y);
		transform_y = inv_det * (-game->player.plane_y * sprite_x + game->player.plane_x * sprite_y); // Z in screen space

		if (transform_y <= 0) // スプライトがカメラの後ろにある場合は描画しない
		{
			i++;
			continue;
		}

		sprite_screen_x = (int)((WIDTH / 2) * (1 + transform_x / transform_y));

		// スプライトの幅と高さを計算
		sprite_height = abs((int)(HEIGHT / (transform_y)));
		draw_start_y = -sprite_height / 2 + HEIGHT / 2 + game->player.pitch;
		if (draw_start_y < 0)
			draw_start_y = 0;
		draw_end_y = sprite_height / 2 + HEIGHT / 2 + game->player.pitch;
		if (draw_end_y >= HEIGHT)
			draw_end_y = HEIGHT - 1;

		sprite_width = abs((int)(HEIGHT / (transform_y)));
		draw_start_x = -sprite_width / 2 + sprite_screen_x;
		if (draw_start_x < 0)
			draw_start_x = 0;
		draw_end_x = sprite_width / 2 + sprite_screen_x;
		if (draw_end_x >= WIDTH)
			draw_end_x = WIDTH - 1;
		
		// 垂直のストライプを描画
		stripe = draw_start_x;
		while (stripe < draw_end_x)
		{
			tex_x = (int)(256 * (stripe - (-sprite_width / 2 + sprite_screen_x)) * game->sprites[i]->texture->width / sprite_width) / 256;
			
			// Zバッファを確認
			if (transform_y > 0 && stripe > 0 && stripe < WIDTH && transform_y < game->z_buffer[stripe])
			{
				int y = draw_start_y;
				while (y < draw_end_y)
				{
					d = (y - (int)game->player.pitch) * 256 - HEIGHT * 128 + sprite_height * 128;
					tex_y = ((d * game->sprites[i]->texture->height) / sprite_height) / 256;
					color = get_pixel_color(game->sprites[i]->texture, tex_x, tex_y);
					if ((color & 0x00FFFFFF) != 0) // 黒色(透明色)は描画しない
						my_mlx_pixel_put(&game->img, stripe, y, color);
					y++;
				}
			}
			stripe++;
		}
		i++;
	}
} // doom

