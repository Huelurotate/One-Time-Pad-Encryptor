#include <fstream>

#include "decrypt_menu.hpp"

DecryptMenu::DecryptMenu()
{
    if(!text_font.openFromFile("../fonts/roboto-bold.ttf"))
        throw std::runtime_error("Failed to load font.");
    if(!filepath_font.openFromFile("../fonts/roboto-light.ttf"))
        throw std::runtime_error("Failed to load font.");

    back_button = std::make_unique<Button>
    (
        BACK_BUTTON_SIZE,
        BACK_BUTTON_POS,
        text_font,
        BUTTON_TEXT_SIZE,
        "<"
    );    

    file_text_box = std::make_unique<TextBox>
    (
        TEXT_BOX_SIZE,
        FILE_TXT_BOX_POS,
        filepath_font,
        TEXT_SIZE
    );

    key_text_box = std::make_unique<TextBox>
    (
        TEXT_BOX_SIZE,
        KEY_TXT_BOX_POS,
        filepath_font,
        TEXT_SIZE
    );

    file_browse_button = std::make_unique<Button>
    (
        DEC_BROWSE_BUTTON_SIZE,
        DEC_BROWSE_BUTTON_POS,
        text_font,
        BUTTON_TEXT_SIZE,
        "Browse"
    );    

    key_browse_button = std::make_unique<Button>
    (
        KEY_BROWSE_BUTTON_SIZE,
        KEY_BROWSE_BUTTON_POS,
        text_font,
        BUTTON_TEXT_SIZE,
        "Browse"
    );    

    decrypt_button = std::make_unique<Button>
    (
        DEC_BUTTON_SIZE,
        DEC_BUTTON_POS,
        text_font,
        BUTTON_TEXT_SIZE,
        "Decrypt"
    );    
    
    title_widget = std::make_unique<sf::Text>
    (
        text_font,
        "DECRYPT",
        TEXT_SIZE
    );

    dec_message_widget = std::make_unique<sf::Text>
    (
        text_font,
        "Enter the path to your file:",
        TEXT_SIZE
    );
    
    key_message_widget = std::make_unique<sf::Text>
    (
        text_font,
        "Enter key filepath:",
        TEXT_SIZE
    );
    
    status_text = std::make_unique<sf::Text>
    (
        text_font,
        "",
        STATUS_TEXT_SIZE
    );
    
    set_text_positions();
}

void DecryptMenu::render(sf::RenderWindow& main_window)
{
    main_window.draw(*title_widget);

    main_window.draw(*dec_message_widget);
    file_text_box->render(main_window);
    main_window.draw(*key_message_widget);
    key_text_box->render(main_window);

    file_browse_button->render(main_window);
    key_browse_button->render(main_window);
    decrypt_button->render(main_window);
    back_button->render(main_window);

    main_window.draw(*status_text);
}

bool DecryptMenu::update(sf::RenderWindow& main_window, float delta_time)
{
    back_button->update(main_window);
    
    file_text_box->update(main_window, delta_time);
    key_text_box->update(main_window, delta_time);

    file_browse_button->update(main_window);
    key_browse_button->update(main_window);

    decrypt_button->update(main_window);

    if(back_button->is_pressed())
        return true;

    if(file_browse_button->is_pressed())
        file_text_box->set_text(open_file_dialog(ENC_FILES));

    if(key_browse_button->is_pressed())
        key_text_box->set_text(open_file_dialog(KEY_FILES));

    if(decrypt_button->is_pressed())
        decrypt();

    return false;
}

void DecryptMenu::handle_text_entered(char32_t character)
{
    file_text_box->single_character_enter(character);
    key_text_box->single_character_enter(character);
}

void DecryptMenu::set_text_positions()
{
    auto title_bounds = title_widget->getLocalBounds();
    
    title_widget->setOrigin(title_bounds.getCenter());
    title_widget->setPosition(TITLE_POS);
    
    dec_message_widget->setPosition(DEC_MESSAGE_POS);
    key_message_widget->setPosition(KEY_MESSAGE_POS);
    
    status_text->setPosition(STATUS_TEXT_POS);
}

void DecryptMenu::decrypt()
{
    if(!validate_encrypted_file())
    {
        set_error("Encrypted file not found.");
        return;
    }

    if(!validate_key_file())
    {
        set_error("Key file invalid.");
        return;
    }

    auto encrypted_data =
        read_binary_file(file_text_box->get_text().toAnsiString());

    auto key_data =
        read_binary_file(key_text_box->get_text().toAnsiString());

    auto decrypted_data = xor_data(encrypted_data, key_data);

    write_binary_file
    (
        make_decrypted_filename(file_text_box->get_text().toAnsiString()),
        decrypted_data
    );

    set_success("Decryption successful.");
}

std::vector<std::uint8_t> DecryptMenu::xor_data
(
    const std::vector<std::uint8_t>& file,
    const std::vector<std::uint8_t>& key
)
{
    if(key.size() < file.size())
    {
        set_error("Key file is smaller than input file.");
        return {};
    }
    
    std::vector<std::uint8_t> result(file.size());

    for(std::size_t i = 0; i < file.size(); ++i)
        result[i] = file[i] ^ key[i];

    return result;
}

std::string DecryptMenu::make_decrypted_filename
                        (const std::string& encrypted_path)
{
    std::string result = encrypted_path;

    auto pos = result.rfind(".enc");

    if(pos != std::string::npos)
        result.erase(pos);

    return result;
}

std::vector<std::uint8_t> DecryptMenu::read_binary_file(const std::string& path)
{
    std::ifstream file(path, std::ios::binary);

    if(!file)
    {
        set_error("Failed to open the file.");
        return {};
    }

    return std::vector<std::uint8_t>
    (
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );
}

void DecryptMenu::write_binary_file(const std::string& path, 
    const std::vector<std::uint8_t>& data)
{
    std::ofstream file(path, std::ios::binary);

    if(!file)
    {
        set_error("Failed to open the file.");
        return;
    }

    file.write(reinterpret_cast<const char*>(data.data()), data.size());
}

bool DecryptMenu::validate_encrypted_file() const
{
    std::string path = file_text_box->get_text().toAnsiString();

    if(path.empty())
        return false;

    std::ifstream file(path, std::ios::binary);

    return file.is_open();
}

bool DecryptMenu::validate_key_file() const
{
    std::string key_path = key_text_box->get_text().toAnsiString();

    if(key_path.empty())
        return false;

    std::ifstream key_file(key_path, std::ios::binary);

    if(!key_file)
        return false;

    std::ifstream input_file
    (
        file_text_box->get_text().toAnsiString(),
        std::ios::binary
    );

    if(!input_file)
        return false;

    key_file.seekg(0, std::ios::end);
    input_file.seekg(0, std::ios::end);

    auto key_size = key_file.tellg();
    auto input_size = input_file.tellg();

    return key_size >= input_size;
}

void DecryptMenu::set_status_message(const std::string& message)
{
    status_text->setString(message);
}

void DecryptMenu::set_success(const std::string& message)
{
    status_text->setFillColor(sf::Color::Green);
    status_text->setString(message);
}

void DecryptMenu::set_error(const std::string& message)
{
    status_text->setFillColor(sf::Color::Red);
    status_text->setString(message);
}