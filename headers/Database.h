#pragma once

#include <libpq-fe.h>
#include <memory>
#include <string>
#include "Vector.hpp"

using namespace std;

struct QueryResult
{
    Vector<string> columns;
    Vector<Vector<string>> rows;
};

class Database
{
public:
    Database();
    QueryResult execute(const char* sql, const Vector<string>& values) const;

private:
    unique_ptr<PGconn, decltype(&PQfinish)> connection;
};
