#include "Centipede.hpp"
#include "Engine.hpp"
#include "constants.hpp"
#include <cstdlib>
#include <ctime>
#include <ctime>
#include <iostream>

arcade::Centipede::Centipede(Engine& engine) : AGame(engine)
{
    _alive = true;
    _score = 0;
    _timer = 0.0f;
    _bulletActive = false;
    _cols = 20;
    _rows = 20;
    _cell_size = 2.5f;
}

