#include "button.hpp"

Button::Button(sf::Vector2f size,
               sf::Vector2f position,
               const sf::Font& font,
               unsigned short text_size,
               const std::string& text) :
    text_widget(font, text, text_size)
{
    shape.setSize(size);
    shape.setPosition(position);
    
    shape.setOutlineThickness(-5.f);
    shape.setFillColor(sf::Color(45, 45, 45));
    shape.setOutlineColor(sf::Color(50, 50, 50));
    
    center_text();
}

void Button::render(sf::RenderWindow& main_window)
{
    main_window.draw(shape);
    main_window.draw(text_widget);
}

void Button::update(sf::RenderWindow& main_window)
{
    pressed = false;
    
    auto mouse_position = sf::Vector2f(sf::Mouse::getPosition(main_window));
    
    bool hovering = shape.getGlobalBounds().contains(mouse_position);
    
    bool currently_pressed = hovering && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
    
    if(!currently_pressed && pressed_on_release && hovering)
         pressed = true;
    
    if(hovering)
    {
        shape.setFillColor(sf::Color(50, 50, 50));
        shape.setOutlineColor(sf::Color(55, 55, 55));
    }
    else
    {
        shape.setFillColor(sf::Color(45, 45, 45));
        shape.setOutlineColor(sf::Color(50, 50, 50));
    }
    
    pressed_on_release = currently_pressed;
}

void Button::center_text()
{
    auto text_bounds = text_widget.getLocalBounds();
    auto button_bounds = shape.getGlobalBounds();
    
    text_widget.setOrigin(text_bounds.getCenter());
    text_widget.setPosition(button_bounds.getCenter());
}

bool Button::is_pressed() const
{
    return pressed;
}