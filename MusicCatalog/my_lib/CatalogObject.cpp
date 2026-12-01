#include "CatalogObject.h"
#include <stdexcept>

namespace music_catalog
{
    CatalogObject::CatalogObject(int id)
        : id(id)
    {
        if (id <= 0)                                                // Проверяем ID для всех наследников каталога
        {
            throw std::invalid_argument("ID must be positive");
        }
    }

    int CatalogObject::getId() const
    {
        return id;
    }
}
