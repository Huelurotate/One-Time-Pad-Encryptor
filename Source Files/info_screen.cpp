#include <fstream>
#include <sstream>

#include "info_screen.hpp"

InfoScreen::InfoScreen()
{
    if(!text_font.openFromFile("../fonts/roboto-bold.ttf"))
        throw std::runtime_error("Failed to load the font.");
    
    info_text = load_text_from_file(TEXT_FILEPATH);
        
    back_button = std::make_unique<Button>
    (
        BACK_BUTTON_SIZE,
        BACK_BUTTON_POS,
        text_font,
        BUTTON_TEXT_SIZE,
        "<"
    );
    
    info_text_widget = std::make_unique<sf::Text>
    (
        text_font,
        info_text,
        TEXT_SIZE
    );
    
    set_info_text_pos();
}

void InfoScreen::render(sf::RenderWindow& main_window)
{
    main_window.draw(*info_text_widget);
    back_button->render(main_window);
}

bool InfoScreen::update(sf::RenderWindow& main_window)
{
    back_button->update(main_window);
    
    if(back_button->is_pressed())
        return true;
        
    return false;
}

void InfoScreen::set_info_text_pos()
{
    auto text_bounds = info_text_widget->getLocalBounds();
    
    info_text_widget->setOrigin(text_bounds.getCenter());
    info_text_widget->setPosition(INFO_TEXT_POS);
}

std::string InfoScreen::load_text_from_file(const std::string& filepath)
{
    std::ifstream text_file(filepath);
    
    if(!text_file)
        throw std::runtime_error("Failed to open " + filepath);
        
    std::stringstream buffer;
    
    buffer << text_file.rdbuf();
    
    return buffer.str();
}