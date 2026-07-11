#pragma once //pragmatic information to the 
//same header files after the first time read
#include<SFML/Graphics.hpp>
using namespace sf;
class Bat {
    //declare position 
    Vector2f m_Position;

    //declare shape
    RectangleShape m_Shape;

    //declare speed
    float m_Speed=1000.0f;

    //declare bool var for right and left movement
    bool m_MovingRight = false;
    bool m_MovingLeft = false;

    public:
    //declare constructor method
    Bat(float startX, float startY);

    //declare get_position() method
    FloatRect getPosition();

    //declare get_shape
    RectangleShape getShape();

    //moveRight()
    void moveRight();

    //moveLeft()
    void moveLeft();

    //stopRight()
    void stopRight();

    //stopLeft()   
    void stopLeft();

    //update()
    void update(Time);
};