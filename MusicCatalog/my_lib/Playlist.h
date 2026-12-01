#pragma once

#include <string>
#include <vector>
#include "CatalogObject.h"

namespace music_catalog
{
    class Playlist : public CatalogObject                   // Пользовательский плейлист, хранящий уникальные ID добавленных треков
    {
    private:
        std::string name;                                   // Название плейлиста
        std::vector<int> trackIds;                          // Динамический массив (вектор) для хранения ID треков

    public:
        Playlist(int id, const std::string& name);

        const std::string& getName() const;                 // Геттер названия плейлиста

        const std::vector<int>& getTrackIds() const;        // Геттер вектора с ID треков

        void setName(const std::string& name);              // Сеттер для переименования плейлиста

        bool addTrack(int trackId);                         // Добавляем трек: возвращает false, если трек уже есть в плейлисте (дубликаты запрещены), и true при успешном добавлении

        bool removeTrack(int trackId);                      // Удаляем трек: возвращает true, если трек был найден и удален, и false, если такого трека в списке не было

        bool containsTrack(int trackId) const;              // Вспомогательный метод для проверки, добавлен ли конкретный трек в этот плейлист

        void print() const override;
    };
}
