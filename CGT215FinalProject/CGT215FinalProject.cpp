// CGT215FinalProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFPhysics.h>
#include <vector>
#include <SFML/Audio.hpp>
using namespace std;
using namespace sf;
using namespace sfp;

int main()
{
    RenderWindow window(VideoMode(800, 1100), "Donkey Kong - 1st LVL (Modified)");
    window.setPosition(Vector2(500, 0));
    World world(Vector2f(0, 1));
    PhysicsCircle player;
    player.setRadius(20);
    player.setCenter(Vector2f(0, 1030));
    PhysicsConvexPolygon floor;
    floor.setPointCount(4);
    floor.setPoint(0, Vector2f(0, 50));
    floor.setPoint(1, Vector2f(400, 50));
    floor.setPoint(2, Vector2f(400, 75));
    floor.setPoint(3, Vector2f(0, 75));
    floor.setFillColor(Color::White);

    floor.setCenter(Vector2f(0, 1000));
    floor.setStatic(true);

    PhysicsConvexPolygon floor1;
    floor1.setPointCount(4);
    floor1.setPoint(0, Vector2f(0, 50));
    floor1.setPoint(1, Vector2f(-400, 75));
    floor1.setPoint(2, Vector2f(-400, 50));
    floor1.setPoint(3, Vector2f(0, 0));
    floor1.setFillColor(Color::White);

    floor1.setCenter(Vector2f(800, 1000));
    floor1.setStatic(true);

    PhysicsConvexPolygon floor2;
    floor2.setPointCount(4);
    floor2.setPoint(0, Vector2f(0, 50));
    floor2.setPoint(1, Vector2f(600, 75));
    floor2.setPoint(2, Vector2f(600, 50));
    floor2.setPoint(3, Vector2f(0, 0));
    floor2.setFillColor(Color::White);

    floor2.setCenter(Vector2f(0, 850));
    floor2.setStatic(true);

    PhysicsConvexPolygon floor3;
    floor3.setPointCount(4);
    floor3.setPoint(0, Vector2f(0, 50));
    floor3.setPoint(1, Vector2f(-600, 75));
    floor3.setPoint(2, Vector2f(-600, 50));
    floor3.setPoint(3, Vector2f(0, 0));
    floor3.setFillColor(Color::White);

    floor3.setCenter(Vector2f(800, 700));
    floor3.setStatic(true);

    PhysicsConvexPolygon floor4;
    floor4.setPointCount(4);
    floor4.setPoint(0, Vector2f(0, 50));
    floor4.setPoint(1, Vector2f(600, 75));
    floor4.setPoint(2, Vector2f(600, 50));
    floor4.setPoint(3, Vector2f(0, 0));
    floor4.setFillColor(Color::White);

    floor4.setCenter(Vector2f(0, 550));
    floor4.setStatic(true);

    PhysicsConvexPolygon floor5;
    floor5.setPointCount(4);
    floor5.setPoint(0, Vector2f(0, 50));
    floor5.setPoint(1, Vector2f(-600, 75));
    floor5.setPoint(2, Vector2f(-600, 50));
    floor5.setPoint(3, Vector2f(0, 0));
    floor5.setFillColor(Color::White);

    floor5.setCenter(Vector2f(800, 400));
    floor5.setStatic(true);

    PhysicsConvexPolygon floor6;
    floor6.setPointCount(4);
    floor6.setPoint(0, Vector2f(0, 75));
    floor6.setPoint(1, Vector2f(600, 75));
    floor6.setPoint(2, Vector2f(600, 50));
    floor6.setPoint(3, Vector2f(0, 50));
    floor6.setFillColor(Color::White);

    floor6.setCenter(Vector2f(0, 250));
    floor6.setStatic(true);
    Clock clock;
    Time lastTime(clock.getElapsedTime());
    int seconds = 0;
    int milliSec = 0;
    vector<PhysicsCircle> barrels;
    while (true) {
        Time currentTime(clock.getElapsedTime());
        Time deltaTime(currentTime - lastTime);
        long deltaTimeMS(deltaTime.asMilliseconds());
        
        milliSec += deltaTimeMS;
        if (milliSec > 1000) {
            seconds = milliSec / 1000;
        }
        if (seconds > 5) {
            PhysicsCircle barrel;
            barrel.setSize(Vector2f(10, 10));
            barrel.setFillColor(Color::White);
            barrel.setCenter(Vector2f(10, 250));
            barrels.push_back(barrel);
            cout << "PUSHED" << endl;
            seconds -= 5;
        }
        for (PhysicsCircle& barrel : barrels) {
            barrel.setStatic(false);
            barrel.applyImpulse(Vector2f(1000, 1));
        }
        if (deltaTimeMS > 0) {
            world.UpdatePhysics(deltaTimeMS);
            lastTime = currentTime;
        }
        if (Keyboard::isKeyPressed(Keyboard::Right)) {
            Vector2f newPos(player.getCenter());
            newPos.x = newPos.x - (0.01 * deltaTimeMS);
            player.setCenter(newPos);
            cout << newPos.x << endl;
        }
        window.clear(Color(0, 0, 0));
        window.draw(player);
        window.draw(floor);
        window.draw(floor1);
        window.draw(floor2);
        window.draw(floor3);
        window.draw(floor4);
        window.draw(floor5);
        window.draw(floor6);
        for (const PhysicsCircle& barrel : barrels) {
            window.draw(barrel);
        }
        window.display();
    }
}
