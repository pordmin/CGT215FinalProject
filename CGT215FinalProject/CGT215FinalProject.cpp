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
//Moves the player by the velocity. 
void Move(PhysicsRectangle& player) {
    float move_speed = 0.1;
    //If player moves right turn make the player continously move right
    if (Keyboard::isKeyPressed(Keyboard::Right)) {
        player.setVelocity(Vector2f(move_speed, player.getVelocity().y));
    }
    //If player moves left turn make the player continously move left
    else if (Keyboard::isKeyPressed(Keyboard::Left)) {
        player.setVelocity(Vector2f(-move_speed, player.getVelocity().y));
    }
    //This is what makes the player stop or slow down so it doesn't continously move like it does with the above lines of code
    else {
        player.setVelocity(Vector2f(player.getVelocity().x * 0.9, player.getVelocity().y));
    }
}

int main()
{
    
    RenderWindow window(VideoMode(800, 1100), "Donkey Kong - 1st LVL (Modified)");
    window.setPosition(Vector2(500, 0));
    World world(Vector2f(0, 1));

    //Player Object
    PhysicsRectangle player;
    player.setSize(Vector2f(20, 40));
    player.setCenter(Vector2f(80, 1000));
    player.setVelocity(Vector2f(0, 0));
    world.AddPhysicsBody(player);

    //The floor the player needs to get to, in order to win or complete the level
    PhysicsRectangle winFloor;
    winFloor.setSize(Vector2f(300, 20));
    winFloor.setCenter(Vector2f(250, 100));
    winFloor.setStatic(true);
    world.AddPhysicsBody(winFloor);

    //These are the other floors in between the player and the winfloor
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

    //This is there to delte any balls that end up at the last floor and hit this.
    PhysicsRectangle endBarrel;
    endBarrel.setSize(Vector2f(30, 50));
    endBarrel.setCenter(Vector2f(30, 1065));
    endBarrel.setStatic(true);
    world.AddPhysicsBody(endBarrel);
    //The font for any viewable strings
    Font fnt;
    fnt.loadFromFile("arial.ttf");
    //Used to update physics and some other stuff
    Clock clock;
    Time lastTime(clock.getElapsedTime());
    int seconds = 0;
    float milliSec = 0;
    //Keeps track of the barrels that are to be spawned in
    vector<unique_ptr<PhysicsCircle>> barrels;
    //Used to keep track of if we should continue drawing the game or draw the endscreen
    bool endGame = false;
    //This is what keeps track of the game's score & the high score
    int Score = 0;
    int high_Score = 0;
    //A timer variable for end game screen.
    float endGameCounter = 0;
    //Used to keep track if when the game ends, its a "I WIN!" or a "I DIDN'T WIN!" end game.
    bool winGame = false;
    while (window.isOpen()) {
        Time currentTime(clock.getElapsedTime());
        Time deltaTime(currentTime - lastTime);
        long deltaTimeMS(deltaTime.asMilliseconds());
        float elapsedMS = deltaTimeMS;
        //Used to make seconds
        milliSec += deltaTimeMS;
        
        if (milliSec > 6000) {
            seconds += milliSec / 1000;
        }
        //This spawns the barrels at a continous stream
        if (seconds > 6) {
            //Makes a barrel with a type auto assigned
            auto barrel = make_unique<PhysicsCircle>();
            //This new variable has been given some new parameters to determine how it should work. It also gives a initial velocity.
            barrel->setRadius(10);
            barrel->setFillColor(Color::White);
            barrel->setCenter(Vector2f(10, 230));
            barrel->applyImpulse(Vector2f(0.1, 0.3));
            //Adds the barrel to the world for the physics update and to barrels vector.
            world.AddPhysicsBody(*barrel);
            barrels.push_back(move(barrel));
            //Resets the seconds and millisec
            seconds = 0;
            milliSec = 0;
        }
        //Auto sets isGrounded to false unless proven otherwise each frame.
        bool isGrounded = false;
        //This is assigned and also updated soon. This is the base force for jumps.
        float jump_force = -0.6;
        if (deltaTimeMS > 1) {
            Move(player);
            world.UpdatePhysics(deltaTimeMS);
            lastTime = currentTime;
            //If the player falls out of the extents of the screen then the game ends in a "I DIDN"T WIN!" scenario
            if ((player.getCenter().x > window.getSize().x) || (player.getCenter().x < window.getSize().x)){
                if (player.getCenter().y > window.getSize().y) {
                    endGame = true;
                }
            }
            //This is used to affect the barrels physics.
            for (size_t i = 0; i < barrels.size(); i++) {
                PhysicsCircle* currentBarrel = barrels[i].get();
                float yDiff = currentBarrel->getCenter().y - player.getCenter().y;
                float xDiff = currentBarrel->getCenter().x - player.getCenter().x;
                if (yDiff <= 90 && yDiff >= 0 && xDiff >= -10 && xDiff <= 10) {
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
                [&floor, &world, &winFloor, &floor1, &player, &floor2, &floor3, &floor4, &floor5, &floor6, &endBarrel, &isGrounded, &jump_force, &winGame]
                (PhysicsBodyCollisionResult result) {
                if (result.object2 == floor || result.object2 == floor1 || result.object2 == floor2 || result.object2 == floor3 || result.object2 == floor4 || result.object2 == floor5 || result.object2 == floor6 || result.object2 == winFloor) {
                    if (result.normal.y == 1) {
                        
                        //Ensures player doesn't bounce
                        player.setVelocity(Vector2f(player.getVelocity().x, 0));
                        isGrounded = true;
                        //These check if the player is a) either between 2 floors close together so reduce jump force or between 1 floor and another
                        //floor that is 2 levels up
                        if (result.object2 == floor6 && (floor4.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor4.getGlobalBounds().top + 5)))) {
                            jump_force = -0.5;
                        }
                        else if (result.object2 == floor5 && (floor4.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor4.getGlobalBounds().top + 5)))) {
                            jump_force = -0.3;
                        }
                        else if (result.object2 == floor5 && (floor3.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor3.getGlobalBounds().top + 5)))) {
                            jump_force = -0.6;
                        }
                        else if (result.object2 == floor4 && (floor3.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor3.getGlobalBounds().top + 5)))) {
                            jump_force = -0.4;
                        }
                        else if (result.object2 == floor4 && (floor2.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor2.getGlobalBounds().top + 5)))) {
                            jump_force = -0.6;
                        }
                        else if (result.object2 == floor3 && (floor2.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor2.getGlobalBounds().top + 5)))) {
                            jump_force = -0.4;
                        }
                        else if (result.object2 == floor3 && (floor1.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor1.getGlobalBounds().top + 5)))) {
                            jump_force = -0.6;
                        }
                        else if (result.object2 == floor2 && (floor1.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor1.getGlobalBounds().top + 5)))) {
                            jump_force = -0.4;
                        }
                        else if (result.object2 == floor2 && (floor.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor.getGlobalBounds().top + 5)))) {
                            jump_force = -0.6;
                        }
                        else if (result.object2 == floor1 && (floor.getGlobalBounds().contains(Vector2f(player.getCenter().x, floor.getGlobalBounds().top + 5)))) {
                            jump_force = -0.4;
                        }
                        else {
                            jump_force = -0.6;
                        }
                        //This is the win condition. Get to the top and to where the princess is 'located at' which is at this platform.
                        if (result.object2 == winFloor) {
                            winGame = true;
                        }
                    }
                }
                };
            
            if (Keyboard::isKeyPressed(Keyboard::Up) && isGrounded == true) {
                player.setVelocity(Vector2f(player.getVelocity().x, jump_force));
            }

        }
        //These are what is printed on screen for score & high score.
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
        //Draws all the objects previously made and added to world.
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
            window.draw(winFloor);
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
            if (winGame == true) {
                gameOver.setString("YOU WIN! GAME OVER!");
            }
            else {
                gameOver.setString("GAME OVER");
            }
            gameOver.setFont(fnt);
            gameOver.setPosition(300, 500);
            endGameCounter += deltaTimeMS;
            
            window.draw(scoreTxt);
            window.draw(hiScoreTxt);
            window.draw(score);
            window.draw(hiScore);
            //After this counter has gone over 2000 milliseconds then we restart the game but with updated high score and score.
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
                Score = 0;
            }
            window.draw(gameOver);
            window.display();
        }
    }
}
