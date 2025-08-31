#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <vector>

// Helper function: bounce and move a shape in 2D
void moveAndBounce(sf::Shape& shape, sf::Vector2f& vel, int wWidth, int wHeight) {
    shape.move(vel);
    sf::Vector2f pos = shape.getPosition();

    // For circle, use radius; for rectangle, use size
    float width = 0, height = 0;
    if (auto c = dynamic_cast<sf::CircleShape*>(&shape)) {
        width = height = c->getRadius() * 2;
    }
    else if (auto r = dynamic_cast<sf::RectangleShape*>(&shape)) {
        width = r->getSize().x;
        height = r->getSize().y;
    }

    // Bounce horizontally
    if (pos.x < 0) {
        vel.x = -vel.x;
        shape.setPosition(0, pos.y);
    }
    else if (pos.x + width > wWidth) {
        vel.x = -vel.x;
        shape.setPosition(wWidth - width, pos.y);
    }
    // Bounce vertically
    if (pos.y < 0) {
        vel.y = -vel.y;
        shape.setPosition(pos.x, 0);
    }
    else if (pos.y + height > wHeight) {
        vel.y = -vel.y;
        shape.setPosition(pos.x, wHeight - height);
    }
}

int main()
{
    const int wWidth = 800;
    const int wHeight = 600;
    sf::RenderWindow window(sf::VideoMode(wWidth, wHeight), "SFML All Shapes Moving");

    // Normal circle
    sf::CircleShape circle(50.f);
    circle.setFillColor(sf::Color::Green);
    circle.setPosition(wWidth / 2.f - 50.f, wHeight / 2.f - 50.f);

    // Rectangle, normally declared
    float rx = 200;
    float ry = 300;
    sf::RectangleShape rect(sf::Vector2f(rx, ry));
    rect.setPosition(100, 5);
    rect.setFillColor(sf::Color::Blue);
    rect.setOutlineColor(sf::Color::Red);
    rect.setOutlineThickness(5.f);

    // Vector of shared_ptr shapes
    std::vector<std::shared_ptr<sf::Shape>> shapes;
    auto circle0 = std::make_shared<sf::CircleShape>(50);
    circle0->setPosition(100, 100);
    circle0->setFillColor(sf::Color::Magenta);

    auto circle1 = std::make_shared<sf::CircleShape>(70);
    circle1->setPosition(600, 400);
    circle1->setFillColor(sf::Color::Blue);

    auto circle2 = std::make_shared<sf::CircleShape>(30);
    circle2->setPosition(550, 500);
    circle2->setFillColor(sf::Color::Green);

    auto rect0 = std::make_shared<sf::RectangleShape>(sf::Vector2f(30, 20));
    rect0->setPosition(500, 200);
    rect0->setFillColor(sf::Color::Red);

    auto rect1 = std::make_shared<sf::RectangleShape>(sf::Vector2f(30, 50));
    rect1->setPosition(150, 300);
    rect1->setFillColor(sf::Color::White);

    auto square = std::make_shared<sf::RectangleShape>(sf::Vector2f(40, 40));
    square->setPosition(500, 400);
    square->setFillColor(sf::Color::Cyan);

    shapes.push_back(circle0);
    shapes.push_back(circle2);
    shapes.push_back(circle1);
    shapes.push_back(rect0);
    shapes.push_back(rect1);
    shapes.push_back(square);

    // One velocity controller for each shape (including the main circle and rect)
    std::vector<sf::Vector2f> velocities(shapes.size(), sf::Vector2f(0.05f, 0.05f));
    sf::Vector2f circleVel(0.07f, 0.07f);
    sf::Vector2f rectVel(0.09f, 0.09f);

    // Font loading for text (optional, comment out if no font file)
    sf::Font myFont;
    bool fontLoaded = myFont.loadFromFile("fonts/arial.ttf");
    sf::Text text;
    if (fontLoaded) {
        text.setFont(myFont);
        text.setString("Sample Text");
        text.setCharacterSize(30);
        text.setFillColor(sf::Color::White);
        text.setPosition(10.f, wHeight - 40.f);
    }

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape)
                    window.close();
                if (event.key.code == sf::Keyboard::X) {
                    // Reverse all velocities on X key
                    for (auto& v : velocities) v *= -1.0f;
                    circleVel *= -1.0f;
                    rectVel *= -1.0f;
                }
            }
        }

        // Move and bounce the main circle
        moveAndBounce(circle, circleVel, wWidth, wHeight);
        // Move and bounce the normal rectangle
        moveAndBounce(rect, rectVel, wWidth, wHeight);

        // Move and bounce each shape in the vector
        for (std::size_t i = 0; i < shapes.size(); ++i) {
            moveAndBounce(*shapes[i], velocities[i], wWidth, wHeight);
        }

        // Optionally rotate the large rectangle
        rect.rotate(0.1f);

        // Render everything
        window.clear();
        window.draw(circle);
        window.draw(rect);
        if (fontLoaded) window.draw(text);
        for (auto& shape : shapes)
            window.draw(*shape);
        window.display();
    }

    return 0;
} 

