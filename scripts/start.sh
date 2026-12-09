#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

if [[ ! -f "$ENV_FILE" ]]; then
    echo "Hata: .env dosyası bulunamadı. Lütfen .env.example dosyasını .env olarak kopyalayın." >&2
    exit 1
fi

set -a
# shellcheck source=/dev/null
source "$ENV_FILE"
set +a

if ! docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    echo "Docker ağı oluşturuluyor: $DOCKER_NETWORK"
    docker network create --driver bridge "$DOCKER_NETWORK" >/dev/null
else
    echo "Docker ağı zaten mevcut: $DOCKER_NETWORK"
fi

if ! docker volume inspect "$POSTGRES_VOLUME" >/dev/null 2>&1; then
    echo "Docker volume oluşturuluyor: $POSTGRES_VOLUME"
    docker volume create "$POSTGRES_VOLUME" >/dev/null
else
    echo "Docker volume zaten mevcut: $POSTGRES_VOLUME"
fi

if docker ps -a --format '{{.Names}}' | grep -qx "$POSTGRES_CONTAINER"; then
    if ! docker ps --format '{{.Names}}' | grep -qx "$POSTGRES_CONTAINER"; then
        echo "Durdurulmuş PostgreSQL konteyneri başlatılıyor: $POSTGRES_CONTAINER"
        docker start "$POSTGRES_CONTAINER" >/dev/null
    else
        echo "PostgreSQL konteyneri zaten çalışıyor: $POSTGRES_CONTAINER"
    fi
else
    echo "Yeni PostgreSQL konteyneri oluşturuluyor: $POSTGRES_CONTAINER"
    docker run -d \
        --name "$POSTGRES_CONTAINER" \
        --network "$DOCKER_NETWORK" \
        -e POSTGRES_DB="$POSTGRES_DB" \
        -e POSTGRES_USER="$POSTGRES_USER" \
        -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
        -v "$POSTGRES_VOLUME":/var/lib/postgresql/data \
        postgres:16-alpine >/dev/null
fi

echo "PostgreSQL bağlantısı bekleniyor..."
for _ in {1..30}; do
    if docker exec "$POSTGRES_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        echo "PostgreSQL hazır! ($POSTGRES_CONTAINER)"
        exit 0
    fi
    sleep 1
done

echo "Hata: PostgreSQL 30 saniye içinde hazır hale gelmedi." >&2
exit 1
EOf
chmod +x scripts/start.sh
