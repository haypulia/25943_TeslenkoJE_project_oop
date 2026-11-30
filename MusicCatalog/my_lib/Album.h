#pragma once

#include <string>
#include "CatalogObject.h"

namespace music_catalog
{
	class Album : public CatalogObject {
	private:
		std::string name;
		int artistId;
		int releaseYear;

	public:
		Album(int id, const std::string& name, int artistId, int releaseYear);

		const std::string& getName() const;
		int getArtistId() const;
		int getReleaseYear() const;

		void setName(const std::string& name);
		void setReleaseYear(int year);

		void print() const override;
	};
}