#pragma once

#include <SFML/Graphics.hpp>
#include "button.hpp"

enum class MenuResultState
{
    None,
    Encrypt,
    Decrypt,
    Info,
    Quit
};

class MainMenu
{
    private:
        const sf::Vector2f ENCRYPT_BUTTON_SIZE = {300.f, 120.f};
        const sf::Vector2f ENCRYPT_BUTTON_POS = {450.f, 200.f};
        
        const sf::Vector2f DECRYPT_BUTTON_SIZE = {300.f, 120.f};
        const sf::Vector2f DECRYPT_BUTTON_POS = {450.f, 360.f};
        
        const sf::Vector2f INFO_BUTTON_SIZE = {300.f, 120.f};
        const sf::Vector2f INFO_BUTTON_POS = {450.f, 520.f};
    
        const sf::Vector2f QUIT_BUTTON_SIZE = {300.f, 120.f};
        const sf::Vector2f QUIT_BUTTON_POS = {450.f, 690.f};
        
        const sf::Vector2f TITLE_POS = {600.f, 105.f};
        
        std::unique_ptr<Button> encrypt_button;
        std::unique_ptr<Button> decrypt_button;
        std::unique_ptr<Button> info_button;
        std::unique_ptr<Button> quit_button;
        
        static constexpr unsigned short TITLE_TEXT_SIZE = 80;
        static constexpr unsigned short BUTTON_TEXT_SIZE = 60;
        const std::string title_text = "One-Time Pad Encryptor";
        std::unique_ptr<sf::Text> main_menu_title;
        sf::Font text_font;
    public:
        MainMenu(sf::RenderWindow& main_window);
        void render(sf::RenderWindow& main_window);
        MenuResultState update(sf::RenderWindow& main_window);
        void set_title_text_pos();
};