-- FitTrack database schema (PostgreSQL).
-- Load it into your local database with:
--   psql -d fittrack -f backend/db/schema.sql

CREATE TABLE IF NOT EXISTS users (
  id            SERIAL PRIMARY KEY,
  username      VARCHAR(255) NOT NULL UNIQUE,
  password      VARCHAR(255) NOT NULL,
  organization  VARCHAR(100), -- Only used by gym accounts
  account_type  VARCHAR(20)  NOT NULL
                CHECK (account_type IN ('user', 'gym'))
);

CREATE TABLE IF NOT EXISTS muscle_groups (
    id   SERIAL PRIMARY KEY,
    name VARCHAR(255) NOT NULL UNIQUE
);

CREATE TABLE IF NOT EXISTS workouts (
    id   SERIAL PRIMARY KEY,
    name VARCHAR(255) NOT NULL
);

CREATE TABLE IF NOT EXISTS workout_muscle_groups (
    workout_id      INTEGER REFERENCES workouts(id) ON DELETE CASCADE,
    muscle_group_id INTEGER REFERENCES muscle_groups(id) ON DELETE CASCADE,

    PRIMARY KEY (workout_id, muscle_group_id)
);
