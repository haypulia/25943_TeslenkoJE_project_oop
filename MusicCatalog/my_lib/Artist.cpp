#include "Artist.h"
#include <iostream>

namespace music_catalog
{
    Artist::Artist(int id, const std::string& name)
        : CatalogObject(id), name(name)
    {
    }

    const std::string& Artist::getName() const                      // Геттер: возвращает константную ссылку на имя исполнителя
    {
        return name;
    }

    void Artist::setName(const std::string& name)                   // Сеттер: обновляет имя исполнителя
    {
        this->name = name;
    }

    void Artist::print() const
    {
        std::cout << "Artist ID: " << getId() << '\n';
        std::cout << "Artist name: " << name << '\n';
    }
}
