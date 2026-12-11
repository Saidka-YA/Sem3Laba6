#pragma once

#include "Vector.hpp"

struct CatalogQuery
{
    const char* name;
    Vector<const char*> prompts;
    const char* sql;
    const char* emptyResult = "Записей нет.";
};

Vector<CatalogQuery> CatalogQueries();
Vector<CatalogQuery> ReferenceQueries();
