#include "gamestate.h"
#include "level.h"
#include "player.h"
#include <sgg/graphics.h>
#include <iostream>
#include "pickup.h"

GameState::GameState() : count(0) {}
Player* player;
void GameState::init() {
    count = 0;
    m_current_level = new Level();
    m_current_level->init();
    m_player = new Player("Player");
    m_player->init();
    graphics::preloadBitmaps(getAssetDir());
    graphics::playSound(getFullAssetPath("soundtrack.mp3"), 0.5f, true);
    initPickups();

}

void GameState::draw() {
   
    if (count == 0) {
        float width = getCanvasWidth();
        float height = getCanvasHeight();
        graphics::Brush m;
        m.texture = getFullAssetPath("main.png");
        m.outline_opacity = 0.0f;
        graphics::drawRect(width / 2, height / 2, width, height, m);
        
    }
    else if (count == 1) {
        if (m_current_level) {
            m_current_level->draw();
        }
        drawPickups();
    }
}

void GameState::update(float dt) {
    if (count == 0) {
        if (graphics::getKeyState(graphics::SCANCODE_E)) {
            count = 1;
            m_current_level = new Level();
            m_current_level->init();
        }
    }
    else if (count == 1) {
        if (m_current_level) {
            m_current_level->update(dt);
        }
        if (m_player) {
            //m_player->update(dt);
        }
    }
    updatePickups(dt);
}
void GameState::initPickups() {
    m_pickups.push_back(new Pickup(Pickup::LIFE, 832, 985, getFullAssetPath("life.png")));
    m_pickups.push_back(new Pickup(Pickup::AMMO, 110.0f, 860.0f, getFullAssetPath("ammo.png")));
}
void GameState::updatePickups(float dt) {
    for (auto& pickup : m_pickups) {
        if (pickup->isActive()) {
            // Check for collision with the player
            float dx = m_player->getPosX() - pickup->getX();
            float dy = m_player->getPosY() - pickup->getY();
            float distance = std::sqrt(dx * dx + dy * dy);

            if (distance < 30) { 
                if (pickup->getType() == Pickup::LIFE) {
                    
                }
                else if (pickup->getType() == Pickup::AMMO) {
                    b_count += 15;  // Adjust the amount of ammo added to the player's count
                    std::cout << "Ammo picked up. New bullet count: " << b_count << std::endl;
                }
                pickup->deactivate();
            }
        }
    }
}

void GameState::drawPickups() {
    for (auto& pickup : m_pickups) {
        pickup->draw();
    }
}


GameState* GameState::getInstance() {
    if (m_unique_instance == nullptr) {
        m_unique_instance = new GameState();
    }
    return m_unique_instance;
}

GameState::~GameState() {
    if (m_player) delete m_player;
    if (m_current_level) delete m_current_level;
}

std::string GameState::getAssetDir() {
    return m_asset_path;
}

std::string GameState::getFullAssetPath(const std::string& asset) {
    return m_asset_path + asset;
}

GameState* GameState::m_unique_instance = nullptr;
