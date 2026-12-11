#include "../headers/Database.h"
#include <stdexcept>

using namespace std;

Database::Database() : connection(PQconnectdb(""), PQfinish)
{
    if (!connection)
        throw runtime_error("Не удалось создать подключение.");
    if (PQstatus(connection.get()) != CONNECTION_OK)
        throw runtime_error(PQerrorMessage(connection.get()));
}

QueryResult Database::execute(const char* sql, const Vector<string>& values) const
{
    Vector<const char*> parameters;
    for (size_t index = 0; index < values.Size(); index++)
    {
        const string& value = values[index];
        if (value.find('\0') != string::npos)
            throw runtime_error("В параметре запроса недопустим нулевой байт.");
        parameters.pushBack(value.c_str());
    }

    const int parameterCount = int(parameters.Size());
    const char* const* parameterValues = parameterCount > 0 ? &parameters[0] : nullptr;
    unique_ptr<PGresult, decltype(&PQclear)> result(
        PQexecParams(connection.get(), sql, parameterCount,
                     nullptr, parameterValues, nullptr, nullptr, 0), PQclear);
    if (!result)
        throw runtime_error(PQerrorMessage(connection.get()));
    if (PQresultStatus(result.get()) != PGRES_TUPLES_OK)
        throw runtime_error(PQresultErrorMessage(result.get()));

    QueryResult data;
    const int columnCount = PQnfields(result.get());
    for (int column = 0; column < columnCount; column++)
        data.columns.pushBack(PQfname(result.get(), column));
    for (int index = 0; index < PQntuples(result.get()); index++)
    {
        Vector<string> row;
        for (int column = 0; column < columnCount; column++)
            row.pushBack(PQgetisnull(result.get(), index, column)
                                 ? "—" : PQgetvalue(result.get(), index, column));
        data.rows.pushBack(row);
    }
    return data;
}
