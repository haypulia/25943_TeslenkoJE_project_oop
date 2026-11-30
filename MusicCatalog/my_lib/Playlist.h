#pragma once

#include <string>
#include <vector>
#include "CatalogObject.h"

namespace music_catalog
{
	class Playlist : public CatalogObject
	{
	private: 
		std::string name;
		std::vector<int> trackIds;

	public:
		Playlist(int id, const std::string& name);

		const std::string& getName() const;
		const std::vector<int>& getTrackIds() const;

		void setName(const std::string& name);

		bool addTrack(int trackId);
		bool removeTrack(int trackId);
		bool containsTrack(int trackId) const;

		void print() const override;
	};
}