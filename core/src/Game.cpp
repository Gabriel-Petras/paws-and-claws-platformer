#include <box2d/b2_world.h>

#include "../include/Game.h"

Game::Game(){

}

Game::~Game(){

}

void Game::setup(){
    auto gravity = b2Vec2(0,-10);
    world = new b2World(gravity);
}

void Game::update(){
    // world->Step(deltaTime,10,10);
}