#pragma once
#include "gameobject.h"
#include "box.h"
#include <sgg/graphics.h>
#include "bullet.h"
#include "gamestate.h"
#include <iostream>
#include "enemies.h"

Bullet::Bullet(float startX, float startY, float velocityX, float velocityY, const std::string& texture, GameState* state)
    : x(startX), y(startY), velocity_x(velocityX), velocity_y(velocityY),
    width(20.0f), height(20.0f), active(true), texture_path(texture), m_state(state),
    collision_box(startX, startY, 70.0f, 70.0f) {
}

void Bullet::init() {
    current_frame = 0;
    frame_timer = 0.0f;
    active = true;
    width = 20.0f;
    height = 20.0f;
    
    collision_box = Box(x, y, width, height);

    graphics::playSound(m_state->getFullAssetPath("pew.mp3"), 0.5f, false); 
}


void Bullet::update(float dt) {

    if (!active) return;

    x += velocity_x * dt;
    y += velocity_y * dt;
 
    //std::cout << "Bullet position after update: (" << x << ", " << y << ")\n";
   
    collision_box.m_pos_x = x;
    collision_box.m_pos_y = y;
   
    //Debugging
        std::cout << "Bullet Collision Box: "
        << "X: " << collision_box.m_pos_x
        << ", Y: " << collision_box.m_pos_y
        << ", Width: " << collision_box.m_width
        << ", Height: " << collision_box.m_height << std::endl;
   
    // Deactivate the bullet if it moves off-screen
    if (x < 0 || x > m_state->getCanvasWidth() || y < 0 || y >  m_state->getCanvasHeight()) {
        active = false;
    }
}

void Bullet::draw() {

    // Print the position of the collision box 
    std::cout << "Drawing Bullet at position (" << x << ", " << y << ")\n";
    std::cout << "Bullet Collision Box: "
        << "X: " << collision_box.m_pos_x
        << ", Y: " << collision_box.m_pos_y
        << ", Width: " << collision_box.m_width
        << ", Height: " << collision_box.m_height << std::endl;


    if (!active) return;
    //std::cout << "Drawing bullet at position (" << x << ", " << y << ")\n";
    graphics::Brush brush;
    brush.texture = m_state->getFullAssetPath(texture_path); 
    brush.fill_opacity = 1.0f;
    brush.outline_opacity = 0.0f;
    //std::cout << "Bullet texture: " << brush.texture << std::endl;
    graphics::drawRect(x, y, width, height, brush);
}
void Bullet::setActive(bool active) {
    m_active = active;
}

bool Bullet::isActive() const {
    return active;
}

Box Bullet::getCollisionBox() const {
    return Box(x, y, width, height);
}