#pragma once
#include <sgg/graphics.h>
#include <string>
#include <memory>
#include "box.h"
#include "gameobject.h"
#include "enemies.h"
class GameState;
class Bullet : public GameObject {

public:
    Bullet(float startX, float startY, float velocityX, float velocityY, const std::string& texture, GameState* state);
    
    void update(float dt);  // kanei update to position ths sfairas
    void draw();            // zwgrafizei thn sfaira
    void setActive(bool active);
    void init();
    bool isActive() const;  // vlepei an h sfaira einai active

    bool checkCollision(const Box& target); // elegxei to collision me allo box
   
    bool active=true;       // vlepei an h sfaira einai energh
    float x, y;        // position sfairas
    float velocity_x;  // orizontio velocity
    float velocity_y;  // katheto velocity
    float width, height; // diastaseis sfairas
    std::string texture_path; // path gia to texture ths sfairas
    GameState* m_state;
    Box getCollisionBox() const; 
    Box collision_box; // collision box ths sfairas
private:
   // epistrefei to orio tou collision ths sfairas
    
    int current_frame = 0;              // trexon animation frame
    float frame_timer = 0.0f;           // timer gia animation
    float frame_duration = 0.1f;        // deiarkeia frame se seconds
    
};

