#pragma once

namespace music_catalog
{
	class CatalogObject {
	private:
		int id;

	public:
		CatalogObject(int id);

		virtual ~CatalogObject() = default;

		int getId() const;

		virtual void print() const = 0;
	};
}