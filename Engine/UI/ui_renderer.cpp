#include "ui_renderer.hpp"

void UIRenderer::AddCanvas(UICanvas *canvas)
{
    // canvases.push_back(canvas);
    canvases[canvas->getName()] = canvas;
}

void UIRenderer::Render(std::string name, OrthographicCamera& camera)
{
    if (auto canvas = canvases.find(name); canvas != canvases.end())
    {
        canvas->second->Render(camera);
    }
}
