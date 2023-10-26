#ifndef UI_CANVAS_HPP
#define UI_CANVAS_HPP

#include <iostream>
#include <algorithm>
#include <vector>

#include "ui_element.hpp"
#include "ui_text.hpp"
#include "sprite_renderer.hpp"

enum Layout
{
    HORIZONTAL,
    VERTICAL
};

template <typename T>
void delete_pointed_to(T *const ptr)
{
    delete ptr;
}

class UICanvas
{
public:
    UICanvas(std::string name);
    UICanvas(std::string name, Layout type);
    ~UICanvas();

    void AddElement(UIElement *element);
    UIElement *GetElement(int indice) const { return this->Elements[indice]; }
    std::vector<UIElement *> GetElements() const { return this->Elements; }
    void ClearElements();
    void RemoveElement(int indice) { this->Elements.erase(this->Elements.cbegin() + indice); }
    void RemoveElements(int indice, int number) { this->Elements.erase(this->Elements.cbegin() + indice, this->Elements.cbegin() + indice + number); }

    void Render(OrthographicCamera &camera);

    void setName(std::string name) { this->Name = name; }
    void setType(Layout type) { this->Type = type; }

    std::string getName() const { return this->Name; }
    Layout getType() const { return this->Type; }

private:
    std::vector<UIElement *> Elements;
    std::string Name;
    Layout Type;
};

#endif