#include "Qix.hpp"
#include "IGraphic.hpp"
#include "constants.hpp"
#include <iostream>
#include <format>

void arcade::Qix::update(long deltaTime)
{
    (void)deltaTime;
    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();
    std::queue<arcade::Event> event;

    if (!graphic || !graphic->isOpen())
        return;
    this->_qix.updateQix();
    event = graphic->listen();
    if (event.empty())
        return;
    for(; !event.empty(); event.pop()) {
        if (event.front().type == arcade::EventType::Quit) {
            this->_engine.switchToMenu();
            return;
        }
        if (event.front().type == arcade::EventType::Key && event.front().status) {
            switch (event.front().key) {
                case ARCADE_KEY_LEFT:
                    if (this->_markerCurrentPos.x > this->_arena[0].x)
                        this->_markerCurrentPos.x -= 0.01f;
                    break;
                case ARCADE_KEY_RIGHT:
                    if (this->_markerCurrentPos.x < this->_arena[1].x - 0.01f)
                        this->_markerCurrentPos.x += 0.01f;
                    break;
                case ARCADE_KEY_DOWN:
                    if (this->_markerCurrentPos.y < this->_arena[3].y - 0.01f)
                        this->_markerCurrentPos.y += 0.01f;
                    break;
                case ARCADE_KEY_UP:
                    if (this->_markerCurrentPos.y > this->_arena[0].y)
                        this->_markerCurrentPos.y -= 0.01f;
                    break;
                case ARCADE_KEY_ENTER:
                default:
                    break;
            }
        }
    }

}

void arcade::Qix::draw()
{
    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();

    if (!graphic || !graphic->isOpen())
        return;
    graphic->clear();
    // arena
    graphic->drawLine(this->_arena[0], 0.8f, {255, 255, 255});
    graphic->drawLine(this->_arena[0], 0.8f, {255, 255, 255}, 90);
    graphic->drawLine(this->_arena[1], 0.8f, {255, 255, 255}, 90);
    graphic->drawLine(this->_arena[3], 0.8f, {255, 255, 255}, 180);

    // marker
    arcade::vector2f center = this->_markerCurrentPos;
    float r = 0.01f;
    float side = r * 1.41421356f;
    arcade::vector2f top = { center.x, center.y - r };
    arcade::vector2f right = { center.x + r, center.y  };
    arcade::vector2f bottom = { center.x, center.y + r };
    arcade::vector2f left = { center.x - r, center.y };
    graphic->drawLine(top, side, {255, 0, 0}, 45.f);
    graphic->drawLine(right, side, {255, 0, 0}, 135.f);
    graphic->drawLine(bottom, side, {255, 0, 0}, 225.f);
    graphic->drawLine(left, side, {255, 0, 0}, 315.f);
    // qix
    auto [positions, angles, colors] = this->getQix();
    while (!positions.empty() && !angles.empty() && !colors.empty()) {
        graphic->drawLine(
            positions.front(),
            QIX_LENGHT,
            colors.front(),
            angles.front() + 90
        );
        if (this->qixCollision(positions.front(), angles.front() + 90)) {
            this->_markerCurrentPos = this->_arena[0];
            graphic->drawText("You are dead !", {0.5f, 0.5f});
            std::cout << "dead" << std::endl;
        }
        positions.pop();
        angles.pop();
        colors.pop();
    }
    // update
    graphic->update();
}

extern "C" {
    std::size_t type()
    {
        return TYPE_GAME;
    }

    arcade::IGame *factory(arcade::Engine& engine)
    {
        return new arcade::Qix(engine);
    }
}
