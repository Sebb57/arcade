/**************************************************************\
Edition:
##  @date 20/03/2026 by @author Tsukini

File Name:
##  @file IGraphic.hpp

File Description:
##  You know, I don t think there are good or bad descriptions,
##  for me, life is all about functions...
\**************************************************************/

#ifndef IGRAPHIC_H
    #define IGRAPHIC_H
    
    //----------------------------------------------------------------//
    /* INCLUDE */

    /* type */
    #include <cstddef>      // std::size_t
    #include <cstdint>      // std::uint8_t
    #include <memory>       // std:shared_ptr
    #include <vector>       // std::vector
    #include <string>       // std::string

    //----------------------------------------------------------------//
    /* DEFINE */

    /* drawing */
    #define FILL_PADDING 1

namespace arcade { // namespace start
//----------------------------------------------------------------//
/* TYPDEF */

struct rgb {
    std::uint8_t r = 0;
    std::uint8_t g = 0;
    std::uint8_t b = 0;
    std::uint8_t a = 255; // Transparent
};

struct vecotor2f {
    /* data */
    float x = 0.0f;
    float y = 0.0f;

    // ------------ Operator ---------- //
    vecotor2f operator-() const {return {-x, -y};};
    vecotor2f operator*(float f) const {return {x * f, y * f};}
    vecotor2f operator*(const vecotor2f& v) const {return {x * v.x, y * v.y};}
    vecotor2f operator/(float f) const {return {x / f, y / f};}
    vecotor2f operator/(const vecotor2f& v) const {return {x / v.x, y / v.y};}
    vecotor2f operator+(float f) const {return {x + f, y + f};}
    vecotor2f operator+(const vecotor2f& v) const {return {x + v.x, y + v.y};}
    vecotor2f& operator+=(const vecotor2f& v) {x += v.x; y += v.y; return *this;}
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

//----------------------------------------------------------------//
/* CLASS */

class IGraphic {
    public:
        // ---------- Pre-Function -------- //
        virtual void open(const std::size_t width = 800, const std::size_t height = 600, std::string title = "Arcade") = 0;
        virtual void close() = 0;
        virtual std::shared_ptr<arcade::Event> listen() const = 0;
        virtual void clear() const = 0;
        virtual void update() = 0;
        virtual bool isOpen() const noexcept = 0;

        /* converter */
        virtual float pixelToPercentageWidth(std::size_t pixel) const noexcept = 0;
        virtual float pixelToPercentageHeight(std::size_t pixel) const noexcept = 0;
        virtual std::size_t percentageToPixelWidth(float percentage) const noexcept = 0;
        virtual std::size_t percentageToPixelHeight(float percentage) const noexcept = 0;

        /* draw */
        virtual void drawShape(std::vector<arcade::vecotor2f> point, arcade::rgb bcolor = {0, 0, 0, 0}, arcade::rgb color = {0, 0, 0, 0}, bool fill = false, arcade::vecotor2f origin = {0.0f, 0.0f}, float angle = 0.0f) const = 0;
        virtual void drawSprite(std::string path, arcade::vecotor2f sheetOrigin = {0.0f, 0.0f}, arcade::vecotor2f spriteSize = {16.0f, 16.0f},  float scale = 1.0f, arcade::vecotor2f origin = {0.0f, 0.0f}, float angle = 0.0f) const = 0;
        virtual void drawText(std::string, arcade::vecotor2f origin = {0.0f, 0.0f}, arcade::rgb color = {0, 0, 0, 0}, arcade::rgb fcolor = {0, 0, 0, 0}, float scale = 1.0f, std::string font = "/usr/share/fonts/liberation-mono/LiberationMono-Regular.ttf") const = 0;

        // ------------ Operator ---------- //
        IGraphic& operator=(const IGraphic& object) = delete;
        IGraphic& operator=(IGraphic&& object) = delete;

        // ---------- Constructor --------- //
        IGraphic() = default;
        IGraphic(const IGraphic& object) = delete;
        IGraphic(IGraphic&& object) = delete;

        // ----------- Destructor --------- //
        virtual ~IGraphic() = default;
};

} // namespace end
#endif /* IGRAPHIC_H */
