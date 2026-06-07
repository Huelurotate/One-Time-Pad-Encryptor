#pragma once

#include <SFML/Graphics.hpp>

class Button
{
    private:
        sf::RectangleShape shape;
        
        unsigned short text_size;
        sf::Text text_widget;
        
        bool pressed = false;
        bool pressed_on_release = false;
        
        void center_text();
    public:
        Button(sf::Vector2f size, 
               sf::Vector2f position,
               const sf::Font& font,
               unsigned short text_size,
               const std::string& text);
        
        void render(sf::RenderWindow& main_window);
        void update(sf::RenderWindow& main_window);
        
        bool is_pressed() const;
};