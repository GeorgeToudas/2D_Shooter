#pragma once
#include <string>
#include <sgg/graphics.h>
#include "bullet.h"
#include <vector>
#include "pickup.h"
#include "enemies.h"

class GameState {

	std::string m_asset_path = "assets\\";

	float m_canvas_width = 1920.0f;
	float m_canvas_height = 1080.0f;


	static GameState* m_unique_instance;

	GameState();

	class Player* m_player = 0;
	class Level* m_current_level = 0;

	int count;
	std::vector<Pickup*> m_pickups;

public:
	int b_count;
	float m_global_offset_x = 0.0f;
	float m_global_offset_y = 0.0f;
	bool m_debugging = false;

	void init();
	void draw();
	void update(float dt);

	void initPickups(); // arxikopoiei ta pickups
	void updatePickups(float dt); // kanei update ta pickup 
	void drawPickups(); // zwgrafizei ta pickups

	static GameState* getInstance();
	~GameState();

	int getCanvasWidth() {
		return static_cast<int>(m_canvas_width);
	}

	int getCanvasHeight() {
		return static_cast<int>(m_canvas_height);
	}

	void setBulletCount(int count) { b_count = count; }
	int getBulletCount() const { return b_count; }
	
	std::string getAssetDir();
	std::string getFullAssetPath(const std::string& asset);

	class Player* getPlayer() {
		return m_player;
	}

	
};
