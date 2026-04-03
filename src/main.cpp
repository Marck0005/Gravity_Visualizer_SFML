#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include "../include/Body.h"

Body sun("Sun", 10000.f, 540.f, 332946.f, 109.f);
Body mars("Mars", 1000.f, 540.f, 0.1, 0.5);
Body earth("Earth", 1000.f, 1000.f, 1.f, 1.f);
// Body earth("Earth", 960.f, 540.f, 1.f, 1.f);
Body uranus("Uranus", 400.f, 900.f, 14.5, 4.f);
Body jupiter("Jupiter", 960.f, 540.f, 318.f, 11.2);

bool bodymerge_option = true;
sf::Vector2i lastMousePos;
bool dragging = false;

sf::Vector2f calcGravitationalForce(const Body &body1, const Body &body2)
{
    sf::Vector2f GforceVec;
    float G = 25.f;
    float m1 = body1.getMass();
    float m2 = body2.getMass();
    sf::Vector2f direction = body2.getPosition() - body1.getPosition();
    sf::Vector2f dir_norm = direction.normalized();
    float r = sqrt(direction.x * direction.x + direction.y * direction.y);
    if (r < 1.f)
        r = 1.f;

    float Gforce = (G * m1 * m2) / (r * r);
    GforceVec = dir_norm * Gforce;
    return GforceVec;
}

bool isColliding(const Body &a, const Body &b)
{
    sf::Vector2f d = b.getPosition() - a.getPosition();
    float distSq = d.x * d.x + d.y * d.y;

    float radiusSum = a.getRadius() + b.getRadius();
    return distSq <= radiusSum * radiusSum;
}

void printBody(Body body)
{
    std::cout << "Cuerpo: " << body.getName() << "\n";
    std::cout << "  Posicion: " << body.getPosition().x << ", " << body.getPosition().y << "\n";
    std::cout << "  Masa: " << body.getMass() << "\n";
    std::cout << "  Velocidad: " << body.getVelocity().x << ", " << body.getVelocity().y << "\n";
    std::cout << "  Aceleracion: " << body.getAcceleration().x << ", " << body.getAcceleration().y << "\n";
}

Body mergeBodies(const Body &body1, const Body &body2)
{

    // Sumar los vectores de velocidad en relación con la masa de cada cuerpo
    float m1 = body1.getMass();
    float m2 = body2.getMass();
    float M = m1 + m2;
    float v1x = body1.getVelocity().x;
    float v1y = body1.getVelocity().y;

    float v2x = body2.getVelocity().x;
    float v2y = body2.getVelocity().y;

    float x1 = body1.getPosition().x;
    float y1 = body1.getPosition().y;

    float x2 = body2.getPosition().x;
    float y2 = body2.getPosition().y;

    float x_new = (m1 * x1 + m2 * x2) / M;
    float y_new = (m1 * y1 + m2 * y2) / M;

    float vx = (m1 * v1x + m2 * v2x) / (M);
    float vy = (m1 * v1y + m2 * v2y) / (M);
    sf::Vector2f v_new = sf::Vector2f(vx, vy);

    float radius = pow(M, 1 / 3);

    std::string name_new = body1.getName() + " + " + body2.getName();

    Body newBody(name_new, x_new, y_new, M, radius);
    newBody.addVelocity(v_new); // velocidad calculada

    printBody(newBody);

    return newBody;
}

int main()
{
    sf::RenderWindow window(
        sf::VideoMode(sf::Vector2u(1920, 1080)),
        "Gravity");
    sf::View view = window.getDefaultView();

    if (!window.isOpen())
        return 1;

    // jupiter.addVelocity(sf::Vector2f(0,1000));
    // std::cout << "Centro tierra: " << earth.getPosition().x << ", " << earth.getPosition().y << "\n";
    // earth.addVelocity(sf::Vector2f(0,-100));
    std::vector<Body> bodies = {earth, mars};
    sf::Clock clock;
    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            // catch the resize events
            if (const auto *resized = event->getIf<sf::Event::Resized>())
            {
                // update the view to the new size of the window
                sf::FloatRect visibleArea({0.f, 0.f}, sf::Vector2f(resized->size));
                window.setView(sf::View(visibleArea));
            }

            if (const auto *wheel = event->getIf<sf::Event::MouseWheelScrolled>())
            {
                if (wheel->delta > 0)
                    view.zoom(0.9f); // acercar
                else
                    view.zoom(1.1f); // alejar
            }

            sf::Vector2i mousePos = sf::Mouse::getPosition(window);

            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Middle))
            {
                if (!dragging)
                {
                    dragging = true;
                    lastMousePos = mousePos;
                }
                else
                {
                    sf::Vector2f delta =sf::Vector2f(mousePos.x - lastMousePos.x ,mousePos.y - lastMousePos.y) ;

                    view.move(-delta);

                    lastMousePos = mousePos;
                }
            }
            else
            {
                dragging = false;
            }
        }

        window.setView(view);
        window.clear();

        // dibujar cuerpos aquí
        for (size_t i = 0; i < bodies.size(); ++i)
        {
            for (size_t j = i + 1; j < bodies.size(); ++j)
            {

                if (isColliding(bodies[i], bodies[j]))
                {
                    // std::cout << "Choque" << "\n";

                    if (bodymerge_option)
                    {
                        bodies.push_back(mergeBodies(bodies[i], bodies[j]));
                        if (i > j)
                        {
                            bodies.erase(bodies.begin() + i);
                            bodies.erase(bodies.begin() + j);
                        }
                        else
                        {
                            bodies.erase(bodies.begin() + j);
                            bodies.erase(bodies.begin() + i);
                        }
                    }
                }
                else
                {
                    sf::Vector2f gForce = calcGravitationalForce(bodies[i], bodies[j]);
                    bodies[i].applyForce(gForce);
                    bodies[j].applyForce(-gForce);
                }
            }
            bodies[i].update(dt);
            bodies[i].draw(window);
            // for (auto n : bodies )
            // {
            //     std::cout << n.getName() << "\n";
            // }
        }

        window.display();
    }

    return 0;
}