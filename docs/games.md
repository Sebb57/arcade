## Game libraries used in this project

This project uses several libraries as game to render everything playable include ou menu.

Our game libraries follow a specific architecture, to work properly, each library must:
- inherits from `AGame`.
- override the game loop management functions: update, draw
- expose a `type` **symbol** that returns the macros `TYPE_GAME` (from **constants.hpp**)
- expose a `factory` **symbol** that create an instance of the library implementation.

These modules should be compiled as shared libraries (`.so`) and loaded by the core at runtime.
