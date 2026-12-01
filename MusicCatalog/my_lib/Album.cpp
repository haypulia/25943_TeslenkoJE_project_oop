#include "Album.h"
#include <iostream>
#include <stdexcept>
#include <string>

namespace music_catalog
{
    namespace
    {
        int checkPositive(int value, const char* message)                       // Вспомогательная функция для проверки, что число строго больше нуля
        {
            if (value <= 0)
            {
                throw std::invalid_argument(message);
            }
            return value;
        }
    }

    Album::Album(int id, const std::string& name, int artistId, int releaseYear)
        : CatalogObject(id),name(name),
        artistId(checkPositive(artistId, "Artist ID must be positive")),                 // Валидируем artistId и releaseYear перед их записью в поля класса
        releaseYear(checkPositive(releaseYear, "Release year must be positive"))
    {
        if (name.empty())                                                      // Проверяем: имя альбома не должно быть пустым
        {
            throw std::invalid_argument("Album name cannot be empty");
        }
    }

    const std::string& Album::getName() const                                  // Геттер для получения имени альбома
    {
        return name;
    }

    int Album::getArtistId() const                                             // Геттер для получения ID исполнителя
    {
        return artistId;
    }

    int Album::getReleaseYear() const                                         // Геттер для получения года выпуска
    {
        return releaseYear;
    }

    void Album::setName(const std::string& name)                             // Сеттер для изменения имени альбома с обязательной валидацией
    {
        if (name.empty())
        {
            throw std::invalid_argument("Album name cannot be empty");
        }

        this->name = name;
    }

    void Album::setReleaseYear(int year)                                    // Сеттер для изменения года выпуска с обязательной валидацией
    {
        releaseYear = checkPositive(year, "Release year must be positive");
    }

    void Album::print() const                                               // Вывод информации об альбоме
    {
        std::cout << "Album ID: " << getId() << '\n';                       // Метод getId() наследуется из CatalogObject
        std::cout << "Album name: " << name << '\n';
        std::cout << "Artist ID: " << artistId << '\n';
        std::cout << "Release year: " << releaseYear << '\n';
    }
}
