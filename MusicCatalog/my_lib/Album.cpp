#include "Album.h"
#include <iostream>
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

	Album::Album(int id, const std::string& name, int artistId, int releaseYear)
		: CatalogObject(id),
		name(name),
		artistId(checkPositive(artistId, "Artist ID must be positive")),
		releaseYear(checkPositive(releaseYear, "Release year must be positive"))
	{
	}

	const std::string& Album::getName() const
	{
		return name;
	}

	int Album::getArtistId() const
	{
		return artistId;
	}

	int Album::getReleaseYear() const
	{
		return releaseYear;
	}

	void Album::setName(const std::string& name)
	{
		this->name = name;
	}

	void Album::setReleaseYear(int year)
	{
		if (year <= 0)
		{
			throw std::invalid_argument("Release year must be positive");
		}

		releaseYear = year;
	}

	void Album::print() const
	{
		std::cout << "Album ID: " << getId() << '\n';
		std::cout << "Album name: " << name << '\n';
		std::cout << "Artist ID: " << artistId << '\n';
		std::cout << "Release year: " << releaseYear << '\n';
	}
}