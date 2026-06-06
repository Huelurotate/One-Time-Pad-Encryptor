#pragma once

#include <SFML/Graphics.hpp>

class TextBox
{
    private:
        sf::RectangleShape shape;
        sf::RectangleShape cursor;
        
        sf::String text = "";
        sf::Text text_widget;
        
        float scroll_offset = 0.f;
        sf::Vector2f text_position;
        
        bool focused = false;
        bool pressed_on_release = false;
        
        bool cursor_visible = true;
        float cursor_timer = 0.f;
        static constexpr float CURSOR_BLINK_TIME = 0.5f;
        
        void update_cursor();
        
    public:
        TextBox(sf::Vector2f size,
                sf::Vector2f position,
                const sf::Font& font,
                unsigned short text_size);
                
        void render(sf::RenderWindow& main_window);
        void update(sf::RenderWindow& main_window, float time);
        
        void single_character_enter(char32_t character);
        void set_text(const std::string& new_text);
        void update_visible_text();
        
        const sf::String& get_text() const;
        bool is_focused() const;
};