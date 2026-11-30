#pragma once

#include <string>
#include "CatalogObject.h"

namespace music_catalog
{
	class Artist : public CatalogObject {
	private:
		std::string name;

	public:
		Artist(int id, const std::string& name);

		const std::string& getName() const;

		void setName(const std::string& name);

		void print() const override;
	};
}