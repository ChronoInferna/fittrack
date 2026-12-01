# FitTrack

## Downloading

Download via git:

```bash
git clone https://github.com/ChronoInferna/fittrack --config core.autocrlf=input
```

The configuration setting prevents a build crash on Windows.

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

You can also connect to the HTTPS port via the host's ip.
The application may not load if access via the HTTP port.

To check status or stop everything:

```bash
docker compose ps
docker compose down
```

Add `-v` (`docker compose down -v`) if you also want to wipe the database volume (needed if you change `POSTGRES_USER`, `POSTGRES_PASSWORD`, or `POSTGRES_DB` after initial startup).

## Additional Notes

The config.json file should not be changed. It is used internally by the program and is managed by the docker.

Browsers will say that the connection is insecure because it uses self-signed certificates. 
Usually, if you click the right buttons, browsers will allow access.

The program is incompatible with certain browsers.
Known compatible browsers:
  - Firefox (Windows, Linux)
  - Safari (iOS)

Chrome on iOS is known to be incompatible with the user interface.
Chrome and Microsoft Edge (and likely all Chromium-based browsers) cannot load the app over HTTPS due to the self-signed certificates.
