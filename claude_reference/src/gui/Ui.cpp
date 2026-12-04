#include "Ui.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace{
    //fonts live in assets/fonts; try a few folders so it runs from the IDE or the build folder
    void openFont(sf::Font& font, const std::string& fileName){
        const std::string folders[] = {"assets/fonts/", "../assets/fonts/", "../../assets/fonts/"};
        for(const std::string& folder : folders){
            if(font.openFromFile(folder + fileName)){
                return;
            }
        }
        throw std::runtime_error("could not find font " + fileName + " (is the assets folder next to the exe?)");
    }
}

Ui::Ui(sf::RenderWindow& window)
: window(window) {
    openFont(regularFont, "DejaVuSans.ttf");
    openFont(boldFont, "DejaVuSans-Bold.ttf");
    openFont(italicFont, "DejaVuSans-Oblique.ttf");
}

void Ui::beginFrame(std::optional<sf::Vector2f> click, sf::Vector2f mouse){
    this->click = click;
    this->mouse = mouse;
    blocked = false;
}

void Ui::setBlocked(bool blocked){
    this->blocked = blocked;
}

bool Ui::clicked(sf::FloatRect box){
    if(blocked || !click || !box.contains(*click)){
        return false;
    }
    click.reset();
    return true;
}

bool Ui::hovered(sf::FloatRect box) const{
    return !blocked && box.contains(mouse);
}

bool Ui::button(sf::FloatRect box, const std::string& label, bool active, bool enabled, unsigned int size){
    sf::Color fill = Colors::WHITE;
    if(!enabled){
        fill = Colors::DISABLED_FILL;
    }
    else if(active || hovered(box)){
        fill = Colors::HOVER_YELLOW;
    }
    roundedRect(box, 8.f, fill, enabled ? Colors::INK : Colors::GREY, 2.f);
    sf::Vector2f center(box.position.x + box.size.x / 2.f, box.position.y + box.size.y / 2.f);
    text(label, Font::Bold, size, center, enabled ? Colors::INK : Colors::GREY, Align::Center);
    return enabled && clicked(box);
}

void Ui::text(const std::string& str, Font font, unsigned int size, sf::Vector2f pos,
              sf::Color color, Align align){
    const sf::Font& chosen = getFont(font);
    sf::Text label(chosen, sf::String::fromUtf8(str.begin(), str.end()), size);
    label.setFillColor(color);
    sf::FloatRect bounds = label.getLocalBounds();
    //center on capital-letter height so every line sits the same way
    sf::Text reference(chosen, "H", size);
    sf::FloatRect capBounds = reference.getLocalBounds();
    float originX = bounds.position.x;
    if(align == Align::Center){
        originX += bounds.size.x / 2.f;
    }
    float originY = capBounds.position.y + capBounds.size.y / 2.f;
    label.setOrigin({std::round(originX), std::round(originY)});
    label.setPosition({std::round(pos.x), std::round(pos.y)});
    window.draw(label);
}

//SFML has no rounded rectangle, so build one from 4 quarter circles
void Ui::roundedRect(sf::FloatRect box, float radius, sf::Color fill,
                     sf::Color outline, float thickness){
    const int pointsPerCorner = 10;
    const float pi = 3.14159265f;
    radius = std::min(radius, std::min(box.size.x, box.size.y) / 2.f);
    float left = box.position.x;
    float top = box.position.y;
    float right = left + box.size.x;
    float bottom = top + box.size.y;
    //corner centers clockwise from top-right, with the angle each arc starts at
    const sf::Vector2f centers[4] = {
        {right - radius, top + radius},
        {right - radius, bottom - radius},
        {left + radius, bottom - radius},
        {left + radius, top + radius},
    };
    const float startAngles[4] = {-90.f, 0.f, 90.f, 180.f};

    sf::ConvexShape shape(pointsPerCorner * 4);
    for(int corner = 0; corner < 4; corner++){
        for(int k = 0; k < pointsPerCorner; k++){
            float degrees = startAngles[corner] + 90.f * k / (pointsPerCorner - 1);
            float radians = degrees * pi / 180.f;
            sf::Vector2f point(centers[corner].x + radius * std::cos(radians),
                               centers[corner].y + radius * std::sin(radians));
            shape.setPoint(corner * pointsPerCorner + k, point);
        }
    }
    shape.setFillColor(fill);
    shape.setOutlineColor(outline);
    shape.setOutlineThickness(thickness);
    window.draw(shape);
}

void Ui::rect(sf::FloatRect box, sf::Color fill, sf::Color outline, float thickness){
    sf::RectangleShape shape(box.size);
    shape.setPosition(box.position);
    shape.setFillColor(fill);
    shape.setOutlineColor(outline);
    shape.setOutlineThickness(thickness);
    window.draw(shape);
}

void Ui::dim(){
    sf::Vector2f size(window.getSize());
    rect({{0.f, 0.f}, size}, sf::Color(0, 0, 0, 110));
}

const sf::Font& Ui::getFont(Font font) const{
    switch(font){
        case Font::Bold:   return boldFont;
        case Font::Italic: return italicFont;
        default:           return regularFont;
    }
}
