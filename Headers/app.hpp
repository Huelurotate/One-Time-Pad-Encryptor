#pragma once

#include <SFML/Graphics.hpp>

#include "main_menu.hpp"
#include "encrypt_menu.hpp"
#include "decrypt_menu.hpp"
#include "info_screen.hpp"

enum class AppState
{
    MainMenu,
    EncryptMenu,
    DecryptMenu,
    InfoScreen
};

class App
{
    private:
        static constexpr unsigned short WINDOW_WIDTH = 1200;
        static constexpr unsigned short WINDOW_HEIGHT = 900;
        const std::string WINDOW_TITLE = "One-Time Pad Encryptor";
        
        sf::RenderWindow window;
        sf::Image icon;
        
        MainMenu main_menu;
        EncryptMenu encrypt_menu;
        DecryptMenu decrypt_menu;
        InfoScreen info_screen;
        
        AppState current_app_state = AppState::MainMenu;
        
        sf::Clock clock;
        
        void process_events();
        void render();
        void update(float frame_time);
    public:
        App();
        void run();
};
