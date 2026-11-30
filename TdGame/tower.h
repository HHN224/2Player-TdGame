#ifndef _TOWER_H_
#define _TOWER_H_

#include"vector2.h"
#include"animation.h"
#include"tower_type.h"
#include"bullet_manager.h"
#include"timer.h"
#include"facing.h"
#include"enemy_manager.h"


class Tower
{
public:
	Tower()
	{
		timer_fire.set_one_shot(true);
		timer_fire.set_on_timeout(
			[&]()
			{
				can_fire = true;
			});

		anim_idle_up.set_loop(true);
		anim_idle_up.set_interval(0.2);
		anim_idle_down.set_loop(true);
		anim_idle_down.set_interval(0.2);
		anim_idle_left.set_loop(true);
		anim_idle_left.set_interval(0.2);
		anim_idle_right.set_loop(true);
		anim_idle_right.set_interval(0.2);

		anim_fire_up.set_loop(true);
		anim_fire_up.set_interval(0.2);
		anim_fire_up.set_on_finished(
			[&]()
			{
				update_idle_animation();
			});
		
		anim_fire_down.set_loop(true);
		anim_fire_down.set_interval(0.2);
		anim_fire_down.set_on_finished(
			[&]()
			{
				update_idle_animation();
			});

		anim_fire_left.set_loop(true);
		anim_fire_left.set_interval(0.2);
		anim_fire_left.set_on_finished(
			[&]()
			{
				update_idle_animation();
			});

		anim_fire_right.set_loop(true);
		anim_fire_right.set_interval(0.2);
		anim_fire_right.set_on_finished(
			[&]()
			{
				update_idle_animation();
			});

	}

	~Tower() = default;

	void set_position(const Vector2& position)
	{
		this->position = position;
	}

	void set_idx_tile(const SDL_Point& idx)
	{
		idx_tile = idx;
	}

	const SDL_Point& get_idx_tile() const
	{
		return idx_tile;
	}

	TowerType get_tower_type() const
	{
		return tower_type;
	}

	const Vector2 get_size() const
	{
		return size;
	}

	const Vector2 get_position() const
	{
		return position;
	}

	void on_update(double delta)
	{
		timer_fire.on_update(delta);
		anim_current->on_update(delta);

		if (can_fire)
			on_fire();
		
	}

	void on_render(SDL_Renderer* renderer)
	{
		static SDL_Point point;

		point.x = (int)(position.x - size.x / 2);
		point.y = (int)(position.y - size.y / 2);

		anim_current->on_render(renderer, point);
	}

private:
	SDL_Point idx_tile = { -1, -1 };

protected:
	Vector2 size;	

	Animation anim_idle_up;
	Animation anim_idle_down;
	Animation anim_idle_left;
	Animation anim_idle_right;
	Animation anim_fire_up;
	Animation anim_fire_down;
	Animation anim_fire_left;
	Animation anim_fire_right;

	TowerType tower_type = TowerType:: Archer;

	double fire_speed = 0;
	BulletType bullet_type = BulletType:: Arrow;

private:
	Timer timer_fire;
	Vector2 position;
	bool can_fire = true;
	Facing facing = Facing:: Right;
	Animation* anim_current = &anim_idle_right;

private:
	void update_idle_animation()
	{
		switch (facing)
		{
		case Up:
			anim_current = &anim_idle_up;
			break;
		case Down:
			anim_current = &anim_idle_down;
			break;
		case Left:
			anim_current = &anim_idle_left;
			break;
		case Right:
			anim_current = &anim_idle_right;
			break;
		}
	}

	void update_fire_animation()
	{
		switch (facing)
		{
		case Up:
			anim_current = &anim_fire_up;
			break;
		case Down:
			anim_current = &anim_fire_down;
			break;
		case Left:
			anim_current = &anim_fire_left;
			break;
		case Right:
			anim_current = &anim_fire_right;
			break;
		}
	}

	Enemy* find_target_enemy()
	{
		double view_range = 0;
		Enemy* enemy_targe = nullptr;
		bool found = false;
		double best_process = 0;
		double best_hp = 0;

		static ConfigManager* instance = ConfigManager::GetInstance();

		switch (tower_type)
		{
		case Archer:
			view_range = instance->archer_template.view_range[instance->level_archer];
			break;
		case Axeman:
			view_range = instance->axeman_template.view_range[instance->level_axeman];
			break;
		case Gunner:
			view_range = instance->gunner_template.view_range[instance->level_gunner];
			break;
		}

		const ConfigManager::AimMode aim = instance->aim_mode;
		EnemyManager::EnemyList& enemy_list = EnemyManager:: GetInstance()->get_enemy_list();

		for (Enemy* enemy : enemy_list)
		{
			if (enemy->can_remove())
				continue;
			if ((enemy->get_position() - position).length() > view_range * SIZE_TILE)
				continue;

			const double progress = enemy->get_route_process();
			const double hp = enemy->get_hp();
			bool better = !found;
			if (!better && aim == ConfigManager::AimMode::Last)
				better = progress < best_process;
			else if (!better && aim == ConfigManager::AimMode::Strong)
				better = hp > best_hp || (hp == best_hp && progress > best_process);
			else if (!better)
				better = progress > best_process;

			if (!better)
				continue;

			found = true;
			enemy_targe = enemy;
			best_process = progress;
			best_hp = hp;
		}

		return enemy_targe;
	}

	void on_fire()
	{
		Enemy* target_enemy = find_target_enemy();

		if (!target_enemy)
			return;

		can_fire = false;

		static ConfigManager* instance = ConfigManager:: GetInstance();
		static const ResourcesManager:: SoundPool sound_pool = ResourcesManager:: GetInstance()->get_sound_pool();

		double interval = 0, damage = 0;
		switch (tower_type)
		{
		case Archer:
			interval = instance->archer_template.interval[instance->level_archer];
			damage = instance->archer_template.damage[instance->level_archer];
			switch (rand() % 2)
			{
			case 0:
				Mix_PlayChannel(-1, sound_pool.find(ResID:: Sound_ArrowFire_1)->second, 0);
			case 1:
				Mix_PlayChannel(-1, sound_pool.find(ResID:: Sound_ArrowFire_2)->second, 0); 
			}
			break;
		case Axeman:
			interval = instance->axeman_template.interval[instance->level_axeman];
			damage = instance->axeman_template.damage[instance->level_axeman];
			Mix_PlayChannel(-1, sound_pool.find(ResID::Sound_AxeFire)->second, 0);
			break;
		case Gunner:
			interval = instance->gunner_template.interval[instance->level_gunner];
			damage = instance->gunner_template.damage[instance->level_gunner];
			Mix_PlayChannel(-1, sound_pool.find(ResID::Sound_ShellFire)->second, 0);
			break;
		}

		timer_fire.set_wait_time(interval);
		timer_fire.restart();

		Vector2 direction = target_enemy->get_position() - position;
		BulletManager:: GetInstance()->fire_bullet(bullet_type, position, direction.normalize() * fire_speed * SIZE_TILE, damage);

		bool is_show_x_anim = abs(direction.x) >= abs(direction.y);
		if(is_show_x_anim)
			facing = direction.x > 0 ? Facing:: Right : Facing:: Left;
		else
			facing = direction.y > 0 ? Facing:: Down : Facing:: Up;

		update_fire_animation();
		anim_current->resst();

	}

	

};

#endif// !_TOWER_H_
