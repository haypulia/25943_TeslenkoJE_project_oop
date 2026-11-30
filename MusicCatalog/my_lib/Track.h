#pragma once

#include <string>
#include "CatalogObject.h"

namespace music_catalog
{
	class Track : public CatalogObject
	{
	private:
		std::string name;
		int duration;
		int artistId;
		int albumId;

	public:
		Track(int id, const std::string& name, int duration, int artistId, int albumId);

		const std::string& getName() const;
		int getDuration() const;
		int getArtistId() const;
		int getAlbumId() const;

		void setName(const std::string& name);
		void setDuration(int duraction);

		void print() const override;
	};
}