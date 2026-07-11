#include "Ball.h"
#include "Bat.h"
#include <SFML/Graphics.hpp>
#include <sstream>

using namespace sf;
int main()
{
    // Create VideoMode Object
    VideoMode vm(1920.0, 1080.0);
    // Create window
    RenderWindow window(vm, "Pong Game", Style::Fullscreen);
    // Create Bat and set position through constructor
    Bat bat(window.getSize().x / 2.0, window.getSize().y - 20.0);
    Ball ball(window.getSize().x / 2.0, 0);

    // Create hud (heads up display) for score and lives
    int score = 0;
    int lives = 3;
    Font font;
    font.loadFromFile("fonts/KOMIKAP_.ttf");
    // HUD text
    Text hud;
    hud.setFont(font);
    hud.setCharacterSize(75);
    hud.setFillColor(Color::White);
    hud.setString("Score: 0 Lives: 3");
    hud.setPosition(20, 20);

    // Manage Time
    Clock clock;

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == event.Closed)
            {
                window.close();
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }

        if (Keyboard::isKeyPressed(Keyboard::Left))
        {
            if(bat.getPosition().left < 0){
                bat.stopLeft();
            }
            else{
                bat.moveLeft();
            }
        }
        else{
            bat.stopLeft();
        }
        if (Keyboard::isKeyPressed(Keyboard::Right))
        {
            if(bat.getPosition().left + bat.getPosition().width > window.getSize().x)
                bat.stopRight();
            else{
                bat.moveRight();
            }
        }
        else
        {
            bat.stopRight();
        }

        Time dt = clock.restart();
        bat.update(dt);

        ball.update(dt);

        std::stringstream ss;
        ss << "Score " << score << " Lives " << lives;
        hud.setString(ss.str());
        /* Handle the ball hitting bottom*/
        if (ball.getPosition().top > window.getSize().y)
        {
            lives--;
            if (lives < 1)
            {
                score = 0;
                lives = 3;
            }
            ball.reboundBottom();
        }
        /*Handle the ball hitting side*/
        if (ball.getPosition().top < 0)
        {
            ball.reboundBatOrTop();
        }
        //Handle ball hitting ball
        if (ball.getPosition().left < 0 || ball.getPosition().left + ball.getPosition().width > window.getSize().x)
        {
            ball.reboundSides();
        }
        //Has the ball hit the bat?
        if (ball.getPosition().intersects(bat.getPosition()))
        {
            ball.reboundBatOrTop();
            score++;
        }

        window.clear(Color::Black);
        window.draw(hud);
        window.draw(bat.getShape());
        window.draw(ball.getShape());
        window.display();
    }
}