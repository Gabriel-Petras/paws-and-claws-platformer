#include <box2d/b2_world.h>

#include <vector>
#include "Game.h"

#include "core/element/block/Block.h"
#include "core/element/ground/Ground.h"

Game::Game(){
    float worldWidth = 4, worldHeight = 3;
    float wallSize = 0.1;
    auto gravity = b2Vec2(0,-10);
    world = new b2World(gravity);
    world->SetAllowSleeping(false);

    level = nullptr;

    players = std::vector<Player*>();
    elements = std::vector<Element*>();

    elements.push_back(new Ground(world, (float)worldWidth/2,  (float)0,               (float)worldWidth,  (float)wallSize));
    elements.push_back(new Ground(world, (float)worldWidth/2,  (float)worldHeight,     (float)worldWidth,  (float)wallSize));
    elements.push_back(new Ground(world, (float)0,             (float)worldHeight/2,   (float)wallSize,    (float)worldHeight));
    elements.push_back(new Ground(world, (float)worldWidth,    (float)worldHeight/2,   (float)wallSize,    (float)worldHeight));

    elements.push_back(new Block(world, (float)worldWidth/2,    (float)worldHeight/2,   (float)wallSize,    (float)wallSize));
    elements.push_back(new Block(world, (float)worldWidth/2,    (float)worldHeight/2,   (float)wallSize,    (float)wallSize));
    elements.push_back(new Block(world, (float)worldWidth/2,    (float)worldHeight/2,   (float)wallSize,    (float)wallSize));

    auto player1 = new Player(world, 1,1);
    auto player2 = new Player(world, 2,1);

    // elements.push_back(player1);
    // elements.push_back(player2);

    players.push_back(player1);
    players.push_back(player2);
}

Game::~Game(){
    for (const auto & player : players) {
        delete player;
    }
    for (const auto & element : elements) {
        delete element;
    }

    delete world;
}

void Game::update(){
    for (const auto& player : players) {
        auto velocity = player->getVelocity();
        auto inputState = player->inputState;
        if (inputState.up) velocity.y = 2;
        if (inputState.right!=inputState.left) {
            if (inputState.left) velocity.x = -2;
            if (inputState.right) velocity.x = 2;
        }
        player->setVelocity(velocity);
    }

    world->Step(1.0/60.0, 10, 10);
}