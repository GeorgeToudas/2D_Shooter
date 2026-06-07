#include "pickup.h"
#include <sgg/graphics.h>


Pickup::Pickup(PickupType type, float x, float y, const std::string& texture)
    : m_type(type), m_x(x), m_y(y), m_active(true), m_texture(texture) {}

void Pickup::draw() {
    if (!m_active) return;

    graphics::Brush brush;
    brush.texture = m_texture;
    brush.outline_opacity = 0.0f;

    graphics::drawRect(m_x, m_y, 32, 32, brush);
}

void Pickup::update() {
}


bool Pickup::isActive() const {
    return m_active;
}


void Pickup::deactivate() {
    m_active = false;
}


Pickup::PickupType Pickup::getType() const {
    return m_type;
}

float Pickup::getX() const {
    return m_x;
}

float Pickup::getY() const {
    return m_y;
}
