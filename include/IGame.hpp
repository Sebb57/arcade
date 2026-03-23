/**************************************************************\
Edition:
##  @date 18/03/2026 by @author Tsukini

File Name:
##  @file IGame.hpp

File Description:
##  You know, I don t think there are good or bad descriptions,
##  for me, life is all about functions...
\**************************************************************/

#ifndef IGAME_H
    #define IGAME_H
    
    //----------------------------------------------------------------//
    /* INCLUDE */

    /* type */
    #include "../graphics/IGraphic.hpp" // arcade::IGraphic
    #include <cstddef>                  // std::size_t
    #include <memory>                   // std::shared_ptr

namespace arcade { // namespace start
//----------------------------------------------------------------//
/* CLASS */

class IGame {
    public:
        // ---------- Pre-Function -------- //
        virtual void update() = 0;
        virtual void draw() = 0;
        virtual void setGraphic(std::shared_ptr<arcade::IGraphic> graphic) = 0;

        // ------------ Operator ---------- //
        IGame& operator=(const IGame& object) = delete;
        IGame& operator=(IGame&& object) = delete;

        // ---------- Constructor --------- //
        IGame() = default;
        IGame(const IGame& object) = delete;
        IGame(IGame&& object) = delete;

        // ----------- Destructor --------- //
        virtual ~IGame() = default;
};

} // namespace end
#endif /* IGAME_H */
