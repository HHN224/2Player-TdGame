#ifndef _ANIMATION_H_
#define _ANIMATION_H_

#include"timer.h"

#include<vector>
#include<functional>
#include<SDL.h>

class Animation
{
public:
	typedef std::function<void()> PlayCallBack;

public:
	Animation()
	{
		timer.set_one_shot(false);
		timer.set_on_timeout(
			[&]()
			{
				idx_frame++;
				if (idx_frame >= rect_src_list.size())
				{
					idx_frame = is_loop ? 0 : rect_src_list.size() - 1;
					if(on_finished)
						on_finished();
				}
			}
		);
	}

	~Animation() = default;

	void resst()
	{
		timer.restart();

		idx_frame = 0;
	}

	void set_frame_data(SDL_Texture* texture, int num_x, int num_y , const std::vector<int>& idx_list)
	{
		int width_tex, height_tex;

		this->texture = texture;
		SDL_QueryTexture(texture, nullptr, nullptr, &width_tex, &height_tex);
		width_frame = width_tex / num_x, height_frame = height_tex / num_y;

		rect_src_list.resize(idx_list.size());
		for (size_t i = 0 ; i < idx_list.size(); i++)
		{
			int idx = idx_list[i];
			SDL_Rect& rect_src = rect_src_list[i];

			rect_src.x = (idx % num_x) * width_frame;
			rect_src.y = (idx / num_x) * height_frame;
			rect_src.w = width_frame, rect_src.h = height_frame;
		}
	}

	void set_loop(bool is_loop)
	{
		this->is_loop = is_loop;
	}

	void set_interval(double interval)
	{
		timer.set_wait_time(interval);
	}

	void set_on_finished(PlayCallBack on_finished)
	{
		this->on_finished = on_finished;
	}

	void set_tint(Uint8 r, Uint8 g, Uint8 b)
	{
		tint_r = r;
		tint_g = g;
		tint_b = b;
	}

	void on_update(double delta)
	{
		timer.on_update(delta);
	}

	void on_render(SDL_Renderer* renderer, const SDL_Point& pos_dst, double angle = 0, double scale = 1) const
	{
		static SDL_Rect rect_dst;

		rect_dst.y = pos_dst.y, rect_dst.x = pos_dst.x;
		rect_dst.w = (int)(width_frame * scale), rect_dst.h = (int)(height_frame * scale);

		SDL_SetTextureColorMod(texture, tint_r, tint_g, tint_b);
		SDL_RenderCopyEx(renderer, texture, &rect_src_list[idx_frame], &rect_dst, angle, nullptr, SDL_RendererFlip:: SDL_FLIP_NONE);
		SDL_SetTextureColorMod(texture, 255, 255, 255);
	}

private:
	Timer timer;
	bool is_loop = true;
	size_t idx_frame = 0;
	PlayCallBack on_finished;
	SDL_Texture* texture = nullptr;
	std:: vector<SDL_Rect> rect_src_list;
	int width_frame, height_frame;
	Uint8 tint_r = 255;
	Uint8 tint_g = 255;
	Uint8 tint_b = 255;
};

#endif // !_ANIMATION_H
