#include <box2d/b2_world.h>

#include <vector>
#include "Game.h"

Game::Game(){
    auto gravity = b2Vec2(0,-10);
    world = new b2World(gravity);

    level = nullptr;

    players = new std::vector<Player>();
    elements = new std::vector<Element>();
}

Game::~Game(){
    delete world;
    delete elements;
    delete players;
}

void Game::update(){
    // world->Step(deltaTime,10,10);
}