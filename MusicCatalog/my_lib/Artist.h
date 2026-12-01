#pragma once

#include <string>
#include "CatalogObject.h"

namespace music_catalog
{
    class Artist : public CatalogObject                                     // Исполнитель музыкальных произведений
    {
    private:
        std::string name;                                                   // Название исполнителя

    public:
        Artist(int id, const std::string& name);

        const std::string& getName() const;                                 // Геттер для получения имени исполнителя

        void setName(const std::string& name);                              // Сеттер для изменения имени исполнителя

        void print() const override;                                        // Переопределенный метод для вывода информации об исполнителе
    };
}
