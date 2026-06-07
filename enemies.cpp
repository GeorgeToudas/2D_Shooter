#include "enemies.h"
#include "player.h"
#include "gamestate.h"
#include <cmath>
#include <iostream>


void Enemy::init() {

    Box(m_pos_x, m_pos_y, 70.0f, 70.0f);

    enemy_brush.outline_opacity = 0.0f;
    enemy_brush_debug.fill_opacity = 0.1f;

    enemy_brush_debug.fill_color[0] = 1.0f;
    enemy_brush_debug.fill_color[1] = 0.1f;
    enemy_brush_debug.fill_color[2] = 0.1f;

    //std::cout << "[DEBUG] Enemy initialized at (" << m_pos_x << ", " << m_pos_y << ")\n";
}


void Enemy::update(float dt) {
    float delta_time = dt / 1000.0f;
    float player_x = m_state->getPlayer()->getPosX();
    float player_y = m_state->getPlayer()->getPosY();

    //std::cout << "[DEBUG] Enemy position before update: (" << m_pos_x << ", " << m_pos_y << ")\n";

    followPlayer(player_x, player_y, delta_time);
    GameObject::update(dt);

    //std::cout << "[DEBUG] Enemy position after update: (" << m_pos_x << ", " << m_pos_y << ")\n";

}

void Enemy::followPlayer(float player_x, float player_y, float dt) {
   
    float dx = player_x - m_pos_x; // diafora ston x aksona

    if (std::abs(dx) > 0.1f) { 
        m_pos_x += speed * (dx > 0 ? 1 : -1) * dt; 
    }
}

void Enemy::draw() {
    float x = 600.0f;
    float y = 985.0f;
    Box enemyBox = getCollisionBox();
    std::cout << "Drawing Enemy Collision Box: "
        << "X: " << enemyBox.m_pos_x
        << ", Y: " << enemyBox.m_pos_y
        << ", Width: " << enemyBox.m_width
        << ", Height: " << enemyBox.m_height << std::endl;

    if (m_pos_x > 0 && m_pos_x < m_state->getCanvasWidth() &&
        m_pos_y > 0 && m_pos_y < m_state->getCanvasHeight()) {
        graphics::drawRect(m_pos_x, m_pos_y, width, height, enemy_brush);
    }
    else {
        std::cout << "[DEBUG] Enemy is out of screen bounds\n";
    }

}
Box Enemy::getCollisionBox() const {
    return Box(m_pos_x, m_pos_y, width, height);
}

void Enemy::setActive(bool active) {
    m_active = active;
}

bool Enemy::isActive() const {
    return m_active;
}

