#include "Track.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

namespace music_catalog
{
    namespace
    {
        int checkPositive(int value, const char* message)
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
        duration(checkPositive(duration, "Duration must be positive")),
        artistId(checkPositive(artistId, "Artist ID must be positive")),
        albumId(checkPositive(albumId, "Album ID must be positive"))
    {
        if (name.empty())
        {
            throw std::invalid_argument("Track name cannot be empty");
        }
    }

    const std::string& Track::getName() const
    {
        return name;
    }

    int Track::getDuration() const
    {
        return duration;
    }

    int Track::getArtistId() const
    {
        return artistId;
    }

    int Track::getAlbumId() const
    {
        return albumId;
    }

    void Track::setName(const std::string& name)
    {
        if (name.empty())
        {
            throw std::invalid_argument("Track name cannot be empty");
        }

        this->name = name;
    }

    void Track::setDuration(int duration)
    {
        if (duration <= 0)
        {
            throw std::invalid_argument("Duration must be positive");
        }

        this->duration = duration;
    }

    void Track::print() const
    {
        int minutes = duration / 60;
        int seconds = duration % 60;

        std::cout << "Track ID: " << getId() << '\n';
        std::cout << "Track name: " << name << '\n';

        std::cout << "Duration: " << minutes << ':' << std::setw(2) << std::setfill('0') << seconds << std::setfill(' ') << '\n';

        std::cout << "Artist ID: " << artistId << '\n';
        std::cout << "Album ID: " << albumId << '\n';
    }
}