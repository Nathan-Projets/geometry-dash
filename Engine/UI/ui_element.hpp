#ifndef UI_ELEMENT_HPP
#define UI_ELEMENT_HPP

#include "sprite_renderer.hpp"

class UIElement {
public:
    virtual void Render() = 0;
};

#endif