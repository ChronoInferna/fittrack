# syntax=docker/dockerfile:1

#
# Backend
#
FROM ubuntu:24.04 AS backend-builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    autoconf \
    automake \
    build-essential \
    ca-certificates \
    cmake \
    libtool \
    m4 \
    ninja-build \
    perl \
    pkg-config \
    python3 \
    python3-pip \
    python3-venv \
    && rm -rf /var/lib/apt/lists/*

RUN python3 -m venv /opt/conan \
    && /opt/conan/bin/pip install --no-cache-dir conan
ENV PATH="/opt/conan/bin:${PATH}"

RUN conan profile detect --force

WORKDIR /src

COPY CMakeLists.txt CMakePresets.json conanfile.py conan_provider.cmake ./
COPY shared ./shared
COPY backend ./backend

RUN cmake --preset release \
        -Dfittrack_BUILD_BACKEND=ON \
        -Dfittrack_BUILD_BACKEND_TESTS=OFF \
    && cmake --build --preset release --target fittrack_backend

#
# Frontend
#
FROM emscripten/emsdk:4.0.7 AS frontend-builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates \
    libglib2.0-0 \
    ninja-build \
    p7zip-full \
    python3 \
    python3-pip \
    python3-venv \
    && rm -rf /var/lib/apt/lists/*

RUN python3 -m venv /opt/tools \
    && /opt/tools/bin/pip install --no-cache-dir \
        "cmake>=3.28" \
        aqtinstall \
        conan
ENV PATH="/opt/tools/bin:${PATH}"

RUN conan profile detect --force

RUN aqt install-qt linux desktop 6.11.2 linux_gcc_64 -O /opt/Qt \
    && aqt install-qt all_os wasm 6.11.2 wasm_singlethread -O /opt/Qt

WORKDIR /src

COPY CMakeLists.txt CMakePresets.json conanfile.py conan_provider.cmake ./
COPY shared ./shared
COPY frontend ./frontend

RUN cmake \
        -G Ninja \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_C_COMPILER="${EMSDK}/upstream/emscripten/emcc" \
        -DCMAKE_CXX_COMPILER="${EMSDK}/upstream/emscripten/em++" \
        -Dfittrack_BUILD_FRONTEND=ON \
        -Dfittrack_BUILD_BACKEND=OFF \
        -Dfittrack_BUILD_BACKEND_TESTS=OFF \
        -DCMAKE_TOOLCHAIN_FILE="/opt/Qt/6.11.2/wasm_singlethread/lib/cmake/Qt6/qt.toolchain.cmake" \
        -DQT_CHAINLOAD_TOOLCHAIN_FILE="${EMSDK}/upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake" \
        -DQT_HOST_PATH="/opt/Qt/6.11.2/gcc_64" \
        -DCMAKE_PROJECT_TOP_LEVEL_INCLUDES="/src/conan_provider.cmake" \
        -B build/frontend-release \
        -S . \
    && cmake --build build/frontend-release --target fittrack_frontend

#
# Runtime image
#
FROM ubuntu:24.04 AS runtime

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates \
    libstdc++6 \
    openssl \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --from=backend-builder /src/build/release/backend/fittrack_backend /app/fittrack_backend
COPY assets /app/assets

COPY --from=frontend-builder \
    /src/build/frontend-release/frontend/fittrack_frontend.js \
    /src/build/frontend-release/frontend/fittrack_frontend.wasm \
    /src/build/frontend-release/frontend/qtloader.js \
    /app/assets/

RUN chmod +x /app/assets/generate_certificates.sh \
    && /app/assets/generate_certificates.sh \
    && sed -i '/"listeners"/,/"db_clients"/ s/"address": "[^"]*"/"address": "0.0.0.0"/' /app/assets/config.json

EXPOSE 8080 8443

# Run the backend with the ability to override database configuration via environment variables
CMD ["sh", "-c", "if [ -w /app/assets/config.json ]; then [ -n \"${DB_HOST:-}\" ] && sed -i \"s|\\\"host\\\": \\\"[^\\\"]*\\\"|\\\"host\\\": \\\"${DB_HOST}\\\"|\" /app/assets/config.json; [ -n \"${DB_NAME:-}\" ] && sed -i \"s|\\\"dbname\\\": \\\"[^\\\"]*\\\"|\\\"dbname\\\": \\\"${DB_NAME}\\\"|\" /app/assets/config.json; [ -n \"${DB_USER:-}\" ] && sed -i \"s|\\\"user\\\": \\\"[^\\\"]*\\\"|\\\"user\\\": \\\"${DB_USER}\\\"|\" /app/assets/config.json; [ -n \"${DB_PASSWORD:-}\" ] && sed -i \"s|\\\"passwd\\\": \\\"[^\\\"]*\\\"|\\\"passwd\\\": \\\"${DB_PASSWORD}\\\"|\" /app/assets/config.json; fi && exec /app/fittrack_backend"]
