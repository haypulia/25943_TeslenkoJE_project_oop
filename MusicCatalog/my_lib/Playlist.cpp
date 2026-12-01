#include "Playlist.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace music_catalog
{
    Playlist::Playlist(int id, const std::string& name)                         // Передает id в базовый класс CatalogObject и проверяет имя на пустоту
        : CatalogObject(id), name(name)
    {
        if (name.empty())
        {
            throw std::invalid_argument("Playlist name cannot be empty");
        }
    }

    const std::string& Playlist::getName() const                                // Геттер названия плейлиста
    {
        return name;
    }

    const std::vector<int>& Playlist::getTrackIds() const                       // Геттер вектора со всеми ID треков плейлиста
    {
        return trackIds;
    }

    void Playlist::setName(const std::string& name)                             // Сеттер для изменения названия плейлиста
    {
        if (name.empty())
        {
            throw std::invalid_argument("Playlist name cannot be empty");
        }

        this->name = name;
    }

    bool Playlist::addTrack(int trackId)                                        // Добавляем новый трек в плейлист
    {
        if (trackId <= 0)                                                       // Проверка корректности переданного ID трека
        {
            throw std::invalid_argument("Track ID must be positive");
        }

        if (containsTrack(trackId))                                             // Если трек уже есть в списке, выходим и возвращаем false
        {
            return false;
        }

        trackIds.push_back(trackId);                                            // Добавляем ID трека в конец вектора и возвращаем true
        return true;
    }

    bool Playlist::removeTrack(int trackId)                                     // Удаляем трек из плейлиста
    {
        auto it = std::find(trackIds.begin(), trackIds.end(), trackId);         // Ищем позицию нужного trackId в векторе с помощью std::find

        if (it == trackIds.end())                                               // Если итератор дошел до конца (trackIds.end()), значит трек не найден
        {
            return false;
        }

        trackIds.erase(it);                                                     // Удаляем элемент по найденному итератору (смещает остальные элементы)
        return true;
    }

    bool Playlist::containsTrack(int trackId) const                             // Метод для проверки, существует ли трек в плейлисте
    {
        return std::find(trackIds.begin(), trackIds.end(), trackId) != trackIds.end();          // std::find вернет итератор на элемент, если найдет, или end(), если не найдет
    }

    void Playlist::print() const
    {
        std::cout << "Playlist ID: " << getId() << '\n';                        // ID берем из базового класса CatalogObject
        std::cout << "Playlist name: " << name << '\n';
        std::cout << "Tracks:\n";

        if (trackIds.empty())
        {
            std::cout << "Playlist is empty\n";
        }
        else
        {
            for (int trackId : trackIds)                                        // Для вывода каждого ID трека
            {
                std::cout << "Track ID: " << trackId << '\n';
            }
        }
        std::cout << "Total tracks: " << trackIds.size() << '\n';               // Выводим общее количество треков, используя метод size() вектора
    }
}
