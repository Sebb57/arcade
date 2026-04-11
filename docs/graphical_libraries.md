## Graphical libraries used in this project

This project relies on several graphical libraries compatible with the Arcade architecture to display games.

Our libraries follow a specific architecture, to work properly, each library must:
- inherits from `AGraphic`.
- override the window management functions: open, close, clear update
- override the graphical elements draw functions: drawLine, drawRectangle, drawSprite, drawText
- expose a `type` **symbol** that returns the macros `TYPE_GRAPHIC` (from **constants.hpp**)
- expose a `factory` **symbol** that create an instance of the library implementation.

These modules should be compiled as shared libraries (`.so`) and loaded by the core at runtime.
