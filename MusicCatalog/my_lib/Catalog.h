#pragma once

#include <string>
#include <vector>
#include "Album.h"
#include "Artist.h"
#include "Playlist.h"
#include "Track.h"

namespace music_catalog
{
    class Catalog
    {
    private:
        std::vector<Artist> artists;
        std::vector<Album> albums;
        std::vector<Track> tracks;
        std::vector<Playlist> playlists;

    public:
        void addArtist(const Artist& artist);
        void addAlbum(const Album& album);
        void addTrack(const Track& track);
        void addPlaylist(const Playlist& playlist);

        bool addTrackToPlaylist(int playlistId, int trackId);
        bool removeTrackFromPlaylist(int playlistId, int trackId);

        const Artist* findArtistById(int id) const;
        const Album* findAlbumById(int id) const;
        const Track* findTrackById(int id) const;
        Playlist* findPlaylistById(int id);
        const Playlist* findPlaylistById(int id) const;

        std::vector<const Track*> findTracksByArtist(int artistId) const;
        std::vector<const Track*> searchTracksByName(const std::string& query) const;

        const std::vector<Artist>& getArtists() const;
        const std::vector<Album>& getAlbums() const;
        const std::vector<Track>& getTracks() const;
        const std::vector<Playlist>& getPlaylists() const;

        void printAll() const;                                      // Выводит все сущности каталога через базовый интерфейс CatalogObject
    };
}
