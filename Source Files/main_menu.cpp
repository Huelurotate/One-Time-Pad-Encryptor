#include "main_menu.hpp"

MainMenu::MainMenu(sf::RenderWindow& main_window)
{
    if(!text_font.openFromFile("../fonts/roboto-bold.ttf"))
        throw std::runtime_error("Failed to load the font.");
    
    encrypt_button = std::make_unique<Button>
    (
        ENCRYPT_BUTTON_SIZE, 
        ENCRYPT_BUTTON_POS, 
        text_font,
        BUTTON_TEXT_SIZE,
        "ENCRYPT"
    );
    
    decrypt_button = std::make_unique<Button>
    (
        DECRYPT_BUTTON_SIZE, 
        DECRYPT_BUTTON_POS, 
        text_font,
        BUTTON_TEXT_SIZE,
        "DECRYPT"
    );
    
    info_button = std::make_unique<Button>
    (
        INFO_BUTTON_SIZE, 
        INFO_BUTTON_POS, 
        text_font,
        BUTTON_TEXT_SIZE,
        "INFO"
    );
    
    quit_button = std::make_unique<Button>
    (
        QUIT_BUTTON_SIZE, 
        QUIT_BUTTON_POS, 
        text_font,
        BUTTON_TEXT_SIZE,
        "QUIT"
    );
    
    main_menu_title = std::make_unique<sf::Text>
    (
        text_font,
        title_text,
        TITLE_TEXT_SIZE
    );
    
    set_title_text_pos();
}

void MainMenu::render(sf::RenderWindow& main_window)
{
    main_window.draw(*main_menu_title);
    encrypt_button->render(main_window);
    decrypt_button->render(main_window);
    info_button->render(main_window);
    quit_button->render(main_window);
}

MenuResultState MainMenu::update(sf::RenderWindow& main_window)
{
    encrypt_button->update(main_window);
    decrypt_button->update(main_window);
    info_button->update(main_window);
    quit_button->update(main_window);
    
    if(encrypt_button->is_pressed())
        return MenuResultState::Encrypt;
    else if(decrypt_button->is_pressed())
        return MenuResultState::Decrypt;
    else if(info_button->is_pressed())
        return MenuResultState::Info;
    else if(quit_button->is_pressed())
        return MenuResultState::Quit;
        
    return MenuResultState::None;
}

void MainMenu::set_title_text_pos()
{
    auto text_bounds = main_menu_title->getLocalBounds();
    
    main_menu_title->setOrigin(text_bounds.getCenter());
    main_menu_title->setPosition(TITLE_POS);
}