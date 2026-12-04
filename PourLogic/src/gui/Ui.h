#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

//colors shared by every screen
namespace Colors{
    inline const sf::Color BACKGROUND(252, 246, 236);
    inline const sf::Color HUD_BACKGROUND(255, 252, 246);
    inline const sf::Color INK(34, 34, 34);
    inline const sf::Color GREY(140, 140, 140);
    inline const sf::Color WHITE(255, 255, 255);
    inline const sf::Color HOVER_YELLOW(255, 214, 79);
    inline const sf::Color SELECT_YELLOW(242, 183, 5);
    inline const sf::Color INVALID_RED(214, 40, 40);
    inline const sf::Color OK_GREEN(42, 157, 143);
    inline const sf::Color COMPLETE_GREEN(63, 174, 90);
    inline const sf::Color DISABLED_FILL(232, 228, 220);
    inline const sf::Color NEXT_STEP_FILL(223, 243, 239);
    inline const sf::Color STEP_HOVER_FILL(255, 243, 205);
}

//drawing helpers (text, boxes, buttons, clicks). knows nothing about the game
class Ui{
    public:
    enum class Font{ Regular, Bold, Italic };
    enum class Align{ Left, Center };

    explicit Ui(sf::RenderWindow& window);

    //call once per frame
    void beginFrame(std::optional<sf::Vector2f> click, sf::Vector2f mouse);
    //true while a popup is open, so nothing reacts to the mouse
    void setBlocked(bool blocked);

    //true if clicked this frame
    bool clicked(sf::FloatRect box);
    bool hovered(sf::FloatRect box) const;
    //draws a button, true if clicked
    bool button(sf::FloatRect box, const std::string& label, bool active = false,
                bool enabled = true, unsigned int size = 18);

    //pos.y = middle of the text
    void text(const std::string& str, Font font, unsigned int size, sf::Vector2f pos,
              sf::Color color, Align align = Align::Left);
    void roundedRect(sf::FloatRect box, float radius, sf::Color fill,
                     sf::Color outline, float thickness);
    void rect(sf::FloatRect box, sf::Color fill, sf::Color outline = sf::Color::Transparent,
              float thickness = 0.f);
    //darkens the screen behind popups
    void dim();

    private:
    sf::RenderWindow& window;
    sf::Font regularFont;
    sf::Font boldFont;
    sf::Font italicFont;
    std::optional<sf::Vector2f> click;
    sf::Vector2f mouse;
    bool blocked = false;

    const sf::Font& getFont(Font font) const;
};
