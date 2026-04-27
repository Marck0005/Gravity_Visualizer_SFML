#pragma once

#include <SFML/Graphics.hpp>

class Body
{
public:
    // Constructor
    Body(std::string name, float x, float y, float mass, float radius);

    // Métodos públicos
    void applyForce(const sf::Vector2f& force);
    void update(float dt);
    void draw(sf::RenderWindow& window);
    void addVelocity(const sf::Vector2f& vel);
    void printBody();



    // Getters
    sf::Vector2f getPosition() const;
    float getMass() const;
    float getRadius() const;
    sf::Vector2f getVelocity() const;
    sf::Vector2f getAcceleration() const;
    std::string getName() const;
    

private:
    // Propiedades físicas
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Vector2f acceleration;
    sf::Vector2f previousPosition;
    float mass;
    std::string name;

    // Representación gráfica
    sf::CircleShape shape;
};