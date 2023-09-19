#include "ui_renderer.hpp"

void UIRenderer::AddCanvas(UICanvas *canvas)
{
    // canvases.push_back(canvas);
    canvases[canvas->getName()] = canvas;
}

void UIRenderer::Render()
{
    for (const auto &[key, canvas] : canvases)
    {
        canvas->Render();
    }
}

void UIRenderer::Render(std::string name)
{
    if (auto canvas = canvases.find(name); canvas != canvases.end())
    {
        canvas->second->Render();
    }
    else
    {
        std::cout << "Can't find any canvas of the name : " << name << std::endl;
    }
}
