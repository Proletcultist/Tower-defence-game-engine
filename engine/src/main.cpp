#include "engine/game_engine.h"

int main(int argc, char **argv) {
    engine::GameEngine gameEngine;
    return gameEngine.run(argc > 1 ? argv[1] : nullptr);
}