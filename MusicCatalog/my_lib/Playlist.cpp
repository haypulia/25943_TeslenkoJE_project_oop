#include "Playlist.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>

namespace music_catalog
{
    Playlist::Playlist(int id, const std::string& name)
        : CatalogObject(id), name(name)
    {
        if (name.empty())
        {
            throw std::invalid_argument("Playlist name cannot be empty");
        }
    }

    const std::string& Playlist::getName() const
    {
        return name;
    }

    const std::vector<int>& Playlist::getTrackIds() const
    {
        return trackIds;
    }

    void Playlist::setName(const std::string& name)
    {
        if (name.empty())
        {
            throw std::invalid_argument("Playlist name cannot be empty");
        }

        this->name = name;
    }

    bool Playlist::addTrack(int trackId)
    {
        if (trackId <= 0)
        {
            throw std::invalid_argument("Track ID must be positive");
        }

        if (containsTrack(trackId))
        {
            return false;
        }

        trackIds.push_back(trackId);

        return true;
    }

    bool Playlist::removeTrack(int trackId)
    {
        auto it = std::find(trackIds.begin(), trackIds.end(), trackId);

        if (it == trackIds.end())
        {
            return false;
        }

        trackIds.erase(it);

        return true;
    }

    bool Playlist::containsTrack(int trackId) const
    {
        return std::find(trackIds.begin(), trackIds.end(), trackId)
            != trackIds.end();
    }

    void Playlist::print() const
    {
        std::cout << "Playlist ID: " << getId() << '\n';
        std::cout << "Playlist name: " << name << '\n';

        std::cout << "Tracks:\n";

        if (trackIds.empty())
        {
            std::cout << "Playlist is empty\n";
            return;
        }

        for (int trackId : trackIds)
        {
            std::cout << "Track ID: " << trackId << '\n';
        }

        std::cout << "Total tracks: " << trackIds.size() << '\n';
    }
}