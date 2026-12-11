BEGIN;

INSERT INTO events (name, year)
VALUES ('Campus CTF', 2025), ('Night Shift CTF', 2026)
ON CONFLICT (name, year) DO NOTHING;

INSERT INTO categories (name)
VALUES ('Crypto'), ('Forensics'), ('Misc')
ON CONFLICT (name) DO NOTHING;

INSERT INTO authors (nickname)
VALUES ('orbit'), ('pixel'), ('sova')
ON CONFLICT (nickname) DO NOTHING;

INSERT INTO challenges (event_id, category_id, name)
SELECT e.id, cat.id, sample.challenge_name
FROM (VALUES
    ('Campus CTF', 2025, 'Crypto', 'Бумажный шифр'),
    ('Campus CTF', 2025, 'Forensics', 'Старый снимок'),
    ('Night Shift CTF', 2026, 'Misc', 'Тихий сигнал'),
    ('Night Shift CTF', 2026, 'Forensics', 'Потерянный архив')
) AS sample(event_name, event_year, category_name, challenge_name)
JOIN events AS e ON (e.name, e.year) = (sample.event_name, sample.event_year)
JOIN categories AS cat ON cat.name = sample.category_name
ON CONFLICT (event_id, name) DO NOTHING;

INSERT INTO writeups (challenge_id, author_id, title, url, published_on)
SELECT c.id, a.id, sample.title, sample.url, sample.published_on
FROM (VALUES
    ('Campus CTF', 2025, 'Бумажный шифр', 'orbit', 'Разбор бумажного шифра',
        'https://example.com/paper-orbit', DATE '2025-11-07'),
    ('Campus CTF', 2025, 'Бумажный шифр', 'pixel', 'Заметки к бумажному шифру',
        'https://example.com/paper-pixel', DATE '2025-11-08'),
    ('Campus CTF', 2025, 'Старый снимок', 'pixel', 'Разбор старого снимка',
        'https://example.com/photo', DATE '2025-11-09'),
    ('Night Shift CTF', 2026, 'Тихий сигнал', 'orbit', 'Заметки о тихом сигнале',
        'https://example.com/signal', DATE '2026-03-16')
) AS sample(event_name, event_year, challenge_name, nickname, title, url, published_on)
JOIN events AS e ON (e.name, e.year) = (sample.event_name, sample.event_year)
JOIN challenges AS c ON c.event_id = e.id AND c.name = sample.challenge_name
JOIN authors AS a ON a.nickname = sample.nickname
ON CONFLICT (challenge_id, url) DO NOTHING;

COMMIT;
