#include <iostream>
#include <SFML/Graphics.hpp>

int main()
{
    sf::Texture image_texture;
    // std::cout << "Working dir: " << std::filesystem::current_path() << std::endl;
    if (!image_texture.loadFromFile("assets/SFML_logo.png"))
    {
        std::cout << "ERROR::IMAGE::INITTEXTURE::Could not load texture.\n";
    }
    
    image_texture.setSmooth(true);

    sf::Sprite image_sprite(image_texture);
    image_sprite.setOrigin({ 126, 4.5 });
    image_sprite.setPosition({ 640 , 360 });
    image_sprite.setScale({ 2.0, 2.0 });
    
    sf::RenderWindow window(
        sf::VideoMode({ 1280, 720 }),
        "My SFML Project"
    );

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        window.clear();
        window.draw(image_sprite);
        window.display();
    }

    return 0;
}
