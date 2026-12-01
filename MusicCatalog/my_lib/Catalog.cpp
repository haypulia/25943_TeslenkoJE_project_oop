#include "Catalog.h"
#include <cctype>
#include <iostream>
#include <stdexcept>

namespace music_catalog
{
    namespace
    {
        std::string toLowerCopy(const std::string& text)                // Создаем копию строки, приведенную к нижнему регистру (для поиска без учета регистра)
        {
            std::string result = text;
            for (std::size_t i = 0; i < result.size(); ++i)
            {
                result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));                 // Двойное приведение типов (static_cast) обеспечивает безопасную работу std::tolower с любыми символами ASCII
            }
            return result;
        }
    }

    void Catalog::addArtist(const Artist& artist)                       // Добавляем исполнителя в каталог
    {
        if (findArtistById(artist.getId()) != nullptr)                  // Гарантируем уникальность идентификатора
        {
            throw std::invalid_argument("Artist with this ID already exists");
        }
        artists.push_back(artist);
    }

    void Catalog::addAlbum(const Album& album)                          // Добавляем альбом в каталог
    {
        if (findAlbumById(album.getId()) != nullptr)
        {
            throw std::invalid_argument("Album with this ID already exists");
        }
        if (findArtistById(album.getArtistId()) == nullptr)             // Обеспечиваем целостность данных: альбом нельзя создать без существующего артиста
        {
            throw std::invalid_argument("Cannot add album: artist does not exist");
        }
        albums.push_back(album);
    }

    void Catalog::addTrack(const Track& track)                          // Добавляем трек в каталог
    {
        if (findTrackById(track.getId()) != nullptr)
        {
            throw std::invalid_argument("Track with this ID already exists");
        }
        if (findArtistById(track.getArtistId()) == nullptr)
        {
            throw std::invalid_argument("Cannot add track: artist does not exist");
        }
        if (findAlbumById(track.getAlbumId()) == nullptr)
        {
            throw std::invalid_argument("Cannot add track: album does not exist");
        }
        tracks.push_back(track);
    }

    void Catalog::addPlaylist(const Playlist& playlist)                 // Добавляем готовый плейлист в каталог
    {
        if (findPlaylistById(playlist.getId()) != nullptr)
        {
            throw std::invalid_argument("Playlist with this ID already exists");
        }

        const std::vector<int>& ids = playlist.getTrackIds();
        for (std::size_t i = 0; i < ids.size(); ++i)                    // Проверяем, что все треки, которые уже лежат в добавляемом плейлисте
        {
            if (findTrackById(ids[i]) == nullptr)
            {
                throw std::invalid_argument("Cannot add playlist: track does not exist");
            }
        }

        playlists.push_back(playlist);
    }

    bool Catalog::addTrackToPlaylist(int playlistId, int trackId)           // Связываем трек и плейлист по ID
    {
        Playlist* playlist = findPlaylistById(playlistId);
        if (playlist == nullptr)
        {
            throw std::invalid_argument("Playlist not found");
        }
        if (findTrackById(trackId) == nullptr)
        {
            throw std::invalid_argument("Track not found");
        }
        return playlist->addTrack(trackId);
    }

    bool Catalog::removeTrackFromPlaylist(int playlistId, int trackId)      // Удаляем трек из плейлиста
    {
        Playlist* playlist = findPlaylistById(playlistId);
        if (playlist == nullptr)
        {
            throw std::invalid_argument("Playlist not found");
        }
        return playlist->removeTrack(trackId);
    }

    const Artist* Catalog::findArtistById(int id) const                     // Ищем артиста по ID
    {
        for (std::size_t i = 0; i < artists.size(); ++i)
        {
            if (artists[i].getId() == id)
            {
                return &artists[i];
            }
        }
        return nullptr;
    }

    const Album* Catalog::findAlbumById(int id) const                       // Ищем альбома по ID
    {
        for (std::size_t i = 0; i < albums.size(); ++i)
        {
            if (albums[i].getId() == id)
            {
                return &albums[i];
            }
        }
        return nullptr;
    }

    const Track* Catalog::findTrackById(int id) const                       // Ищем трека по ID
    {
        for (std::size_t i = 0; i < tracks.size(); ++i)
        {
            if (tracks[i].getId() == id)
            {
                return &tracks[i];
            }
        }
        return nullptr;
    }

    Playlist* Catalog::findPlaylistById(int id)                             // Неконстантная версия поиска плейлиста (позволяет изменять плейлист)
    {
        for (std::size_t i = 0; i < playlists.size(); ++i)
        {
            if (playlists[i].getId() == id)
            {
                return &playlists[i];
            }
        }
        return nullptr;
    }

    const Playlist* Catalog::findPlaylistById(int id) const                 // Константная версия поиска плейлиста (вызывается на константных объектах Catalog только для чтения)
    {
        for (std::size_t i = 0; i < playlists.size(); ++i)
        {
            if (playlists[i].getId() == id)
            {
                return &playlists[i];
            }
        }
        return nullptr;
    }

    std::vector<const Track*> Catalog::findTracksByArtist(int artistId) const       // Сздаем вектор для треков конкретного исполнителя
    {
        std::vector<const Track*> result;
        for (std::size_t i = 0; i < tracks.size(); ++i)
        {
            if (tracks[i].getArtistId() == artistId)
            {
                result.push_back(&tracks[i]);                                        // Храним адреса подходящих треков
            }
        }
        return result;
    }

    std::vector<const Track*> Catalog::searchTracksByName(const std::string& query) const             // Ищем треки по куску названия без учёта регистра
    {
        std::vector<const Track*> result;
        std::string lowerQuery = toLowerCopy(query);                        // Приводим поисковый запрос к нижнему регистру

        for (std::size_t i = 0; i < tracks.size(); ++i)
        {
            if (toLowerCopy(tracks[i].getName()).find(lowerQuery) != std::string::npos)
            {
                result.push_back(&tracks[i]);
            }
        }
        return result;
    }

    // Геттеры
    const std::vector<Artist>& Catalog::getArtists() const { return artists; }
    const std::vector<Album>& Catalog::getAlbums() const { return albums; }
    const std::vector<Track>& Catalog::getTracks() const { return tracks; }
    const std::vector<Playlist>& Catalog::getPlaylists() const { return playlists; }

    void Catalog::printAll() const                                                                  // Демонстрация полиморфизма: вывод всей базы данных каталога
    {
        std::vector<const CatalogObject*> objects;                                                  // Создаем временный вектор указателей на базовый класс CatalogObject
        objects.reserve(artists.size() + albums.size() + tracks.size() + playlists.size());         // Заранее выделяем место под суммарное количество всех объектов

        // Собираем адреса всех объектов из разных списков в один общий список указателей на базовый класс CatalogObject
        for (std::size_t i = 0; i < artists.size(); ++i) { objects.push_back(&artists[i]); }
        for (std::size_t i = 0; i < albums.size(); ++i) { objects.push_back(&albums[i]); }
        for (std::size_t i = 0; i < tracks.size(); ++i) { objects.push_back(&tracks[i]); }
        for (std::size_t i = 0; i < playlists.size(); ++i) { objects.push_back(&playlists[i]); }

        for (std::size_t i = 0; i < objects.size(); ++i)
        {
            objects[i]->print();                                         // Выводим по очереди с разделителем
            std::cout << "--------------------\n";
        }
    }
}
