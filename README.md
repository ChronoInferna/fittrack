# FitTrack

## Running with Docker Compose

Build and start the database and FitTrack server in the background:

```bash
docker compose up --build -d
```

_(Note: if you omit `-d`, the terminal will stay attached after printing `Loading key from: assets/server.key`. That is normal, as the server is running and waiting for requests.)_

By default, the database name, username, and password are all `fittrack`. You can override them with environment variables or a `.env` file:

```bash
POSTGRES_USER=myuser POSTGRES_PASSWORD=mypass POSTGRES_DB=fittrack docker compose up --build -d
```

Once running, open the app in your browser:

- HTTP: `http://localhost:8443`
- HTTPS: `https://localhost:8080` (uses a self-signed certificate generated during the build)

To check status or stop everything:

```bash
docker compose ps
docker compose down
```

Add `-v` (`docker compose down -v`) if you also want to wipe the database volume (needed if you change `POSTGRES_USER`, `POSTGRES_PASSWORD`, or `POSTGRES_DB` after initial startup).
