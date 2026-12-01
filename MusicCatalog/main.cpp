#include <iostream>

#include "Artist.h"
#include "Album.h"
#include "Track.h"
#include "Playlist.h"

namespace music_catalog
{
    int run()
    {
        Artist artist(1, "Dua Lipa");                                               // Создаём исполнителя

        Album album(1, "Future Nostalgia", artist.getId(), 2020);                   // Создаём альбом

        Track track1(1, "Levitating", 203, artist.getId(), album.getId());          // Создаём музыкальные произведения
        Track track2(2, "Don't Start Now", 183, artist.getId(), album.getId());

        Playlist playlist(1, "My Favorites");                                       // Создаём плейлист

        playlist.addTrack(track1.getId());                                          // Добавляем песни в плейлист
        playlist.addTrack(track2.getId());

        std::cout << "===== ARTIST =====\n";
        artist.print();

        std::cout << "\n===== ALBUM =====\n";
        album.print();

        std::cout << "\n===== TRACK 1 =====\n";
        track1.print();

        std::cout << "\n===== TRACK 2 =====\n";
        track2.print();

        std::cout << "\n===== PLAYLIST =====\n";
        playlist.print();

        std::cout << "\n===== DUPLICATE CHECK =====\n";                             // Проверяем добавление дубликата

        if (!playlist.addTrack(track1.getId()))
        {
            std::cout << "Track is already in playlist!\n";
        }

        std::cout << "\n===== REMOVE TRACK =====\n";                                // Удаляем песню

        if (playlist.removeTrack(track1.getId()))
        {
            std::cout << "Track successfully removed!\n";
        }

        playlist.print();

        return 0;
    }
}

int main()
{
    return music_catalog::run();
}