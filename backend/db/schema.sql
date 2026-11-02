-- FitTrack database schema (PostgreSQL).
-- Load it into your local database with:
--   psql -U fittrack -d fittrack -f backend/db/schema.sql

-- Matches the shared User class in shared/src/Structs/User.h.
CREATE TABLE IF NOT EXISTS users (
  id            SERIAL PRIMARY KEY,
  username      VARCHAR(255) NOT NULL UNIQUE,
  password_hash VARCHAR(255) NOT NULL,
  organization  VARCHAR(100), -- Only used by gym accounts
  account_type  VARCHAR(20)  NOT NULL
                CHECK (account_type IN ('user', 'gym'))
);
