add_library(mylib
    CatalogObject.cpp
    Artist.cpp
    Album.cpp
    Track.cpp
    Playlist.cpp
    Catalog.cpp
)

target_include_directories(mylib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
