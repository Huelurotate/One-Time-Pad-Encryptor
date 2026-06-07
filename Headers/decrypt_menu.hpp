#pragma once

#include <SFML/Graphics.hpp>

#include <memory>
#include <vector>
#include <cstdint>

#include "button.hpp"
#include "text_box.hpp"
#include "file_dialog.hpp"

class DecryptMenu
{
private:
    std::unique_ptr<Button> back_button;
    const sf::Vector2f BACK_BUTTON_POS = {20.f, 20.f};
    const sf::Vector2f BACK_BUTTON_SIZE = {75.f, 75.f};
    static constexpr unsigned short BUTTON_TEXT_SIZE = 55;
    
    sf::Font text_font;
    static constexpr unsigned short TEXT_SIZE = 55;

    std::unique_ptr<sf::Text> title_widget;
    std::unique_ptr<sf::Text> dec_message_widget;
    std::unique_ptr<sf::Text> key_message_widget;
    const sf::Vector2f TITLE_POS = {600.f, 120.f};
    const sf::Vector2f DEC_MESSAGE_POS = {60.f, 180.f};
    const sf::Vector2f KEY_MESSAGE_POS = {60.f, 430.f};

    sf::Font filepath_font;
    std::unique_ptr<TextBox> file_text_box;
    std::unique_ptr<TextBox> key_text_box;
    const sf::Vector2f TEXT_BOX_SIZE = {820.f, 75.f};
    
    const sf::Vector2f FILE_TXT_BOX_POS = {60.f, 250.f};
    const sf::Vector2f KEY_TXT_BOX_POS = {60.f, 500.f};
    
    std::unique_ptr<Button> file_browse_button;
    const sf::Vector2f DEC_BROWSE_BUTTON_POS = {900.f, 250.f};
    const sf::Vector2f DEC_BROWSE_BUTTON_SIZE = {250.f, 75.f};
        
    std::unique_ptr<Button> key_browse_button;
    const sf::Vector2f KEY_BROWSE_BUTTON_POS = {900.f, 500.f};
    const sf::Vector2f KEY_BROWSE_BUTTON_SIZE = {250.f, 75.f};

    const char* ENC_FILES = "Encrypted Files\0*.enc\0\0";
    const char* KEY_FILES = "Key Files (*.key)\0*.key\0"
                            "Text Files (*.txt)\0*.txt\0\0";
    
    std::unique_ptr<Button> decrypt_button;
    const sf::Vector2f DEC_BUTTON_POS = {450.f, 650.f};
    const sf::Vector2f DEC_BUTTON_SIZE = {300.f, 90.f};
    
    std::unique_ptr<sf::Text> status_text;
    static constexpr unsigned int STATUS_TEXT_SIZE = 35;
    const sf::Vector2f STATUS_TEXT_POS = {50.f, 800.f};

    void set_status_message(const std::string& message);
    void set_error(const std::string& message);
    void set_success(const std::string& message);

    void set_text_positions();
    
    bool validate_encrypted_file() const;
    bool validate_key_file() const;

    void decrypt();

    std::vector<std::uint8_t> xor_data
    (
        const std::vector<std::uint8_t>& file,
        const std::vector<std::uint8_t>& key
    );
    
    std::vector<std::uint8_t> read_binary_file(const std::string& path);

    void write_binary_file
        (const std::string& path, const std::vector<std::uint8_t>& data);

    std::string make_decrypted_filename(const std::string& encrypted_path);

public:
    DecryptMenu();

    void render(sf::RenderWindow& main_window);
    bool update(sf::RenderWindow& main_window,float delta_time);
    void handle_text_entered(char32_t character);
};