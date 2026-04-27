#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>
#include "../include/Body.h"

static constexpr float minMass = 0.01f;
static constexpr float maxMass = 300.f;

Body::Body(std::string name, float x, float y, float mass, float radius)
{
    // Guardamos la masa
    this->mass = mass;
    this->name = name;

    static constexpr float minMass = 1.f;   // masa terrestre
    static constexpr float maxMass = 200.f; // masa tipo sol

    // Color logarítmico según masa
    float t = log(mass / minMass) / log(maxMass / minMass);
    if (t < 0.f)
        t = 0.f;
    if (t > 1.f)
        t = 1.f;

    uint8_t red = static_cast<uint8_t>(255 * t);
    uint8_t blue = static_cast<uint8_t>(255 * (1 - t));

    // Inicializar vectores físicos
    position = sf::Vector2f(x, y);
    velocity = sf::Vector2f(0.f, 0.f);
    acceleration = sf::Vector2f(0.f, 0.f);

    // Inicializar shape
    float realRadius = radius * 40.f;
    shape = sf::CircleShape(realRadius);
    shape.setOrigin(sf::Vector2f(realRadius, realRadius));
    shape.setPosition(position);
    shape.setFillColor(sf::Color(red, 0, blue));
    shape.setPointCount(500);
    shape.setOutlineThickness(1.f);
    shape.setOutlineColor(sf::Color::White);
}

void Body::applyForce(const sf::Vector2f &force)
{
    acceleration += force / mass;
}

void Body::draw(sf::RenderWindow &window)
{
    window.draw(shape);
}

void Body::update(float dt)
{
    previousPosition = position;
    velocity += acceleration * dt;
    position += velocity * dt;
    shape.setPosition(position);

    // Reset acceleration after each frame
    // acceleration = sf::Vector2f(0.f, 0.f);
}

void Body::printBody()
{
    std::cout << "Cuerpo: " << this->getName() << "\n";
    std::cout << "  Posicion: " << this->getPosition().x << ", " << this->getPosition().y << "\n";
    std::cout << "  Masa: " << this->getMass() << "\n";
    std::cout << "  Velocidad: " << this->getVelocity().x << ", " << this->getVelocity().y << "\n";
    std::cout << "  Aceleracion: " << this->getAcceleration().x << ", " << this->getAcceleration().y << "\n";
}



void Body::addVelocity(const sf::Vector2f &vel)
{
    velocity += vel;
}

sf::Vector2f Body::getPosition() const
{
    return position;
}

float Body::getMass() const
{
    return mass;
}

float Body::getRadius() const
{
    return shape.getRadius();
}

sf::Vector2f Body::getVelocity() const
{
    return velocity;
}

sf::Vector2f Body::getAcceleration() const
{
    return acceleration;
}

std::string Body::getName() const
{
    return name;
}