#ifndef _CLUSTER_SLIME_ENEMY_H_
#define	_CLUSTER_SLIME_ENEMY_H_

#include"enemy.h"
#include"config_manager.h"
#include"resources_manager.h"

class ClusterSlimeEnemy : public Enemy
{
public:
	ClusterSlimeEnemy()
	{
		static const ResourcesManager::TexturePool& texture_pool
			= ResourcesManager:: GetInstance()->get_texture_pool();
		static SDL_Texture* tex_slime = texture_pool.find(ResID:: Tex_Slime)->second;
		static SDL_Texture* tex_slime_sketch = texture_pool.find(ResID:: Tex_SlimeSketch)->second;
		static ConfigManager:: EnemyTemplate& cluster_template = ConfigManager:: GetInstance()->cluster_slime_template;

		static const std::vector<int> idx_list_up = { 6, 7, 8, 9, 10, 11 };
		static const std::vector<int> idx_list_down = { 0, 1, 2, 3, 4, 5 };
		static const std::vector<int> idx_list_left = { 18, 19, 20, 21, 22, 23 };
		static const std::vector<int> idx_list_right = { 12, 13, 14, 15, 16, 17 };

		anim_up.set_loop(true); anim_up.set_interval(0.12);
		anim_up.set_frame_data(tex_slime, 6, 4, idx_list_up);
		anim_down.set_loop(true); anim_down.set_interval(0.12);
		anim_down.set_frame_data(tex_slime, 6, 4, idx_list_down);
		anim_left.set_loop(true); anim_left.set_interval(0.12);
		anim_left.set_frame_data(tex_slime, 6, 4, idx_list_left);
		anim_right.set_loop(true); anim_right.set_interval(0.12);
		anim_right.set_frame_data(tex_slime, 6, 4, idx_list_right);

		anim_up_sketch.set_loop(true); anim_up_sketch.set_interval(0.12);
		anim_up_sketch.set_frame_data(tex_slime_sketch, 6, 4, idx_list_up);
		anim_down_sketch.set_loop(true); anim_down_sketch.set_interval(0.12);
		anim_down_sketch.set_frame_data(tex_slime_sketch, 6, 4, idx_list_down);
		anim_left_sketch.set_loop(true); anim_left_sketch.set_interval(0.12);
		anim_left_sketch.set_frame_data(tex_slime_sketch, 6, 4, idx_list_left);
		anim_right_sketch.set_loop(true); anim_right_sketch.set_interval(0.12);
		anim_right_sketch.set_frame_data(tex_slime_sketch, 6, 4, idx_list_right);

		max_hp = cluster_template.hp;
		max_speed = cluster_template.speed;
		damage = cluster_template.damage;
		reward_ratio = cluster_template.reward_ratio;
		recover_interval = cluster_template.recover_interval;
		recover_range = cluster_template.recover_range;
		recover_intensity = cluster_template.recover_intensity;

		render_scale = 4.0 / 3.0;
		size.x = 64, size.y = 64;
		hp = max_hp, speed = max_speed;

		color_hp_fill = { 255, 186, 92, 255 };
		color_hp_border = { 140, 78, 32, 255 };
	}

	~ClusterSlimeEnemy() = default;

	int split_count() const override
	{
		return 2;
	}

private:

};

#endif // !_CLUSTER_SLIME_ENEMY_H_
