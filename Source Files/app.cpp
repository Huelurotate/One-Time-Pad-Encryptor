#include "app.hpp"

App::App() : 
    window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), WINDOW_TITLE),
    main_menu(window) 
{
    window.setFramerateLimit(60);
    
    if(icon.loadFromFile("../assets/icon.png"))
        window.setIcon(icon);
}

void App::process_events()
{
    while(auto event = window.pollEvent())
    {
        if(event->is<sf::Event::Closed>())
            window.close();
            
        if(const auto* textEntered = 
           event->getIf<sf::Event::TextEntered>())
        {
           switch(current_app_state)
           {
               case AppState::EncryptMenu:
                   encrypt_menu.handle_text_entered(textEntered->unicode);
                   break;
       
            //    case AppState::DecryptMenu:
            //        decrypt_menu.handle_text_entered(
            //            textEntered->unicode
            //        );
            //        break;
       
               default:
                   break;
           }
        }
    }
}

void App::render()
{
    window.clear(sf::Color(54, 69, 79));
    
    switch(current_app_state)
    {
        case AppState::MainMenu:
            main_menu.render(window);
            break;
        case AppState::EncryptMenu:
            encrypt_menu.render(window);
            break;
        case AppState::DecryptMenu:
            break;
        case AppState::InfoScreen:
            info_screen.render(window);
            break;
    }
    
    window.display();
}

void App::update(float frame_time)
{
    switch(current_app_state)
    {
        case AppState::MainMenu:
        {
            auto result_app_state = main_menu.update(window);
            
            switch(result_app_state)
            {
                case MenuResultState::Encrypt:
                    current_app_state = AppState::EncryptMenu;
                    break;
                case MenuResultState::Decrypt:
                    current_app_state = AppState::DecryptMenu;
                    break;
                case MenuResultState::Info:
                    current_app_state = AppState::InfoScreen;
                    break;
                case MenuResultState::Quit:
                    window.close();
                    break;
                default:
                    break;
            }
            
            break;
        }
            break;
        case AppState::EncryptMenu:
        {
            if(encrypt_menu.update(window, frame_time))
                current_app_state = AppState::MainMenu;
            break;
        }
        case AppState::DecryptMenu:
            break;
        case AppState::InfoScreen:
        {
            if(info_screen.update(window)) // Проверяем нажата ли кнопка "назад"
                current_app_state = AppState::MainMenu;
            break;
        }
    }
}

void App::run()
{
    while(window.isOpen())
    {
        float frame_time = clock.restart().asSeconds();
        
        process_events();
        update(frame_time);
        render();
    }
}