#include "encrypt_menu.hpp"

EncryptMenu::EncryptMenu() 
{
    if(!text_font.openFromFile("../fonts/roboto-bold.ttf"))
        throw std::runtime_error("Failed to load the font.");
    if(!filepath_font.openFromFile("../fonts/roboto-light.ttf"))
        throw std::runtime_error("Failed to load the font.");
    
    back_button = std::make_unique<Button>
    (
        BACK_BUTTON_SIZE,
        BACK_BUTTON_POS,
        text_font,
        BUTTON_TEXT_SIZE,
        "<"
    );
    
    encrypt_text_box = std::make_unique<TextBox>
    (
        TEXT_BOX_SIZE,
        ENC_TXT_BOX_POS,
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
    
    browse_button_enc = std::make_unique<Button>
    (
        ENC_BROWSE_BUTTON_SIZE,
        ENC_BROWSE_BUTTON_POS,
        text_font,
        BUTTON_TEXT_SIZE,
        "Browse"
    );
    
    browse_button_dec = std::make_unique<Button>
    (
        KEY_BROWSE_BUTTON_SIZE,
        KEY_BROWSE_BUTTON_POS,
        text_font,
        BUTTON_TEXT_SIZE,
        "Browse"
    );
    
    generate_button = std::make_unique<Button>
    (
        GEN_BUTTON_SIZE,
        GEN_BUTTON_POS,
        text_font,
        BUTTON_TEXT_SIZE,
        "Generate"
    );
    
    title_widget = std::make_unique<sf::Text>
    (
        text_font,
        "ENCRYPT",
        TEXT_SIZE
    );
    
    enc_message_widget = std::make_unique<sf::Text>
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
    
    encrypt_button = std::make_unique<Button>
    (
        ENC_BUTTON_SIZE,
        ENC_BUTTON_POS,
        text_font,
        BUTTON_TEXT_SIZE,
        "Encrypt"
    );
    
    status_text = std::make_unique<sf::Text>
    (
        text_font,
        status_message,
        STATUS_TEXT_SIZE
    );
    
    set_text_positions();
}

void EncryptMenu::render(sf::RenderWindow& main_window) 
{
    back_button->render(main_window);
    
    encrypt_text_box->render(main_window);
    key_text_box->render(main_window);
    
    browse_button_enc->render(main_window);
    browse_button_dec->render(main_window);
    generate_button->render(main_window);
    encrypt_button->render(main_window);
    
    main_window.draw(*title_widget);
    main_window.draw(*enc_message_widget);
    main_window.draw(*key_message_widget);
    main_window.draw(*status_text);
}

bool EncryptMenu::update(sf::RenderWindow& main_window, float delta_time)
{
    back_button->update(main_window);

    encrypt_text_box->update(main_window, delta_time);
    key_text_box->update(main_window, delta_time);

    browse_button_enc->update(main_window);
    browse_button_dec->update(main_window);
    generate_button->update(main_window);
    encrypt_button->update(main_window);

    if(back_button->is_pressed())
        return true;
    
    if(browse_button_enc->is_pressed())
        encrypt_text_box->set_text(open_file_dialog(ALL_FILES));

    if(browse_button_dec->is_pressed())
        key_text_box->set_text(open_file_dialog(KEY_FILES));

    if(generate_button->is_pressed())
        generate_key_file();

    if(encrypt_button->is_pressed())
    {
        try{
            encrypt();
        }
        catch(const std::exception& exception){
            set_error(exception.what());
        }
    }
    
    return false;
}

void EncryptMenu::handle_text_entered(char32_t character)
{
    if(encrypt_text_box->is_focused())
        encrypt_text_box->single_character_enter(character);
        
    if(key_text_box->is_focused())
        key_text_box->single_character_enter(character);
}

std::string open_file_dialog(const char* available_files)
{
    char filename[MAX_PATH] = {0};

    OPENFILENAMEA ofn;
    ZeroMemory(&ofn, sizeof(ofn));

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;

    ofn.lpstrFilter = available_files;
    ofn.nFilterIndex = 1;

    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

    if (GetOpenFileNameA(&ofn))
        return std::string(filename);

    return "";
}

void EncryptMenu::set_text_positions()
{
    auto title_bounds = title_widget->getLocalBounds();
    
    title_widget->setOrigin(title_bounds.getCenter());
    title_widget->setPosition(TITLE_POS);
    
    enc_message_widget->setPosition(ENC_MESSAGE_POS);
    key_message_widget->setPosition(KEY_MESSAGE_POS);
    
    status_text->setPosition(STATUS_TEXT_POS);
}

void EncryptMenu::encrypt()
{
    if(!validate_input_file())
    {
        set_error("Input file not found.");
        return;
    }

    if(!validate_key_file())
    {
        set_error("Key file is invalid.");
        return;
    }

    std::string input_path =
        encrypt_text_box->get_text().toAnsiString();

    std::string key_path =
        key_text_box->get_text().toAnsiString();

    auto input_data = read_binary_file(input_path);

    auto key_data = read_binary_file(key_path);

    auto encrypted_data = xor_data(input_data, key_data);

    write_binary_file
    (
        make_encrypted_filename(input_path),
        encrypted_data
    );

    set_success("Encryption successful.");
}

std::vector<std::uint8_t> EncryptMenu::xor_data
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

std::vector<std::uint8_t> EncryptMenu::read_binary_file(const std::string& path)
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

void EncryptMenu::write_binary_file(const std::string& path, 
    const std::vector<std::uint8_t>& data)
{
    std::ofstream file(path, std::ios::binary);

    if(!file)
    {
        set_error("Failed to open the file.");
        return;
    }

    file.write
    (
        reinterpret_cast<const char*>(data.data()),
        data.size()
    );
}

bool EncryptMenu::validate_input_file() const
{
    std::string path = encrypt_text_box->get_text().toAnsiString();

    if(path.empty())
        return false;

    std::ifstream file(path, std::ios::binary);

    return file.is_open();
}

bool EncryptMenu::validate_key_file() const
{
    std::string key_path = key_text_box->get_text().toAnsiString();

    if(key_path.empty())
        return false;

    std::ifstream key_file(key_path, std::ios::binary);

    if(!key_file)
        return false;

    std::ifstream input_file
    (
        encrypt_text_box->get_text().toAnsiString(),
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

void EncryptMenu::generate_key_file()
{
    if(!validate_input_file())
    {
        set_error("Input file not found.");
        return;
    }

    std::string input_path =
        encrypt_text_box->get_text().toAnsiString();

    auto input_data =
        read_binary_file(input_path);

    auto key_data =
        generate_key(input_data.size());

    std::string key_path =
        make_key_filename(input_path);

    write_binary_file
    (
        key_path,
        key_data
    );

    key_text_box->set_text(key_path);

    set_success("Key generated successfully.");
}

std::vector<std::uint8_t> generate_key(std::size_t size)
{
    std::vector<std::uint8_t> key(size);

    std::random_device random_byte;

    for(std::size_t i = 0; i < size; ++i)
        key[i] = static_cast<std::uint8_t>(random_byte());

    return key;
}

std::string make_key_filename(const std::string& input_path)
{
    return input_path + ".key";
}

std::string make_encrypted_filename(const std::string& input_path)
{
    return input_path + ".enc";
}

void EncryptMenu::set_status_message(const std::string& message)
{
    status_message = message;
    status_text->setString(status_message);
}

void EncryptMenu::set_success(const std::string& message)
{
    status_text->setFillColor(sf::Color::Green);
    status_text->setString(message);
}

void EncryptMenu::set_error(const std::string& message)
{
    status_text->setFillColor(sf::Color::Red);
    status_text->setString(message);
}