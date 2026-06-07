#pragma once
#include "gameobject.h"
#include "box.h"
#include "bullet.h"
#include <vector>
#include <sgg/graphics.h>

class Player : public GameObject, public Box {
	graphics::Brush m_brush_player;

public:
	Player(std::string name) : GameObject(name){}  
	GameState* m_state;

	void update(float dt, const std::vector<Enemy*>& enemies, const std::vector<Box>& blocks);
	void init() override;
	void draw() override;
	void checkCollisions(const std::vector<Enemy*>& enemies);
	bool check_collision(const Box& box1,const Box& box2);
	Box getCollisionBox() const;
	float getPosX() const { return m_pos_x; }
	float getPosY() const { return m_pos_y; }
	void setPosX(float x) { m_pos_x = x; }
	void setPosY(float y) { m_pos_y = y; }
	

protected:
	void debugDraw();

private:
	float m_velocity_y;
	std::vector<Bullet> bullets;
	bool m_isGrounded;
	std::vector<std::string> frame_textures = {
	"tile000.png", "tile001.png", "tile002.png", "tile003.png", "tile004.png", "tile005.png", "tile006.png", "tile007.png", "tile008.png", "tile009.png" };
	std::vector<std::string> frame_textures_back = {
	"tile000b.png", "tile001b.png", "tile002b.png", "tile003b.png", "tile004b.png", "tile005b.png", "tile006b.png", "tile007b.png", "tile008b.png", "tile009b.png" };
	int m_current_frame = 0; // trexon frame tou sprite sheet
	float m_frame_time = 0.1f; // xronos ana frame
	float m_frame_timer = 0.0f; // xronos metaksei frames
	float m_sprite_width = 90.0f;// platos enos frame
	int m_current_frame_back = 0; // trexon frame tou sprite sheet
	float m_frame_time_back = 0.1f; // xronos ana frame
	float m_frame_timer_back = 0.0f; // xronos metaksei frames
	float m_sprite_width_back = 90.0f;// platos enos frame
	
};