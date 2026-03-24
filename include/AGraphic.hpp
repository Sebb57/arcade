/*
** EPITECH PROJECT, 2026
** Arcade
** File description:
** AGraphic.hpp
*/

#pragma once
#ifndef AGRAPHIC_HPP_
    #define AGRAPHIC_HPP_

#include "IGraphic.hpp"

    #define TYPE_GRAPHIC 0

namespace arcade {
    class Engine;

    class AGraphic : public IGraphic {
        protected:
            Engine& _engine;
            std::size_t _width = 0;
            std::size_t _height = 0;
            bool _isOpen = false;

        public:
            AGraphic(Engine& engine) noexcept : _engine(engine) {}
            ~AGraphic() override = default;

            bool isOpen() const noexcept final { return this->_isOpen; }

            float pixelToPercentageWidth(std::size_t pixel) const noexcept override
            {
                if (this->_width == 0)
                    return 0;
                return static_cast<float>(pixel) / static_cast<float>(this->_width);
            }
            float pixelToPercentageHeight(std::size_t pixel) const noexcept override
            {
                if (this->_height == 0)
                    return 0;
                return static_cast<float>(pixel) / static_cast<float>(this->_height);
            }
            std::size_t percentageToPixelWidth(float percentage) const noexcept override
            {
                return static_cast<std::size_t>(static_cast<float>(this->_width) * percentage);
            }
            std::size_t percentageToPixelHeight(float percentage) const noexcept override
            {
                return static_cast<std::size_t>(static_cast<float>(this->_height) * percentage);
            }
    };
}

#endif /* AGRAPHIC_HPP_ */
