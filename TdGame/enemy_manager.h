#ifndef _ENEMY_MANAGER_H
#define _ENEMY_MANAGER_H

#include"manager.h"
#include"enemy.h"
#include"config_manager.h"
#include"home_manager.h"
#include"slime_enemy.h"
#include"cluster_slime_enemy.h"
#include"rush_slime_enemy.h"
#include"king_slime_enemy.h"
#include"bulwark_slime_enemy.h"
#include"skeleton_enemy.h"
#include"regen_skeleton_enemy.h"
#include"iron_skeleton_enemy.h"
#include"goblin_enemy.h"
#include"enrage_goblin_enemy.h"
#include"shade_goblin_enemy.h"
#include"goblin_priest_enemy.h"
#include"dark_priest_enemy.h"
#include"bullet_manager.h"
#include"coin_manager.h"

#include<vector>
#include<SDL.h>

class EnemyManager : public Manager<EnemyManager>
{
	friend class Manager<EnemyManager>;

public:
	typedef std::vector<Enemy*> EnemyList;

public:
	void on_update(double delta)
	{	
		for(Enemy* enemy : enemy_list)
			enemy->on_update(delta);

		process_home_collision();
		process_bullet_collision();
		release_splits();

		remove_invalid_enemy();
	}

	void on_render(SDL_Renderer* renderer)
	{
		for (Enemy* enemy : enemy_list)
			enemy->on_render(renderer);
	}

	void spawn_enemy(EnemyType type, int idx_spawn_point)
	{
		static Vector2 position;
		static const SDL_Rect& rect_tile_map = ConfigManager:: GetInstance()->rect_tile_map;
		static const Map::SpawnerRouteMap& spawner_route_pool 
			= ConfigManager:: GetInstance()->map.get_idx_spawner_pool();

		const auto& itor = spawner_route_pool.find(idx_spawn_point);
		if(itor == spawner_route_pool.end())
			return;

		Enemy* enemy = create_enemy(type);
		if (!enemy)
			return;

		const Route::IdxList& idx_list = itor->second.get_idx_list();
		position.x = rect_tile_map.x + idx_list[0].x * SIZE_TILE + SIZE_TILE / 2;
		position.y = rect_tile_map.y + idx_list[0].y * SIZE_TILE + SIZE_TILE / 2;

		enemy->set_position(position);
		enemy->set_route(&itor->second);

		enemy_list.push_back(enemy);
	}

	bool check_cleared()
	{
		return enemy_list.empty();
	}

	EnemyList& get_enemy_list() 
	{
		return enemy_list;
	}

protected:
	EnemyManager() = default;

	~EnemyManager()
	{
		for(Enemy* enemy : enemy_list)
			delete enemy;
	}

private:
	EnemyList enemy_list;

private:
	Enemy* create_enemy(EnemyType type)
	{
		Enemy* enemy = nullptr;

		switch (type)
		{
		case EnemyType::Slime:
			enemy = new SlimeEnemy();
			break;
		case EnemyType::ClusterSlime:
			enemy = new ClusterSlimeEnemy();
			break;
		case EnemyType::RushSlime:
			enemy = new RushSlimeEnemy();
			break;
		case EnemyType::KingSlime:
			enemy = new KingSlimeEnemy();
			break;
		case EnemyType::BulwarkSlime:
			enemy = new BulwarkSlimeEnemy();
			break;
		case EnemyType::Skeleton:
			enemy = new SkeletonEnemy();
			break;
		case EnemyType::RegenSkeleton:
			enemy = new RegenSkeletonEnemy();
			break;
		case EnemyType::IronSkeleton:
			enemy = new IronSkeletonEnemy();
			break;
		case EnemyType::Goblin:
			enemy = new GoblinEnemy();
			break;
		case EnemyType::EnrageGoblin:
			enemy = new EnrageGoblinEnemy();
			break;
		case EnemyType::ShadeGoblin:
			enemy = new ShadeGoblinEnemy();
			break;
		case EnemyType::GoblinPriest:
			enemy = new GoblinPriestEnemy();
			break;
		case EnemyType::DarkPriest:
			enemy = new DarkPriestEnemy();
			break;
		default:
			enemy = new SlimeEnemy();
			break;
		}

		enemy->set_on_skill_released(
		[&](Enemy* enemy_src)
		{
			double recover_raduis = enemy_src->get_recover_radius();
			if(recover_raduis < 0)
				return;

			const Vector2 pos_src = enemy_src->get_position();
			for (Enemy* enemy_dst : enemy_list)
			{
				const Vector2 pos_dst = enemy_dst->get_position();
				double distance = (pos_dst - pos_src).length();
				if(distance <= recover_raduis)
					enemy_dst->increase_hp(enemy_src->get_recover_inensity());
			}
		});

		return enemy;
	}

	void release_splits()
	{
		std::vector<Enemy*> parents;
		for (Enemy* enemy : enemy_list)
		{
			if (enemy->was_killed() && enemy->split_count() > 0)
				parents.push_back(enemy);
		}

		for (Enemy* parent : parents)
		{
			const Route* route = parent->get_route();
			if (!route || route->get_idx_list().empty())
				continue;

			int idx = parent->get_idx_target();
			const int last = (int)route->get_idx_list().size() - 1;
			if (idx < 0)
				idx = 0;
			if (idx > last)
				idx = last;

			const Vector2 pos = parent->get_position();
			const int count = parent->split_count();
			for (int i = 0; i < count; i++)
			{
				Enemy* child = create_enemy(EnemyType::Slime);
				if (!child)
					continue;

				const double side = (i % 2 == 0) ? -12.0 : 12.0;
				const double lift = (i % 2 == 0) ? 8.0 : -8.0;
				child->resume_route(route, idx, pos + Vector2(side, lift));
				enemy_list.push_back(child);
			}
		}
	}

	void process_home_collision()
	{
		static const SDL_Point& idx_home = ConfigManager:: GetInstance()->map.get_idx_home();
		static const SDL_Rect& rect_tile_map = ConfigManager:: GetInstance()->rect_tile_map;
		static const Vector2 position_home_tile=
		{
			(double)rect_tile_map.x + idx_home.x * SIZE_TILE,
			(double)rect_tile_map.y + idx_home.y * SIZE_TILE,
		};

		for (Enemy* enemy : enemy_list)
		{
			if(enemy->can_remove()) continue;

			const Vector2& position = enemy->get_position();

			if (position.x >= position_home_tile.x
				&& position.y >= position_home_tile.y
				&& position.x <= position_home_tile.x + SIZE_TILE
				&& position.y <= position_home_tile.y + SIZE_TILE)
			{
				enemy->make_invalid();

				HomeManager:: GetInstance()->decrease_hp(enemy->get_damage());
			}
		}
	}

	void process_bullet_collision()
	{
		static BulletManager:: BulletList& bullet_liet = BulletManager:: GetInstance()->get_bullet_list();

		for (Enemy* enemy : enemy_list)
		{
			if(enemy->can_remove())
				continue;

			const Vector2& size_enemy = enemy->get_size();
			const Vector2& pos_enemy = enemy->get_position();

			for (Bullet* bullet : bullet_liet)
			{
				if(!bullet->can_collide())
					continue;

				const Vector2& pos_bullet = bullet->get_position();

				if (pos_bullet.x >= pos_enemy.x - size_enemy.x / 2
					&& pos_bullet.y >= pos_enemy.y - size_enemy.y / 2
					&& pos_bullet.x <= pos_enemy.x + size_enemy.x / 2
					&& pos_bullet.y <= pos_enemy.y + size_enemy.y / 2)
				{
					double damage = bullet->get_damage();
					double damage_range = bullet->get_damage_range();
					if (damage_range < 0)
					{
						enemy->decrease_hp(damage);
						if (enemy->can_remove())
							try_spawn_coin_prop(pos_enemy, enemy->get_reward_ratio());
					}
					else
					{
						for (Enemy* target_enemy : enemy_list)
						{
							const Vector2& pos_target_enemy = target_enemy->get_position();
							if ((pos_target_enemy - pos_enemy).length() <= damage_range)
							{
								target_enemy->decrease_hp(damage);
								if(enemy->can_remove())
									try_spawn_coin_prop(pos_target_enemy, target_enemy->get_reward_ratio());
							}
						}
					}

					bullet->on_collide(enemy);
				}
			}
		}
	}

	void remove_invalid_enemy()
	{
		enemy_list.erase(std::remove_if(enemy_list.begin(), enemy_list.end(), 
			[](const Enemy* enemy)
			{
				bool is_deletable = enemy->can_remove();
				if(is_deletable) 
					delete enemy;
				
				return is_deletable;
			}), enemy_list.end());
	}
	
	void try_spawn_coin_prop(const Vector2& position, double ratio)
	{
		static CoinManager* instance = CoinManager:: GetInstance();

		if ((double)(rand() % 100) / 100 <= ratio)
			instance->spawn_coin_prop(position);
	}
};

#endif// !_ENEMY_MANAGER_H
