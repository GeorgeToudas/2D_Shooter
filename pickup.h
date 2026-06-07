#pragma once
#include <string>

class Pickup {
public:
    // eidos pickup
    enum PickupType { LIFE, AMMO };

private:
    PickupType m_type;     // eidos pickup (LIFE, AMMO)
    float m_x, m_y;        // topothesia pickup
    bool m_active;         // an einai energo to pickup
    std::string m_texture; // path tou texture file 

public:
    // constructor
    Pickup(PickupType type, float x, float y, const std::string& texture);

    // zwgrafizei pickup
    void draw();

    // update tou pickup
    void update();

    // vlepei an to pickup einai active
    bool isActive() const;

    // kanei deactivate to pickup afou to parei o paixths
    void deactivate();

   
    PickupType getType() const;
    float getX() const;
    float getY() const;
};

