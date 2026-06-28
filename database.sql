CREATE TABLE IF NOT EXISTS Users (
    user_id       INTEGER PRIMARY KEY AUTOINCREMENT,
    username      TEXT    NOT NULL UNIQUE,
    password_hash TEXT    NOT NULL,
    role          TEXT    NOT NULL CHECK(role IN ('Адміністратор', 'Менеджер'))
);

CREATE TABLE IF NOT EXISTS Tariffs (
    tariff_id  INTEGER PRIMARY KEY AUTOINCREMENT,
    name       TEXT    NOT NULL UNIQUE,
    speed_mbps INTEGER NOT NULL CHECK(speed_mbps > 0),
    price_uah  REAL    NOT NULL CHECK(price_uah >= 0)
);

CREATE TABLE IF NOT EXISTS Subscribers (
    subscriber_id INTEGER PRIMARY KEY AUTOINCREMENT,
    full_name     TEXT    NOT NULL,
    phone         TEXT    NOT NULL,
    address       TEXT    NOT NULL,
    contract_date TEXT    NOT NULL DEFAULT (date('now')),
    tariff_id     INTEGER,
    FOREIGN KEY (tariff_id) REFERENCES Tariffs(tariff_id) ON DELETE SET NULL
);


CREATE TABLE IF NOT EXISTS Payments (
    payment_id    INTEGER PRIMARY KEY AUTOINCREMENT,
    subscriber_id INTEGER NOT NULL,
    user_id       INTEGER NOT NULL,
    amount        REAL    NOT NULL CHECK(amount > 0),
    payment_date  TEXT    NOT NULL DEFAULT (datetime('now')),
    FOREIGN KEY (subscriber_id) REFERENCES Subscribers(subscriber_id) ON DELETE CASCADE,
    FOREIGN KEY (user_id)       REFERENCES Users(user_id)
);

INSERT INTO Users (username, password_hash, role)
VALUES ('admin_olena', '12345', 'Адміністратор');
