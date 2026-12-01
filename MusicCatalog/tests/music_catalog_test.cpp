#include <gtest/gtest.h>

#include "CatalogObject.h"
#include "Artist.h"
#include "Album.h"
#include "Track.h"
#include "Playlist.h"
#include "Catalog.h"

#include <stdexcept>
#include <string>
#include <vector>

namespace music_catalog
{


    // ARTIST

    TEST(ArtistConstructor, InitializesCorrectly)           // Проверяем создание исполнителя
    {
        Artist artist(1, "Dua Lipa");

        EXPECT_EQ(artist.getId(), 1);
        EXPECT_EQ(artist.getName(), "Dua Lipa");
    }

    TEST(ArtistSetters, SetName)                            // Проверяем изменение имени исполнителя
    {
        Artist artist(1, "Dua Lipa");

        artist.setName("The Weeknd");
        EXPECT_EQ(artist.getName(), "The Weeknd");
    }


    // ALBUM

    TEST(AlbumConstructor, InitializesCorrectly)            // Проверяем создание альбома
    {
        Album album(1, "Future Nostalgia", 1, 2020);

        EXPECT_EQ(album.getId(), 1);
        EXPECT_EQ(album.getName(), "Future Nostalgia");
        EXPECT_EQ(album.getArtistId(), 1);
        EXPECT_EQ(album.getReleaseYear(), 2020);
    }

    TEST(AlbumSetters, SetFields)                           // Проверяем изменение названия и года выпуска
    {
        Album album(1, "Future Nostalgia", 1, 2020);

        album.setName("Radical Optimism");
        album.setReleaseYear(2024);

        EXPECT_EQ(album.getName(), "Radical Optimism");
        EXPECT_EQ(album.getReleaseYear(), 2024);
    }

    TEST(AlbumValidation, InvalidArtistIdThrows)            // Проверяем некорректный ID исполнителя
    {
        EXPECT_THROW(Album(1, "Album", 0, 2020), std::invalid_argument);
    }

    TEST(AlbumValidation, InvalidReleaseYearThrows)         // Проверяем некорректный год выпуска
    {
        EXPECT_THROW(Album(1, "Album", 1, 0), std::invalid_argument);
    }

    TEST(AlbumSetters, InvalidReleaseYearThrows)            // Проверяем некорректный год при изменении
    {
        Album album(1, "Album", 1, 2020);

        EXPECT_THROW(album.setReleaseYear(-1), std::invalid_argument);
    }


    // TRACK

    TEST(TrackConstructor, InitializesCorrectly)            // Проверяем создание музыкального произведения
    {
        Track track(1, "Levitating", 203, 1, 1);

        EXPECT_EQ(track.getId(), 1);
        EXPECT_EQ(track.getName(), "Levitating");
        EXPECT_EQ(track.getDuration(), 203);
        EXPECT_EQ(track.getArtistId(), 1);
        EXPECT_EQ(track.getAlbumId(), 1);
    }

    TEST(TrackSetters, SetName)                             // Проверяем изменение названия песни
    {
        Track track(1, "Levitating", 203, 1, 1);
        track.setName("Don't Start Now");
        EXPECT_EQ(track.getName(), "Don't Start Now");
    }

    TEST(TrackSetters, SetDuration)                         // Проверяем изменение продолжительности
    {
        Track track(1, "Levitating", 203, 1, 1);
        track.setDuration(180);
        EXPECT_EQ(track.getDuration(), 180);
    }

    TEST(TrackValidation, InvalidDurationThrows)            // Проверяем некорректную продолжительность
    {
        EXPECT_THROW(Track(1, "Song", 0, 1, 1), std::invalid_argument);
    }

    TEST(TrackValidation, EmptyNameThrows)                  // Проверяем пустое название песни
    {
        EXPECT_THROW(Track(1, "", 180, 1, 1), std::invalid_argument);
    }

    TEST(TrackValidation, InvalidArtistIdThrows)            // Проверяем некорректный ID исполнителя
    {
        EXPECT_THROW(Track(1, "Song", 180, 0, 1), std::invalid_argument);
    }

    TEST(TrackValidation, InvalidAlbumIdThrows)             // Проверяем некорректный ID альбома
    {
        EXPECT_THROW(Track(1, "Song", 180, 1, 0), std::invalid_argument);
    }

    TEST(TrackSetters, InvalidDurationThrows)               // Проверяем некорректную продолжительность при изменении
    {
        Track track(1, "Song", 180, 1, 1);

        EXPECT_THROW(track.setDuration(-10), std::invalid_argument);
    }


    // PLAYLIST

    TEST(PlaylistConstructor, InitializesCorrectly)         // Проверяем создание плейлиста
    {
        Playlist playlist(1, "My Favorites");

        EXPECT_EQ(playlist.getId(), 1);
        EXPECT_EQ(playlist.getName(), "My Favorites");
        EXPECT_TRUE(playlist.getTrackIds().empty());
    }

    TEST(PlaylistTracks, AddTrack)                          // Проверяем добавление песни
    {
        Playlist playlist(1, "Favorites");

        EXPECT_TRUE(playlist.addTrack(1));
        EXPECT_TRUE(playlist.addTrack(2));

        EXPECT_EQ(playlist.getTrackIds().size(), 2);
        EXPECT_TRUE(playlist.containsTrack(1));
        EXPECT_TRUE(playlist.containsTrack(2));
    }

    TEST(PlaylistTracks, DuplicateTrack)                    // Проверяем запрет добавления дубликатов
    {
        Playlist playlist(1, "Favorites");

        EXPECT_TRUE(playlist.addTrack(1));
        EXPECT_FALSE(playlist.addTrack(1));

        EXPECT_EQ(playlist.getTrackIds().size(), 1);
    }

    TEST(PlaylistTracks, RemoveTrack)                       // Проверяем удаление песни
    {
        Playlist playlist(1, "Favorites");

        playlist.addTrack(1);
        playlist.addTrack(2);

        EXPECT_TRUE(playlist.removeTrack(1));
        EXPECT_FALSE(playlist.containsTrack(1));
        EXPECT_EQ(playlist.getTrackIds().size(), 1);
    }

    TEST(PlaylistTracks, RemoveMissingTrack)                // Проверяем удаление несуществующей песни
    {
        Playlist playlist(1, "Favorites");
        EXPECT_FALSE(playlist.removeTrack(10));
    }

    TEST(PlaylistValidation, InvalidTrackIdThrows)          // Проверяем добавление некорректного ID
    {
        Playlist playlist(1, "Favorites");
        EXPECT_THROW(playlist.addTrack(0), std::invalid_argument);
    }

    TEST(PlaylistSetters, SetName)                          // Проверяем изменение названия плейлиста
    {
        Playlist playlist(1, "Favorites");
        playlist.setName("Workout");
        EXPECT_EQ(playlist.getName(), "Workout");
    }

    TEST(PlaylistValidation, EmptyNameThrows)               // Проверяем запрет пустого названия плейлиста
    {
        EXPECT_THROW(Playlist(1, ""), std::invalid_argument);
    }


    // CATALOG

    TEST(CatalogEntities, AddsValidHierarchy)               // Проверяем добавление связанных сущностей в каталог
    {
        Catalog catalog;

        Artist artist(1, "Dua Lipa");
        Album album(1, "Future Nostalgia", 1, 2020);
        Track track1(1, "Levitating", 203, 1, 1);
        Track track2(2, "Don't Start Now", 183, 1, 1);
        Playlist playlist(1, "Favorites");

        catalog.addArtist(artist);
        catalog.addAlbum(album);
        catalog.addTrack(track1);
        catalog.addTrack(track2);
        catalog.addPlaylist(playlist);

        EXPECT_NE(catalog.findArtistById(1), nullptr);
        EXPECT_NE(catalog.findAlbumById(1), nullptr);
        EXPECT_NE(catalog.findTrackById(1), nullptr);
        EXPECT_NE(catalog.findTrackById(2), nullptr);
        EXPECT_NE(catalog.findPlaylistById(1), nullptr);
    }

    TEST(CatalogDuplicateIds, DuplicateIdThrows)            // Проверяем запрет дубликатов ID для всех сущностей
    {
        Catalog catalog;
        catalog.addArtist(Artist(1, "Artist One"));
        catalog.addAlbum(Album(1, "Album One", 1, 2021));
        catalog.addTrack(Track(1, "Track One", 150, 1, 1));
        catalog.addPlaylist(Playlist(1, "Playlist One"));

        EXPECT_THROW(catalog.addArtist(Artist(1, "Artist Duplicate")), std::invalid_argument);
        EXPECT_THROW(catalog.addAlbum(Album(1, "Album Duplicate", 1, 2022)), std::invalid_argument);
        EXPECT_THROW(catalog.addTrack(Track(1, "Track Duplicate", 160, 1, 1)), std::invalid_argument);
        EXPECT_THROW(catalog.addPlaylist(Playlist(1, "Playlist Duplicate")), std::invalid_argument);
    }

    TEST(CatalogRelations, MissingParentOrTrackThrows)      // Проверяем защиту от несуществующих связей
    {
        Catalog catalog;

        EXPECT_THROW(catalog.addAlbum(Album(1, "Orphan Album", 99, 2020)), std::invalid_argument); // Нет исполнителя с ID 99
        EXPECT_THROW(catalog.addTrack(Track(1, "Orphan Track", 180, 99, 1)), std::invalid_argument);

        catalog.addArtist(Artist(1, "Artist One"));
        EXPECT_THROW(catalog.addTrack(Track(1, "No Album Track", 180, 1, 50)), std::invalid_argument); // Нет альбома с ID 50

        catalog.addAlbum(Album(1, "Valid Album", 1, 2020));
        catalog.addTrack(Track(1, "Valid Track", 180, 1, 1));
        catalog.addPlaylist(Playlist(1, "Main Playlist"));

        EXPECT_THROW(catalog.addTrackToPlaylist(1, 999), std::invalid_argument); // Нет трека с ID 999
        EXPECT_THROW(catalog.addTrackToPlaylist(999, 1), std::invalid_argument); // Нет плейлиста с ID 999
        EXPECT_THROW(catalog.removeTrackFromPlaylist(999, 1), std::invalid_argument);
    }

    TEST(CatalogPlaylistOperations, AddDuplicateAndRemoveTrack) // Проверяем операции с треками плейлиста через каталог
    {
        Catalog catalog;
        catalog.addArtist(Artist(1, "Artist One"));
        catalog.addAlbum(Album(1, "Album One", 1, 2020));
        catalog.addTrack(Track(1, "First Song", 200, 1, 1));
        catalog.addTrack(Track(2, "Second Song", 210, 1, 1));
        catalog.addPlaylist(Playlist(1, "Workout"));

        EXPECT_TRUE(catalog.addTrackToPlaylist(1, 1));
        EXPECT_FALSE(catalog.addTrackToPlaylist(1, 1));      // Повторное добавление того же трека возвращает false
        EXPECT_TRUE(catalog.addTrackToPlaylist(1, 2));

        EXPECT_TRUE(catalog.removeTrackFromPlaylist(1, 1));
        EXPECT_FALSE(catalog.removeTrackFromPlaylist(1, 1));   // Повторное удаление возвращает false

        const Playlist* playlist = catalog.findPlaylistById(1);
        ASSERT_NE(playlist, nullptr);
        EXPECT_EQ(playlist->getTrackIds().size(), 1);
        EXPECT_EQ(playlist->getTrackIds()[0], 2);
    }

    TEST(CatalogSearch, FindByArtistAndCaseInsensitiveName)  // Проверяем поиск по исполнителю и подстроке названия
    {
        Catalog catalog;
        catalog.addArtist(Artist(1, "Dua Lipa"));
        catalog.addArtist(Artist(2, "The Weeknd"));

        catalog.addAlbum(Album(1, "Future Nostalgia", 1, 2020));
        catalog.addAlbum(Album(2, "After Hours", 2, 2020));

        catalog.addTrack(Track(1, "Levitating", 203, 1, 1));
        catalog.addTrack(Track(2, "Physical", 193, 1, 1));
        catalog.addTrack(Track(3, "Blinding Lights", 200, 2, 2));

        std::vector<const Track*> duaTracks = catalog.findTracksByArtist(1);
        EXPECT_EQ(duaTracks.size(), 2);

        std::vector<const Track*> foundBySubstring = catalog.searchTracksByName("LEV");
        ASSERT_EQ(foundBySubstring.size(), 1);
        EXPECT_EQ(foundBySubstring[0]->getId(), 1);
    }

}