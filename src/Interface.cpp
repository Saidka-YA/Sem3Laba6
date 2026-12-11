#include "../headers/Interface.h"
#include "../headers/Database.h"
#include "../headers/Queries.h"

#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace
{
void PrintRow(const Vector<string>& row)
{
    for (size_t index = 0; index < row.Size(); index++)
    {
        if (index > 0)
            cout << " | ";
        cout << row[index];
    }
    cout << '\n';
}

void RunMenu(const Database& database, const Vector<CatalogQuery>& queries, bool mainMenu)
{
    const int queryCount = int(queries.Size());
    const int lastChoice = mainMenu ? queryCount + 1 : queryCount;
    for (int index = 0; index < queryCount; index++)
        cout << index + 1 << ". " << queries[index].name << '\n';
    if (mainMenu)
        cout << lastChoice << ". Справочники\n";
    cout << (mainMenu ? "0. Выход\n" : "0. Назад\n");

    string line;
    while (cout << "\nКоманда: " && getline(cin, line))
    {
        istringstream input(line);
        int choice;
        string extra;
        if (!(input >> choice) || (input >> extra) || choice < 0 || choice > lastChoice)
        {
            cout << "Введите номер от 0 до " << lastChoice << ".\n";
            continue;
        }
        if (choice == 0)
            return;
        if (mainMenu && choice == lastChoice)
        {
            RunMenu(database, ReferenceQueries(), false);
            if (!cin)
                return;
            continue;
        }

        const CatalogQuery& query = queries[choice - 1];
        Vector<string> values;
        for (size_t index = 0; index < query.prompts.Size(); index++)
        {
            cout << query.prompts[index] << ": ";
            if (!getline(cin, line))
                return;
            values.pushBack(line);
        }

        try
        {
            const QueryResult result = database.execute(query.sql, values);
            if (result.rows.Size() == 0)
            {
                cout << query.emptyResult << '\n';
                continue;
            }
            PrintRow(result.columns);
            for (size_t index = 0; index < result.rows.Size(); index++)
                PrintRow(result.rows[index]);
        }
        catch (const runtime_error& error)
        {
            cerr << "Ошибка запроса: " << error.what() << '\n';
        }
    }
}
}

int RunInterface()
{
    try
    {
        Database database;
        cout << "Каталог CTF-райтапов\n";
        RunMenu(database, CatalogQueries(), true);
        return 0;
    }
    catch (const runtime_error& error)
    {
        cerr << "Ошибка подключения к PostgreSQL: " << error.what() << '\n';
        return 1;
    }
}
