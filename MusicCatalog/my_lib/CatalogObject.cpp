#include "CatalogObject.h"

namespace music_catalog
{
	CatalogObject::CatalogObject(int id)
		: id(id)
	{
	}

	int CatalogObject::getId() const
	{
		return id;
	}
}