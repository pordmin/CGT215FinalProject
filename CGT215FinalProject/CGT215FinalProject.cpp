// CGT215FinalProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFPhysics.h>
#include <vector>
#include <SFML/Audio.hpp>
#include <memory>
using namespace std;
using namespace sf;
using namespace sfp;
void Move(PhysicsRectangle& player, int elapsedMS) {
    float move_speed = 0.1;
    if (Keyboard::isKeyPressed(Keyboard::Right)) {
        player.setVelocity(Vector2f(move_speed, player.getVelocity().y));
        //Vector2f newPos(player.getCenter());
        //newPos.x = newPos.x + (player.getVelocity().y * (elapsedMS / 1000));
        //player.setCenter(newPos);
        
        //cout << "X VELOCITY" << player.getVelocity().x << endl;
        ////player.setVelocity(Vector2f(0.1,0));
    }
    else if (Keyboard::isKeyPressed(Keyboard::Left)) {
        player.setVelocity(Vector2f(-move_speed, player.getVelocity().y));
        //Vector2f newPos(player.getCenter());
        //newPos.x = newPos.x - (0.1 * elapsedMS);
        //player.setCenter(newPos);
        //cout << newPos.x << endl;
    }
    else {
        player.setVelocity(Vector2f(player.getVelocity().x * 0.9, player.getVelocity().y));
    }
}

int main()
{
    int score = 0;
    RenderWindow window(VideoMode(800, 1100), "Donkey Kong - 1st LVL (Modified)");
    window.setPosition(Vector2(500, 0));
    World world(Vector2f(0, 1));

    PhysicsRectangle player;
    player.setSize(Vector2f(20, 40));
    player.setCenter(Vector2f(80, 1000));
    player.setVelocity(Vector2f(0, 0));
    world.AddPhysicsBody(player);

    PhysicsRectangle floor;
    floor.setSize(Vector2f(600, 20));
    floor.setCenter(Vector2f(300, 300));
    floor.setStatic(true);
    world.AddPhysicsBody(floor);

    PhysicsRectangle floor1;
    floor1.setSize(Vector2f(600, 20));
    floor1.setCenter(Vector2f(500, 450));
    floor1.setStatic(true);
    world.AddPhysicsBody(floor1);

    PhysicsRectangle floor2;
    floor2.setSize(Vector2f(600, 20));
    floor2.setCenter(Vector2f(300, 600));
    floor2.setStatic(true);
    world.AddPhysicsBody(floor2);

    PhysicsRectangle floor3;
    floor3.setSize(Vector2f(600, 20));
    floor3.setCenter(Vector2f(500, 750));
    floor3.setStatic(true);
    world.AddPhysicsBody(floor3);

    PhysicsRectangle floor4;
    floor4.setSize(Vector2f(600, 20));
    floor4.setCenter(Vector2f(300, 900));
    floor4.setStatic(true);
    world.AddPhysicsBody(floor4);

    PhysicsRectangle floor5;
    floor5.setSize(Vector2f(400, 20));
    floor5.setCenter(Vector2f(600, 1000));
    floor5.setStatic(true);
    world.AddPhysicsBody(floor5);

    PhysicsRectangle floor6;
    floor6.setSize(Vector2f(600, 20));
    floor6.setCenter(Vector2f(300, 1090));
    floor6.setStatic(true);
    world.AddPhysicsBody(floor6);

    PhysicsRectangle endBarrel;
    endBarrel.setSize(Vector2f(30, 50));
    endBarrel.setCenter(Vector2f(30, 1065));
    endBarrel.setStatic(true);
    world.AddPhysicsBody(endBarrel);
    Font fnt;
    fnt.loadFromFile("arial.ttf");
    Clock clock;
    Time lastTime(clock.getElapsedTime());
    int seconds = 0;
    float milliSec = 0;
    vector<unique_ptr<PhysicsCircle>> barrels;
    vector<PhysicsCircle> barrelsToRemove;
    Vector2f velocity(0.0, 0.0);
    bool endGame = false;
    int Score = 0;
    int high_Score = 0;
    float endGameCounter = 0;
    while (window.isOpen()) {
        Time currentTime(clock.getElapsedTime());
        Time deltaTime(currentTime - lastTime);
        long deltaTimeMS(deltaTime.asMilliseconds());
        float elapsedMS = deltaTimeMS;

        
        //velocity.x += 0.001 * elapsedMS;
        //testBall.move(velocity * elapsedMS);
        
        //cout << testBall.getVelocity().x << endl;
        milliSec += deltaTimeMS;
        
        if (milliSec > 6000) {
            seconds += milliSec / 1000;
        }
        if (seconds > 6) {
            auto barrel = make_unique<PhysicsCircle>();
            //Basically you are accessing the functions and variables of an object through a pointer which is why you need the -> as a barrel is a pointer
            // to the actual object
            barrel->setRadius(10);
            barrel->setFillColor(Color::White);
            barrel->setCenter(Vector2f(10, 230));
            barrel->applyImpulse(Vector2f(0.1, 0.3));
            //This is dereferencing a pointer meaning you use the memory address stored in a pointer to access(read/modify) the actual data located 
            // in that address
            //For example int value = *ptr
            // *ptr = 20; will update the value variable to be 20 and any other variable with that
            world.AddPhysicsBody(*barrel);
            barrels.push_back(move(barrel));
            
            seconds = 0;
            milliSec = 0;
        }
        bool isGrounded = false;
        float jump_force = -0.6;
        if (deltaTimeMS > 1) {
            Move(player, deltaTimeMS);
            world.UpdatePhysics(deltaTimeMS);
            lastTime = currentTime;
            if ((player.getCenter().x > window.getSize().x) || (player.getCenter().x < window.getSize().x)){
                if (player.getCenter().y > window.getSize().y) {
                    endGame = true;
                }
            }
            for (size_t i = 0; i < barrels.size(); i++) {
                PhysicsCircle* currentBarrel = barrels[i].get();
                float yDiff = currentBarrel->getCenter().y - player.getCenter().y;
                float xDiff = currentBarrel->getCenter().x - player.getCenter().x;
                if (yDiff <= 90 && yDiff >= 0 && xDiff >= -10 && xDiff <= 10) {
                    //cout << "PLAYER POS" << player.getCenter().y << endl;
                    //cout << "BARREL POS" << currentBarrel->getCenter().y << endl;
                    world.RemovePhysicsBody(*currentBarrel);
                    barrels.erase(barrels.begin() + i);
                    currentBarrel = barrels[i].get();
                    Score += 100;
                    continue;
                }
                currentBarrel->onCollision =
                    [&floor, &world, &floor1, currentBarrel, &floor2, &floor3, &floor4, &floor5, &floor6, &endBarrel, &player, &endGame]
                    (PhysicsBodyCollisionResult result) {
                    if (result.object2 == floor || result.object2 == floor2 || result.object2 == floor4) {
                        currentBarrel->setVelocity(Vector2f(0.1, 0));
                    }
                    if (result.object2 == floor1 || result.object2 == floor3 || result.object2 == floor5 || result.object2 == floor6) {
                        currentBarrel->setVelocity(Vector2f(-0.1, 0));
                    }
                    if (result.object2 == endBarrel) {
                        
                    }
                    if (result.object2 == player) {
                        endGame = true;
                    }
                    };
            }
            player.onCollision =
                [&floor, &world, &floor1, &player, &floor2, &floor3, &floor4, &floor5, &floor6, &endBarrel, &isGrounded, &jump_force]
                (PhysicsBodyCollisionResult result) {
                //cout << result.normal.y << endl;
                if (result.object2 == floor || result.object2 == floor1 || result.object2 == floor2 || result.object2 == floor3 || result.object2 == floor4 || result.object2 == floor5 || result.object2 == floor6) {
                    if (result.normal.y == 1) {
                        player.setVelocity(Vector2f(player.getVelocity().x, 0));
                        isGrounded = true;
                        if (result.object2 == floor6 && (floor4.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor4.getGlobalBounds().top + 5)))) {
                            //cout << "FLOOR4 WITHIN FROM FLOOR 6" << endl;
                            jump_force = -0.5;
                            //JUMP FORCE OF -0.6
                        }
                        else if (result.object2 == floor5 && (floor4.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor4.getGlobalBounds().top + 5)))) {
                            //cout << "FLOOR4 WITHIN FROM FLOOR 5" << endl;
                            jump_force = -0.3;
                            //jUMP FORCE OF -0.3
                        }
                        else if (result.object2 == floor5 && (floor3.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor3.getGlobalBounds().top + 5)))) {
                            //cout << "FLOOR3 WITHIN FROM FLOOR 5" << endl;
                            jump_force = -0.6;
                            //JUMP FORCE OF -0.6
                        }
                        else if (result.object2 == floor4 && (floor3.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor3.getGlobalBounds().top + 5)))) {
                            //cout << "FLOOR3 WITHIN FROM FLOOR 4" << endl;
                            jump_force = -0.4;
                            //JUMP FORCE OF -0.4;
                        }
                        else if (result.object2 == floor4 && (floor2.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor2.getGlobalBounds().top + 5)))) {
                            //cout << "FLOOR2 WITHIN FROM FLOOR 4" << endl;
                            jump_force = -0.6;
                            //JUMP FORCE OF -0.6
                        }
                        else if (result.object2 == floor3 && (floor2.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor2.getGlobalBounds().top + 5)))) {
                            //cout << "FLOOR2 WITHIN FROM FLOOR 3" << endl;
                            jump_force = -0.4;
                            //JUMP FORCE OF -0.4;
                        }
                        else if (result.object2 == floor3 && (floor1.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor1.getGlobalBounds().top + 5)))) {
                            //cout << "FLOOR1 WITHIN FROM FLOOR 3" << endl;
                            jump_force = -0.6;
                            //JUMP FORCE OF -0.6
                        }
                        else if (result.object2 == floor2 && (floor1.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor1.getGlobalBounds().top + 5)))) {
                            //cout << "FLOOR1 WITHIN FROM FLOOR 2" << endl;
                            jump_force = -0.4;
                            //JUMP FORCE OF -0.4;
                        }
                        else if (result.object2 == floor2 && (floor.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor.getGlobalBounds().top + 5)))) {
                            //cout << "FLOOR WITHIN FROM FLOOR 2" << endl;
                            jump_force = -0.6;
                            //JUMP FORCE OF -0.6
                        }
                        else if (result.object2 == floor1 && (floor.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor.getGlobalBounds().top + 5)))) {
                            //cout << "FLOOR WITHIN FROM FLOOR 1" << endl;
                            jump_force = -0.4;
                            //JUMP FORCE OF -0.4;
                        }
                        

                    }
                    //cout << isGrounded << endl;
                }
                };
            //cout << isGrounded << endl;
            //Get global bound of floor, check if player's x value is not within the global bounds of the floor and if it isn't check and see if
            // it's in the bounds of the next floor
            if (Keyboard::isKeyPressed(Keyboard::Up) && isGrounded == true) {
                player.setVelocity(Vector2f(player.getVelocity().x, jump_force));
            }

        }
        Text scoreTxt;
        Text hiScoreTxt;
        Text score;
        Text hiScore;

        scoreTxt.setString("1UP");
        scoreTxt.setFont(fnt);
        scoreTxt.setPosition(100, 0);

        hiScoreTxt.setString("HIGH SCORE");
        hiScoreTxt.setFont(fnt);
        hiScoreTxt.setPosition(300, 0);

        score.setString(to_string(Score));
        score.setFont(fnt);
        score.setPosition(100, 30);

        hiScore.setString(to_string(high_Score));
        hiScore.setFont(fnt);
        hiScore.setPosition(300, 30);
        if (endGame != true) {
            window.clear(Color(0, 0, 0));
            for (auto& barrel : barrels) {
                window.draw(*barrel);
            }

            window.draw(scoreTxt);
            window.draw(hiScoreTxt);
            window.draw(score);
            window.draw(hiScore);
            window.draw(player);
            window.draw(floor);
            window.draw(floor1);
            window.draw(floor2);
            window.draw(floor3);
            window.draw(floor4);
            window.draw(floor5);
            window.draw(floor6);
            window.draw(endBarrel);
            //window.draw(testBall);
            window.display();
        }
        else{
            window.clear(Color(0, 0, 0));
            Text gameOver;
            gameOver.setString("GAME OVER");
            gameOver.setFont(fnt);
            gameOver.setPosition(300, 500);
            endGameCounter += deltaTimeMS;
            
            window.draw(scoreTxt);
            window.draw(hiScoreTxt);
            window.draw(score);
            window.draw(hiScore);
            if (endGameCounter > 2000) {
                endGame = false;
                high_Score = Score;
                seconds = 0;
                milliSec = 0;
                for (auto& barrel : barrels) {
                    world.RemovePhysicsBody(*barrel);
                }
                barrels.clear();
                player.setCenter(Vector2f(80, 1000));
                endGameCounter = 0;
            }
            window.draw(gameOver);
            window.display();
        }
    }
}
