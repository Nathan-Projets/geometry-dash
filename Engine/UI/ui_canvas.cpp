#include "ui_canvas.hpp"

UICanvas::UICanvas(std::string name) : Name(name)
{
}

UICanvas::UICanvas(std::string name, Layout type) : Name(name), Type(type)
{
}

UICanvas::~UICanvas()
{
}

void UICanvas::AddElement(UIElement *element)
{
    Elements.push_back(element);
}

void UICanvas::ClearElements()
{
    // for (auto i = Elements.begin(); i != Elements.end(); i++)
    // {
    //     delete (UIElement *)(*i);
    // }

    this->Elements.clear();
}

void UICanvas::Render(OrthographicCamera &camera)
{
    for (UIElement *element : Elements)
    {
        element->Render(camera);
    }
}