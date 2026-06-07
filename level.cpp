#include "level.h"
#include "gamestate.h"
#include "enemies.h"
#include "player.h"
#include "box.h"
#include <iostream>	
#include "util.h"



void Level::update(float dt)
{
	if (m_state->getPlayer()->isActive()) {
		
		float player_pos_x = m_state->getPlayer()->getPosX();
		float player_pos_y = m_state->getPlayer()->getPosY();

		// gia ton x aksona - oria paikth
		if (player_pos_x < 0) {
			m_state->getPlayer()->setPosX(0); 
		}
		if (player_pos_x > m_state->getCanvasWidth()) {
			m_state->getPlayer()->setPosX(m_state->getCanvasWidth());
		}

		// gia ton y aksona - oria paikth
		if (player_pos_y < 0) {
			m_state->getPlayer()->setPosY(0);  
		}
		if (player_pos_y > m_state->getCanvasHeight()) {
			m_state->getPlayer()->setPosY(m_state->getCanvasHeight());
		}

		
		m_state->getPlayer()->update(dt,m_enemies,m_blocks);

		
		m_state->getPlayer()->checkCollisions(m_enemies);
	}
	if (m_state->getPlayer()->isActive()) {
		m_state->getPlayer()->update(dt, m_enemies,m_blocks);
	}

	for (auto p_gob : m_dynamic_objects) {
		if (p_gob) p_gob->update(dt);
	}
	// Update bullets
	for (auto& bullet : m_bullets) {
		if (bullet && bullet->isActive()) {
			bullet->update(dt);
		}
	}
	// Update enemies
	for (auto& enemy : m_enemies) {
		if (enemy && enemy->isActive()) {
			enemy->update(dt);
		}
	}
	// Remove inactive bullets
	m_bullets.erase(std::remove_if(m_bullets.begin(), m_bullets.end(),
		[](Bullet* bullet) { return !bullet->isActive(); }),
		m_bullets.end());

	// Remove inactive enemies
	m_enemies.erase(std::remove_if(m_enemies.begin(), m_enemies.end(),
		[](Enemy* enemy) { return !enemy->isActive(); }),
		m_enemies.end());
	GameObject::update(dt);
	
}


void Level::init()
{
	m_brush_background.outline_opacity = 0.0f;
	m_brush_background.texture = m_state->getFullAssetPath("back.png");


	Enemy* grunt = new Enemy("Grunt", 1500.0f, 780.0f, 70.0f, 70.0f, m_state->getFullAssetPath("grunt_idle.png"));
	grunt->init();
	m_enemies.push_back(grunt);

	Enemy* grunt2 = new Enemy("Grunt", 1260.0f, 870.0f, 70.0f, 70.0f, m_state->getFullAssetPath("grunt_idle.png"));
	grunt2->init();
	m_enemies.push_back(grunt2);

	Enemy* grunt3 = new Enemy("Grunt", 430.0f, 730.0f, 70.0f, 70.0f, m_state->getFullAssetPath("grunt_idle.png"));
	grunt3->init();
	m_enemies.push_back(grunt3);

	Enemy* grunt4 = new Enemy("Grunt", 110.0f, 860.0f, 70.0f, 70.0f, m_state->getFullAssetPath("grunt_idle.png"));
	grunt4->init();
	m_enemies.push_back(grunt4);

	Enemy* grunt5 = new Enemy("Grunt", 680.0f, 640.0f, 70.0f, 70.0f, m_state->getFullAssetPath("grunt_idle.png"));
	grunt5->init();
	m_enemies.push_back(grunt5);

	Enemy* grunt6 = new Enemy("Grunt", 1800.0f, 985.0f, 70.0f, 70.0f, m_state->getFullAssetPath("grunt_idle.png"));
	grunt6->init();
	m_enemies.push_back(grunt6);


	for (auto p_gob : m_static_objects) {
		if (p_gob) p_gob->init();
	}
	for (auto p_gob : m_dynamic_objects) {
		if (p_gob) p_gob->init();
	}

	float w = m_state->getCanvasWidth();
	float h = m_state->getCanvasHeight();

	float y = 930;
	float x = 1260.0f;
	m_block_brush.fill_opacity = 1.0f;
	m_block_brush.outline_opacity = 0.0f;
	m_block_brush.texture = m_state->getFullAssetPath("block.png");

	m_block_brush_debug.fill_opacity = 0.1f;
	SETCOLOR(m_block_brush_debug.fill_color, 0.2f, 1.0f, 0.1f);
	SETCOLOR(m_block_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);

	m_blocks.push_back(Box(1260.0f, 930.0f, 2*m_block_width, m_block_height));
	m_blocks.push_back(Box(1500.0f, 830.0f, m_block_width, m_block_height));
	m_blocks.push_back(Box(430.0f, 780.0f, 2*m_block_width, m_block_height));
	m_blocks.push_back(Box(110.0f, 910.0f, 3*m_block_width, m_block_height));
	m_blocks.push_back(Box(680.0f, 700.0f, 3*m_block_width, m_block_height));
}
void Level::draw() {
	float w = m_state->getCanvasWidth();
	float h = m_state->getCanvasHeight();

	graphics::drawRect(w / 2.0f, h / 2.0f, w, h, m_brush_background);

	float offset_x = m_state->m_global_offset_x + w / 2.0f;
	float offset_y = m_state->m_global_offset_y + h / 2.0f;

	float floor_y_position = h - 25.0f; // 50px apo to katw meros ths o8onhs
	graphics::Brush floor_brush;
	floor_brush.fill_opacity = 1.0f;  // to dapedo einai adiafanes
	floor_brush.outline_opacity = 0.0f;
	floor_brush.texture = m_state->getFullAssetPath("block.png");  // texture
	float texture_width = 50.0f;
	float texture_height = 100.0f;
	for (float x = 0.0f; x < w; x += texture_width) {
		graphics::drawRect(x + texture_width / 2.0f, floor_y_position, texture_width, texture_height, floor_brush);
	}

	//std::cout << "[DEBUG] Drawing dynamic objects: " << m_dynamic_objects.size() << " objects\n";

	for (auto p_gob : m_dynamic_objects) {
		if (p_gob) {
			//std::cout << "[DEBUG] Drawing object of type: " << typeid(*p_gob).name() << "\n";
			p_gob->draw();
		}
	}

	for (int i = 0; i < m_blocks.size(); i++) { drawBlock(i); }

	// sxediash paixth
	if (m_state->getPlayer()->isActive()) {
		m_state->getPlayer()->draw();
	}
	// Draw bullets
	for (const auto& bullet : m_bullets) {
		if (bullet && bullet->isActive()) {
			bullet->draw();
		}
	}

	// Draw enemies
	for (const auto& enemy : m_enemies) {
		if (enemy && enemy->isActive()) {
			enemy->draw();
		}
	}


}

void Level::drawBlock(int i)
{
	Box& box = m_blocks[i];
	float x = box.m_pos_x;
	float y = box.m_pos_y;
	float w = box.m_width;
	float h = box.m_height;

	graphics::drawRect(x, y, w ,h, m_block_brush);

	if (m_state->m_debugging)
		graphics::drawRect(x, y, w, h, m_block_brush_debug);
}


Level::Level(const std::string& name)
	:GameObject(name)
{

	m_block_brush.fill_opacity = 1.0f;
	m_block_brush.outline_opacity = 0.0f;
	m_block_brush.texture = m_state->getFullAssetPath("block.png");

}

Level::~Level()
{
	for (auto p_gob : m_static_objects) {
		if (p_gob) delete p_gob;
	}
	for (auto p_gob : m_dynamic_objects) {
		if (p_gob) delete p_gob;
	}
}
