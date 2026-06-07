#include "sgg/graphics.h"
#include <stdio.h>
#include "util.h"
#include <string>
#include "gamestate.h"


void draw() {
	GameState::getInstance()->draw();
}

void update(float dt) {//pairnei san orisma xrono 
	GameState::getInstance()->update(dt);
}

void init() {
	GameState::getInstance()->init();
}

int main(int argc, char** argv) {

    graphics::createWindow(1920, 1080, "UNCHARTED GAME ");
    graphics::setCanvasSize(1920, 1080);

    init();

	graphics::setDrawFunction(draw);
	graphics::setUpdateFunction(update);

	graphics::setCanvasSize(GameState::getInstance()->getCanvasWidth(),
		GameState::getInstance()->getCanvasHeight());

	graphics::setCanvasScaleMode(graphics::CANVAS_SCALE_FIT);

	graphics::startMessageLoop();

	return 0;
}
