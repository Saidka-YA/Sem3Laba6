BEGIN;

CREATE TABLE IF NOT EXISTS events (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    name text NOT NULL CHECK (btrim(name) <> ''),
    year integer NOT NULL CHECK (year BETWEEN 1900 AND 9999),
    UNIQUE (name, year)
);

CREATE TABLE IF NOT EXISTS categories (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    name text NOT NULL UNIQUE CHECK (btrim(name) <> '')
);

CREATE TABLE IF NOT EXISTS authors (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    nickname text NOT NULL UNIQUE CHECK (btrim(nickname) <> '')
);

CREATE TABLE IF NOT EXISTS challenges (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    event_id integer NOT NULL REFERENCES events(id),
    category_id integer NOT NULL REFERENCES categories(id),
    name text NOT NULL CHECK (btrim(name) <> ''),
    UNIQUE (event_id, name)
);

CREATE TABLE IF NOT EXISTS writeups (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    challenge_id integer NOT NULL REFERENCES challenges(id),
    author_id integer NOT NULL REFERENCES authors(id),
    title text NOT NULL CHECK (btrim(title) <> ''),
    url text NOT NULL CHECK (url ~ '^https?://[^[:space:]]+$'),
    published_on date NOT NULL DEFAULT CURRENT_DATE,
    UNIQUE (challenge_id, url)
);

COMMIT;
