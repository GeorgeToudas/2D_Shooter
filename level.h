#pragma once
#include "gameobject.h"
#include "sgg/graphics.h"
#include <list>
#include "box.h"
#include "enemies.h"
#include "bullet.h"
#include <vector>

class Level : public GameObject {

	graphics::Brush m_brush_background;

	std::vector<GameObject*> m_static_objects; //domh gia ta statika antikeimena
	std::list<GameObject*> m_dynamic_objects; //domh gia ta dynamika antikeimena

	std::vector<Box> m_blocks; //ta textures pou 8a fortw8ei
	std::vector<std::string> m_block_names; //ta onomata twn textures pou 8a fortw8ei
	const float m_block_size = 50.0f;
	const float m_block_width = 100.0f;
	const float m_block_height = 50.0f;
	graphics::Brush m_block_brush;
	graphics::Brush m_block_brush_debug;

	std::vector<Bullet*> m_bullets; // apothikeuei bullets
	std::vector<Enemy*> m_enemies; // apothikeuei enemies



	float m_center_x = 5.0f;
	float m_center_y = 5.0f;

	void drawBlock(int i);


public:
	void update(float dt) override; //eneimerwnei to state tou level kai na kalei tis update oswn dynamikwn antikeimenwn uparxoun
	void init() override; //fortwwnei kai xtizei to perivalon ths pistas
	void draw() override; //sxediazei ta panta

	std::vector<Enemy*>& getEnemies() { return m_enemies; } 
	Level(const std::string& name = "level0");
	~Level();
};