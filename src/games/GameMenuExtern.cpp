#include "GameMenu.hpp"
#include "constants.hpp"

extern "C" {
    std::size_t type()
    {
        return TYPE_GAME;
    }

    arcade::IGame *factory(arcade::Engine& engine)
    {
        return new arcade::GameMenu(engine);
    }
}
