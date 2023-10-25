#ifndef UI_RENDERER_HPP
#define UI_RENDERER_HPP

#include <iostream>
#include <map>

#include "ui_canvas.hpp"
#include "sprite_renderer.hpp"

class UIRenderer
{
private:
    // std::vector<UICanvas *> canvases;
    std::map<std::string, UICanvas *> canvases;

public:
    UICanvas *GetCanvas(std::string canvasName) { return canvases[canvasName]; }
    std::map<std::string, UICanvas *> GetCanvases() { return canvases; }
    void AddCanvas(UICanvas *canvas);
    void Render(std::string, OrthographicCamera& camera);
};

#endif