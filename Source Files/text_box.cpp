#include "text_box.hpp"

TextBox::TextBox(sf::Vector2f size,
                sf::Vector2f position,
                const sf::Font& font,
                unsigned short text_size) :
    text_widget(font, text, text_size)
{
    shape.setSize(size);
    shape.setPosition(position);
    
    shape.setOutlineThickness(-2.f);
    shape.setFillColor(sf::Color(45, 45, 45));
    shape.setOutlineColor(sf::Color(50, 50, 50));
    
    text_position = {position.x + 10.f, position.y + 3.f};
    text_widget.setPosition(text_position);
    
    cursor.setSize({2.f, static_cast<float>(text_size)});
    cursor.setFillColor(sf::Color::White);
}

void TextBox::render(sf::RenderWindow& main_window)
{
    main_window.draw(shape);
    main_window.draw(text_widget);
    
    if(focused && cursor_visible)
        main_window.draw(cursor);
}

void TextBox::update(sf::RenderWindow& main_window, float time)
{
    auto mouse_position = sf::Vector2f(sf::Mouse::getPosition(main_window));
    
    bool hovering = shape.getGlobalBounds().contains(mouse_position);
    
    bool mouse_pressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
    
    if(!mouse_pressed && pressed_on_release)
        focused = hovering;
    
    pressed_on_release = mouse_pressed;
    
    if(focused)
    {
        shape.setOutlineColor(sf::Color::White);
        
        cursor_timer += time;
        if(cursor_timer >= CURSOR_BLINK_TIME)
        {
            cursor_visible = !cursor_visible;
            cursor_timer = 0.f;
        }
    }
    else
    {
        shape.setOutlineColor(sf::Color(50, 50, 50));
        
        cursor_visible = false;
        cursor_timer = 0.f;
    }
    
    update_cursor();
}

void TextBox::update_cursor()
{
    auto text_bounds = text_widget.getGlobalBounds();
    
    cursor.setPosition
    (
        {
            text_bounds.position.x + text_bounds.size.x + 3.f,
            text_bounds.position.y
        }
    );
}

void TextBox::single_character_enter(char32_t character)
{
    if(!focused)
        return;
        
    if(character == U'\b')
    {
        if(text.getSize() > 0)
            text.erase(text.getSize() - 1, 1);
    }
    else if(character >= 32)
        text += character;
    
    update_visible_text();
}

void TextBox::update_visible_text()
{
    sf::String visible_text = text;

    text_widget.setString(visible_text);

    float available_width = shape.getSize().x - 20.f;

    while(text_widget.getLocalBounds().size.x > available_width &&
          visible_text.getSize() > 0)
    {
        visible_text.erase(0, 1);
        text_widget.setString(visible_text);
    }
}

void TextBox::set_text(const std::string& new_text)
{
    text = new_text;
    update_visible_text();
}

const sf::String& TextBox::get_text() const
{
    return text;
}

bool TextBox::is_focused() const
{
    return focused;
}