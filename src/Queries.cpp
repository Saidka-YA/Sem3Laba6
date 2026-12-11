#include "../headers/Queries.h"

Vector<CatalogQuery> CatalogQueries()
{
    return {
        {
            "Последние 10 райтапов", {},
            R"sql(
                SELECT w.id AS "ID райтапа", w.title AS "Заголовок",
                       a.nickname AS "Автор", c.name AS "Задача",
                       e.id AS "ID турнира", e.name AS "Турнир", e.year AS "Год",
                       w.published_on AS "Дата", w.url AS "Ссылка"
                FROM writeups AS w
                JOIN authors AS a ON a.id = w.author_id
                JOIN challenges AS c ON c.id = w.challenge_id
                JOIN events AS e ON e.id = c.event_id
                ORDER BY w.published_on DESC, w.id DESC
                LIMIT 10
            )sql"
        },
        {
            "Райтапы по категории", {"Название категории"},
            R"sql(
                SELECT w.id AS "ID райтапа", w.title AS "Заголовок",
                       c.name AS "Задача", w.url AS "Ссылка"
                FROM writeups AS w
                JOIN challenges AS c ON c.id = w.challenge_id
                JOIN categories AS cat ON cat.id = c.category_id
                WHERE lower(cat.name) = lower($1)
                ORDER BY w.published_on DESC, w.id DESC
            )sql"
        },
        {
            "Задачи турнира и число райтапов", {"ID турнира"},
            R"sql(
                SELECT c.id AS "ID задачи", c.name AS "Задача",
                       cat.name AS "Категория", count(w.id) AS "Райтапов"
                FROM challenges AS c
                JOIN categories AS cat ON cat.id = c.category_id
                LEFT JOIN writeups AS w ON w.challenge_id = c.id
                WHERE c.event_id = $1::integer
                GROUP BY c.id, cat.name
                ORDER BY c.name, c.id
            )sql"
        },
        {
            "Число публикаций по авторам", {},
            R"sql(
                SELECT a.id AS "ID автора", a.nickname AS "Автор", count(w.id) AS "Райтапов"
                FROM authors AS a
                LEFT JOIN writeups AS w ON w.author_id = a.id
                GROUP BY a.id
                ORDER BY count(w.id) DESC, a.nickname, a.id
            )sql"
        },
        {
            "Задачи без райтапов", {},
            R"sql(
                SELECT c.id AS "ID задачи", c.name AS "Задача",
                       e.id AS "ID турнира", e.name AS "Турнир", e.year AS "Год"
                FROM challenges AS c
                JOIN events AS e ON e.id = c.event_id
                LEFT JOIN writeups AS w ON w.challenge_id = c.id
                WHERE w.id IS NULL
                ORDER BY e.year DESC, e.name, c.name, c.id
            )sql"
        },
        {
            "Задачи с несколькими райтапами", {},
            R"sql(
                SELECT c.id AS "ID задачи", c.name AS "Задача",
                       e.name AS "Турнир", e.year AS "Год", count(w.id) AS "Райтапов"
                FROM challenges AS c
                JOIN events AS e ON e.id = c.event_id
                JOIN writeups AS w ON w.challenge_id = c.id
                GROUP BY c.id, e.id
                HAVING count(w.id) >= 2
                ORDER BY count(w.id) DESC, c.id
            )sql"
        },
        {
            "Поиск по заголовку", {"Фрагмент заголовка"},
            R"sql(
                SELECT id AS "ID райтапа", title AS "Заголовок", url AS "Ссылка"
                FROM writeups
                WHERE strpos(lower(title), lower($1)) > 0
                ORDER BY published_on DESC, id DESC
            )sql"
        },
        {
            "Добавить райтап", {"ID задачи", "ID автора", "Заголовок", "Ссылка"},
            R"sql(
                INSERT INTO writeups (challenge_id, author_id, title, url)
                VALUES ($1::integer, $2::integer, $3, $4)
                RETURNING id AS "ID нового райтапа", title AS "Заголовок"
            )sql"
        },
        {
            "Изменить заголовок и ссылку", {"ID райтапа", "Новый заголовок", "Новая ссылка"},
            R"sql(
                UPDATE writeups
                SET title = $2, url = $3
                WHERE id = $1::integer
                RETURNING id AS "ID изменённого райтапа", title AS "Заголовок"
            )sql", "Райтап с таким ID не найден."
        },
        {
            "Удалить райтап", {"ID райтапа"},
            R"sql(
                DELETE FROM writeups
                WHERE id = $1::integer
                RETURNING id AS "ID удалённого райтапа", title AS "Заголовок"
            )sql", "Райтап с таким ID не найден."
        }
    };
}

Vector<CatalogQuery> ReferenceQueries()
{
    return {
        {
            "Показать турниры", {},
            R"sql(
                SELECT id AS "ID турнира", name AS "Турнир", year AS "Год"
                FROM events
                ORDER BY year DESC, name, id
            )sql"
        },
        {
            "Показать категории", {},
            R"sql(
                SELECT id AS "ID категории", name AS "Категория"
                FROM categories
                ORDER BY name, id
            )sql"
        },
        {
            "Добавить турнир", {"Название турнира", "Год"},
            R"sql(
                INSERT INTO events (name, year)
                VALUES ($1, $2::integer)
                RETURNING id AS "ID турнира", name AS "Турнир", year AS "Год"
            )sql"
        },
        {
            "Добавить категорию", {"Название категории"},
            R"sql(
                INSERT INTO categories (name)
                VALUES ($1)
                RETURNING id AS "ID категории", name AS "Категория"
            )sql"
        },
        {
            "Добавить автора", {"Псевдоним"},
            R"sql(
                INSERT INTO authors (nickname)
                VALUES ($1)
                RETURNING id AS "ID автора", nickname AS "Автор"
            )sql"
        },
        {
            "Добавить задачу", {"ID турнира", "ID категории", "Название задачи"},
            R"sql(
                INSERT INTO challenges (event_id, category_id, name)
                VALUES ($1::integer, $2::integer, $3)
                RETURNING id AS "ID задачи", name AS "Задача"
            )sql"
        }
    };
}
