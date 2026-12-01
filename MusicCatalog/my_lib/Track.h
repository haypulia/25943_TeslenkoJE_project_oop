#pragma once

#include <string>
#include "CatalogObject.h"

namespace music_catalog
{
    class Track : public CatalogObject                          // Музыкальный трек с длительностью в секундах и связями с исполнителем и альбомом.
    {
    private:
        std::string name;                                       // Название трека
        int duration;                                           // Длительность трека в секундах
        int artistId;                                           // ID исполнителя, к которому относится трек
        int albumId;                                            // ID альбома, в который входит трек

    public:
        Track(int id, const std::string& name, int duration, int artistId, int albumId);

        const std::string& getName() const;                     // Геттеры для получения значений приватных полей (не изменяют состояние объекта)
        int getDuration() const;
        int getArtistId() const;
        int getAlbumId() const;

        void setName(const std::string& name);                  // Сеттеры для безопасного изменения полей
        void setDuration(int duration);

        void print() const override;                            // Виртуальный метод вывода информации, переопределяющий (override) метод базового класса CatalogObject
    };
}
