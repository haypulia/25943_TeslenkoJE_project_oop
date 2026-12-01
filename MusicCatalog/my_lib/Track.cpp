#include "Track.h"
#include <iostream>
#include <stdexcept>
#include <iomanip>

namespace music_catalog
{
    namespace
    {
        int checkPositive(int value, const char* message)                           // Вспомогательная функция для проверки, что число строго больше нуля
        {
            if (value <= 0)
            {
                throw std::invalid_argument(message);
            }

            return value;
        }
    }

    Track::Track(int id, const std::string& name, int duration, int artistId, int albumId)
        : CatalogObject(id), name(name),
        duration(checkPositive(duration, "Duration must be positive")),             // Проверяем на положительные значения перед сохранением данных в поля класса
        artistId(checkPositive(artistId, "Artist ID must be positive")),
        albumId(checkPositive(albumId, "Album ID must be positive"))
    {
        if (name.empty())                                                           // Проверяем строку на пустоту
        {
            throw std::invalid_argument("Track name cannot be empty");
        }
    }

    const std::string& Track::getName() const                                       // Геттер названия трека
    {
        return name;
    }

    int Track::getDuration() const                                                  // Геттер длительности трека в секундах
    {
        return duration;
    }

    int Track::getArtistId() const                                                   // Геттер ID исполнителя
    {
        return artistId;
    }

    int Track::getAlbumId() const                                                    // Геттер ID альбома
    {
        return albumId;
    }

    void Track::setName(const std::string& name)                                     // Сеттер для изменения названия трека (с защитой от пустой строки)
    {
        if (name.empty())
        {
            throw std::invalid_argument("Track name cannot be empty");
        }

        this->name = name;
    }

    void Track::setDuration(int duration)                                           // Сеттер длительности трека
    {
        this->duration = checkPositive(duration, "Duration must be positive");
    }

    void Track::print() const
    {
        int minutes = duration / 60;                                                // Переводим общие секунды в привычный формат минут и секунд
        int seconds = duration % 60;

        std::cout << "Track ID: " << getId() << '\n';                               // Вызов метода getId() базового класса
        std::cout << "Track name: " << name << '\n';

        std::cout << "Duration: " << minutes << ':' << std::setw(2) << std::setfill('0') << seconds         // Форматируем секунды с ведущим нулём (например, 3:05 вместо 3:5)
            << std::setfill(' ') << '\n';

        std::cout << "Artist ID: " << artistId << '\n';
        std::cout << "Album ID: " << albumId << '\n';
    }
}
