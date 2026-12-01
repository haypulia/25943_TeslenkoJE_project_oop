#pragma once

namespace music_catalog
{
    class CatalogObject
    {
    private:
        int id;

    public:
        explicit CatalogObject(int id);                     // explict не позволяет компилятору использовать конструктор для преобразовани, если передано неявное значение
        virtual ~CatalogObject() = default;

        int getId() const;

        virtual void print() const = 0;
    };
}
