#pragma once
#include "gameobject.h"
#include "box.h"
#include <sgg/graphics.h>

class Enemy : public GameObject, public Box {
    graphics::Brush enemy_brush;
    graphics::Brush enemy_brush_debug;
    float speed = 2.0f;
    float width;  
    float height; 

public:
    Box m_box;
    Enemy(const std::string name, float pos_x, float pos_y, float width, float height, std::string texture)
        : GameObject(name), width(width), height(height) {
        m_pos_x = pos_x;
        m_pos_y = pos_y;
        m_box = Box(m_pos_x, m_pos_y, width, height);
        enemy_brush.texture = texture;
    }
    Box getBox() const { return m_box; }
    bool active = true; //  vlepei an o exthros einai energos
    Box getCollisionBox() const; // epistrefei to collision tou box
    void setActive(bool active);
    bool isActive() const;
    void update(float dt) override;
    void init() override;
    void draw() override;

    

    void setPosX(float x) { m_pos_x = x; }
    void setPosY(float y) { m_pos_y = y; }

private:
    void followPlayer(float player_x, float player_y, float dt);
};
