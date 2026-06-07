#include "player.h"
#include <sgg/graphics.h>
#include "gamestate.h"
#include <iostream>
#include "bullet.h"
#include <conio.h>
const float Player_Width = 90.0f;  
const float Player_Height = 90.0f;
const float Jump_Velocity = -500.0f; 
const float gravity = 800.0f;
const float BULLET_COOLDOWN = 0.3f;
int b_count;
const int max_bullets = 30; // Maximum bullets

void Player::update(float dt, const std::vector<Enemy*>& enemies, const std::vector<Box>& blocks)
{
	float delta_time = dt / 1000.0f;

	const float velocity = 100.f;
	bool is_moving = false;
	bool is_moving_back = false;
	bool facing = true;
	
	if (graphics::getKeyState(graphics::SCANCODE_A)) {
		m_pos_x -= delta_time * velocity;
		is_moving_back = true;
		facing = false;
		if (graphics::getKeyState(graphics::SCANCODE_LSHIFT)) {
			m_pos_x -= delta_time * velocity * 1.5f;
		}
	}
	
	if (graphics::getKeyState(graphics::SCANCODE_D)) {
		m_pos_x += delta_time * velocity;
		is_moving = true;
		if (graphics::getKeyState(graphics::SCANCODE_LSHIFT)) {
			m_pos_x += delta_time * velocity * 1.5f;
		}
	}
	
	//std::cout << "m_pos_y (before floor check): " << m_pos_y << std::endl; // Debugging line
	
	// Update animation if the player is moving
	if (is_moving) {
		m_frame_timer += delta_time;
		if (m_frame_timer >= m_frame_time) {
			m_frame_timer -= m_frame_time;
			m_current_frame = (m_current_frame + 1) % 10;
		}
	}
	else if(is_moving_back) {
		m_frame_timer_back += delta_time;
		if (m_frame_timer_back >= m_frame_time_back) {
			m_frame_timer_back -= m_frame_time_back;
			m_current_frame_back = (m_current_frame_back + 1) % 10;
		}
	}
	else {
		m_current_frame = 0; 
		m_current_frame_back = 0;
	}
	float floor_y = m_state->getCanvasHeight() - 50.0f;// Floor Y position
	if (m_pos_y + Player_Height / 2.0f > floor_y) {
		m_pos_y = floor_y - Player_Height / 2.0f; 
		m_velocity_y = 0.0f; 
		m_isGrounded = true; 
	}
	
	// Jump logic
	if (graphics::getKeyState(graphics::SCANCODE_W) && m_isGrounded ) {
		m_velocity_y = Jump_Velocity; 
		m_isGrounded = false;
	}
	
	// only when not grounded
	if (!m_isGrounded) {
		m_velocity_y += gravity * delta_time; 
	}
	
	
	// Ensure player does not fall below the floor
	if (m_pos_y + Player_Height / 2.0f > floor_y) {
		m_pos_y = floor_y - Player_Height / 2.0f; 
		m_velocity_y = 0.0f;
		m_isGrounded = true;
	}
	
	static float bullet_cooldown_timer = 0.0f;
	bullet_cooldown_timer -= delta_time;
	
	// Shooting logic
	if(facing){
		if (graphics::getKeyState(graphics::SCANCODE_SPACE) && bullet_cooldown_timer <= 0.0f && m_state->getBulletCount() > 0) {
			float bullet_start_x = m_pos_x + Player_Width / 2.0f;  // Spawning in front of the player
			float bullet_start_y = m_pos_y;

			// Adjust bullet velocity based on movement direction (left or right)
			float bullet_velocity_x = 500.0f;
			float bullet_velocity_y = 0.0f;

			// Create and initialize a new bullet
			Bullet new_bullet(bullet_start_x, bullet_start_y, bullet_velocity_x, bullet_velocity_y, "b0.png", m_state);
			new_bullet.init();
			bullets.push_back(new_bullet);

			// Debugging 
			std::cout << "Bullet created at position (" << bullet_start_x << ", " << bullet_start_y << ")\n";
			bullet_cooldown_timer = BULLET_COOLDOWN;
			m_state->setBulletCount(m_state->getBulletCount() - 1);
			b_count = m_state->getBulletCount();
			std::cout << "Bullet count: " << m_state->getBulletCount() << "\n";
		}
	}else {
		if (graphics::getKeyState(graphics::SCANCODE_SPACE) && bullet_cooldown_timer <= 0.0f && m_state->getBulletCount() > 0) {
			float bullet_start_x_b = m_pos_x - Player_Width / 2.0f;  // Spawning in front of the player
			float bullet_start_y_b = m_pos_y;

			// Adjust bullet velocity based on movement direction (left or right)
			float bullet_velocity_x_b = -500.0f;
			float bullet_velocity_y_b = 0.0f;

			// Create and initialize a new bullet
			Bullet new_bullet(bullet_start_x_b, bullet_start_y_b, bullet_velocity_x_b, bullet_velocity_y_b, "b0.png", m_state);
			new_bullet.init();
			bullets.push_back(new_bullet);

			// Debugging 
			std::cout << "Bullet created at position (" << bullet_start_x_b << ", " << bullet_start_y_b << ")\n";
			bullet_cooldown_timer = BULLET_COOLDOWN;
			m_state->setBulletCount(m_state->getBulletCount() - 1);
			b_count = m_state->getBulletCount();
			std::cout << "Bullet count: " << m_state->getBulletCount() << "\n";
		}
	}

	// Update bullets
	for (auto& bullet : bullets) {
		bullet.update(delta_time); // Update bullet position

	}
	checkCollisions(enemies);

	// Remove inactive bullets
	bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
		[](Bullet& b) { return !b.isActive(); }), bullets.end());

	m_pos_y += m_velocity_y * delta_time;

	Box player_box = getCollisionBox();
	m_isGrounded = false;
	for (const auto& block : blocks) {
		if (player_box.intersect(block)) {
			// Ypologise overlap stous X and Y aksones
			float overlapX = std::min(player_box.m_pos_x + player_box.m_width, block.m_pos_x + block.m_width) - std::max(player_box.m_pos_x, block.m_pos_x);
			float overlapY = std::min(player_box.m_pos_y + player_box.m_height, block.m_pos_y + block.m_height) - std::max(player_box.m_pos_y, block.m_pos_y);

			if (overlapX < overlapY) {
				// Horizontal collision
				if (player_box.m_pos_x < block.m_pos_x) {
					m_pos_x = block.m_pos_x - Player_Width / 2.0f;
				}
				else {
					m_pos_x = block.m_pos_x + block.m_width + Player_Width / 2.0f;
				}
			}
			else {
				// Vertical collision
				if(player_box.m_pos_y + Player_Height / 2.0f <= block.m_pos_y) {
					// Player is colliding from above (standing on the block)
					m_pos_y = block.m_pos_y - Player_Height / 4.0f;
					m_velocity_y = 0.0f; // no more falling
					m_isGrounded = true; // Player is now grounded
				}
			}
		}
	}

	GameObject::update(dt);

}

void Player::init()
{
	if (m_state == nullptr) {
		m_state = GameState::getInstance(); // m_state is initialized
	}
	m_pos_x = 400.0f;
	m_pos_y = m_state->getCanvasHeight() - 50.0f; // Position on the floor (50px above the bottom)

	m_velocity_y = 0.0f;
	m_isGrounded = true;

	m_state->m_global_offset_x = m_state->getCanvasWidth() / 2.0f - m_pos_x;
	m_state->m_global_offset_y = m_state->getCanvasHeight() / 2.0f - m_pos_y;

	m_brush_player.fill_opacity = 1.0f;
	m_brush_player.outline_opacity = 0.0f;
	m_brush_player.texture = m_state -> getFullAssetPath("john_hagging.png");

	b_count = max_bullets;  // Set the bullet count to max_bullets
	m_state->setBulletCount(b_count);

}
void Player::draw()
{
	float player_x = m_pos_x;
	float player_y = m_pos_y;

	std::string texture_to_draw;

	if (graphics::getKeyState(graphics::SCANCODE_A)) {
		texture_to_draw = m_state->getFullAssetPath(frame_textures_back[m_current_frame_back]);
	}
	else {
		texture_to_draw = m_state->getFullAssetPath(frame_textures[m_current_frame]);
	}

	graphics::Brush brush;
	brush.fill_opacity = 1.0f;
	brush.outline_opacity = 0.0f;
	brush.texture = texture_to_draw;

	for (auto& bullet : bullets) {
		bullet.draw();  // Draw each bullet on the screen
	}

	// Draw player
	graphics::drawRect(player_x, player_y, Player_Width, Player_Height, brush);

}

Box Player::getCollisionBox() const {
	return Box(m_pos_x - Player_Width / 2.0f, m_pos_y - Player_Height / 2.0f, Player_Width, Player_Height);
}

void Player::checkCollisions(const std::vector<Enemy*>& enemies) {
	
	for (size_t i = 0; i < bullets.size(); ++i) {
		std::cout << "Bullet " << i << " active: " << bullets[i].isActive()<<"\n";
	}
	for (auto& enemy : enemies) {
		if (enemy && enemy->isActive()) {
			for (auto& bullet : bullets) {
				// Check collision between each bullet and each enemy
				if (check_collision(bullet.getCollisionBox(), enemy->getCollisionBox())) {
					// Handle collision (destroy bullet, damage enemy, etc.)
					//bullet.velocity_x = 0.0f;
					//delete &bullet;
					//bullet.setActive(false);  // Deactivate bullet
					enemy->setActive(false);      // Damage enemy
					std::cout << "Bullet hit enemy!" << std::endl;
					break; // Bullet can only hit one enemy at a time
				}
			}
		}
	}
	
}

bool Player::check_collision(const Box& box1, const Box& box2) {
	return box1.intersect(box2);
}
