#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include <SFML/Graphics.hpp>

#include "button.hpp"

class InfoScreen
{
    private:
        const sf::Vector2f INFO_TEXT_POS = {600.f, 390.f};
         
        const sf::Vector2f BACK_BUTTON_POS = {20.f, 20.f};
        const sf::Vector2f BACK_BUTTON_SIZE = {75.f, 75.f};
        
        sf::Font text_font;
        static constexpr unsigned short TEXT_SIZE = 35;
        static constexpr unsigned short BUTTON_TEXT_SIZE = 55;
        
        const std::string TEXT_FILEPATH = "../assets/info_text.txt";
        std::string info_text;
        std::unique_ptr<sf::Text> info_text_widget;
        
        std::unique_ptr<Button> back_button;
    public:
        InfoScreen();
        void render(sf::RenderWindow& main_window);
        bool update(sf::RenderWindow& main_window);
        
        void set_info_text_pos();
        std::string load_text_from_file(const std::string& filepath);
};