/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** IGraphic.hpp
*/

#ifndef IGRAPHIC_H
    #define IGRAPHIC_H

#include <cstddef>
#include <cstdint>
#include <memory>
#include <queue>
#include <vector>
#include <string>

    #define FILL_PADDING 1

namespace arcade {

    struct rgb {
        std::uint8_t r = 0;
        std::uint8_t g = 0;
        std::uint8_t b = 0;
        std::uint8_t a = 255;

        bool operator==(const rgb& v) {return this->r == v.r && this->g == v.g && this->b == v.b && this->a == v.a;}
        bool operator!=(const rgb& v) {return this->r != v.r || this->g != v.g || this->b != v.b || this->a != v.a;}
    };

    struct vector2f {
        float x = 0.0f;
        float y = 0.0f;

        vector2f operator-() const {return {-x, -y};};
        vector2f operator*(float f) const {return {x * f, y * f};}
        vector2f operator*(const vector2f& v) const {return {x * v.x, y * v.y};}
        vector2f operator/(float f) const {return {x / f, y / f};}
        vector2f operator/(const vector2f& v) const {return {x / v.x, y / v.y};}
        vector2f operator+(float f) const {return {x + f, y + f};}
        vector2f operator+(const vector2f& v) const {return {x + v.x, y + v.y};}
        vector2f& operator+=(const vector2f& v) {x += v.x; y += v.y; return *this;}
    };

    enum class EventType {
        None,
        Quit,
        Key,
        MouseLeft,
        MouseRight,
    };

    enum class EventModifier {
        None,
        Shift,
        Ctrl,
        Double,
    };

    struct Event {
        arcade::EventType type = arcade::EventType::None;
        arcade::EventModifier modifier = arcade::EventModifier::None;
        bool status = false; // Pressed = true, Released = false
        char key = '\0'; // Used by key
        float x = 0.0f; // Used by MousseLeft & MousseRigth
        float y = 0.0f; // Used by MousseLeft & MousseRigth
    };

    class IGraphic {
        public:
            virtual void open(const std::size_t width = 800, const std::size_t height = 600, std::string title = "Arcade") = 0;
            virtual void close() = 0;
            virtual std::queue<arcade::Event> listen() const = 0;
            virtual void clear() const = 0;
            virtual void update() = 0;
            virtual bool isOpen() const noexcept = 0;

            virtual float pixelToPercentageWidth(std::size_t pixel) const noexcept = 0;
            virtual float pixelToPercentageHeight(std::size_t pixel) const noexcept = 0;
            virtual std::size_t percentageToPixelWidth(float percentage) const noexcept = 0;
            virtual std::size_t percentageToPixelHeight(float percentage) const noexcept = 0;

            virtual void drawLine(arcade::vector2f pos, float length, arcade::rgb color = {0, 0, 0, 0}, float angle = 0.0f) const = 0;
            virtual void drawRectangle(arcade::vector2f pos, arcade::vector2f size, arcade::rgb bcolor = {0, 0, 0, 0}, arcade::rgb color = {0, 0, 0, 0}, bool fill = false, float angle = 0.0f) const = 0;
            virtual void drawSprite(std::string path, float scale = 1.0f, arcade::vector2f origin = {0.0f, 0.0f}, float angle = 0.0f) const = 0;
            virtual void drawText(std::string, arcade::vector2f origin = {0.0f, 0.0f}, arcade::rgb color = {0, 0, 0, 0}, arcade::rgb fcolor = {0, 0, 0, 0}, float scale = 1.0f, std::string font = "./assets/Arial Regular.ttf") const = 0;

            IGraphic& operator=(const IGraphic& object) = delete;
            IGraphic& operator=(IGraphic&& object) = delete;

            IGraphic() = default;
            IGraphic(const IGraphic& object) = delete;
            IGraphic(IGraphic&& object) = delete;

            virtual ~IGraphic() = default;
    };

}
#endif /* IGRAPHIC_H */
