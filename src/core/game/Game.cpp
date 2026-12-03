#include <box2d/b2_world.h>

#include <vector>
#include "Game.h"

#include "core/element/block/Block.h"
#include "core/element/ground/Ground.h"
#include "core/level/layer/ground_layer/GroundLevelLayer.h"
#include "game_world/GameWorldContactListener.h"

Game::Game(){
    float worldWidth = 4, worldHeight = 3;
    float wallSize = 0.1;
    auto gravity = b2Vec2(0,-10);
    world = new b2World(gravity);
    world->SetContactListener(new GameWorldContactListener());
    world->SetAllowSleeping(false);

    level = nullptr;

    elements.push_back(new Ground(world, (float)worldWidth/2,  (float)0,               (float)worldWidth,  (float)wallSize));
    elements.push_back(new Ground(world, (float)worldWidth/2,  (float)worldHeight,     (float)worldWidth,  (float)wallSize));
    elements.push_back(new Ground(world, (float)0,             (float)worldHeight/2,   (float)wallSize,    (float)worldHeight));
    elements.push_back(new Ground(world, (float)worldWidth,    (float)worldHeight/2,   (float)wallSize,    (float)worldHeight));

    elements.push_back(new Block(world, (float)worldWidth/2,    (float)worldHeight/2,   (float)wallSize,    (float)wallSize));
    elements.push_back(new Block(world, (float)worldWidth/2,    (float)worldHeight/2,   (float)wallSize,    (float)wallSize));
    elements.push_back(new Block(world, (float)worldWidth/2,    (float)worldHeight/2,   (float)wallSize,    (float)wallSize));

    auto player1 = new Player(world, 1,1);
    auto player2 = new Player(world, 2,1);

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
        float maxSpeed = 2;
        float acceleration = 0.5;

        auto velocity = player->getVelocity();
        auto inputState = player->inputState;

        if (inputState.up && player->canJump) {
            velocity.y = 2;
            player->canJump = false;
        }
        if (inputState.left) velocity.x = std::max(velocity.x - acceleration, -maxSpeed);
        if (inputState.right) velocity.x = std::min(velocity.x + acceleration, maxSpeed);

        player->setVelocity(velocity);
    }

    world->Step(1.0/60.0, 10, 10);
}

void Game::loadLevel(Level *level) {
    this->level = level;
}

void Game::restartLevel() {
    auto body = world->GetBodyList();

    while (body!=nullptr) {
        auto next = body->GetNext();
        world->DestroyBody(body);
        body = next;
    }

    for (const auto & player : players) {
        delete player;
    }

    for (const auto & element : elements) {
        delete element;
    }

    players.resize(0);
    elements.resize(0);

    float squareSize = Game::TILE_SIZE;

    for (auto layer : level->layers) {
        if (layer->getType()==eLevelLayerType::GroundLayer) {
            auto groundLayer = (GroundLevelLayer*) layer;

            for (int i=0;i<level->getWidth();i++) {
                for (int j=0;j<level->getHeight();j++) {
                    if (groundLayer->grid[i][j]!=eGroundLevelLayer::Air) {
                        elements.push_back(new Ground(
                            world,          // world
                            (float)i*squareSize,   // x
                            (float)j*squareSize,   // y
                            squareSize,     // width
                            squareSize      // height
                        ));
                    }
                }
            }
        }
    }

    players.push_back(new Player(world, 10*squareSize,10*squareSize));
    players.push_back(new Player(world, 30*squareSize, 10*squareSize));
}