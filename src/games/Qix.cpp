#include "Qix.hpp"
#include "IGraphic.hpp"
#include "constants.hpp"

void arcade::Qix::update(long deltaTime)
{
    (void)deltaTime;
    std::shared_ptr<arcade::IGraphic> graphic = this->_graphic.lock();
    std::queue<arcade::Event> event;

    if (!graphic || !graphic->isOpen())
        return;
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
                case 79:
                case 80:
                case 81:
                case 82:
                case 13:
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
    graphic->drawLine(this->_arena[0], 0.8f, {255, 255, 255});
    graphic->drawLine(this->_arena[0], 0.8f, {255, 255, 255}, 90);
    graphic->drawLine(this->_arena[1], 0.8f, {255, 255, 255}, 90);
    graphic->drawLine(this->_arena[3], 0.8f, {255, 255, 255}, 180);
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
