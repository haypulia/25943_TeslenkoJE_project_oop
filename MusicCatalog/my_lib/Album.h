#pragma once

#include <string>
#include "CatalogObject.h"

namespace music_catalog
{
    class Album : public CatalogObject                                   // Альбом с исполнителем по artistId и год выпуска
    {
    private:
        std::string name;                                               // Название альбома
        int artistId;                                                   // ID исполнителя
        int releaseYear;                                                // Год выпуска альбома

    public:
        Album(int id, const std::string& name, int artistId, int releaseYear);

        // Геттеры для безопасного получения значений приватных полей
        const std::string& getName() const;
        int getArtistId() const;
        int getReleaseYear() const;

        // Сеттеры для изменения полей
        void setName(const std::string& name);
        void setReleaseYear(int year);

        // Переопределенный метод базового класса для вывода всей информации об альбоме
        void print() const override;
    };
}
