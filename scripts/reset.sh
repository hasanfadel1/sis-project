#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

if [[ -f "$ENV_FILE" ]]; then
    set -a
    # shellcheck source=/dev/null
    source "$ENV_FILE"
    set +a
else
    DOCKER_NETWORK="sis-net"
    POSTGRES_VOLUME="sis-pgdata"
    POSTGRES_CONTAINER="sis-postgres"
    APP_CONTAINER="sis-app"
fi

echo "=== Ortam Sıfırlanıyor ==="

for container in "$APP_CONTAINER" "$POSTGRES_CONTAINER"; do
    if docker ps -a --format '{{.Names}}' | grep -qx "$container"; then
        echo "Konteyner kaldırılıyor: $container"
        docker rm -f "$container" >/dev/null
    fi
done

if docker volume inspect "$POSTGRES_VOLUME" >/dev/null 2>&1; then
    echo "Docker volume siliniyor: $POSTGRES_VOLUME"
    docker volume rm "$POSTGRES_VOLUME" >/dev/null
fi

if docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    echo "Docker ağı siliniyor: $DOCKER_NETWORK"
    docker network rm "$DOCKER_NETWORK" >/dev/null
fi

echo "Temizlik tamamlandı. Sistem yeniden başlatılıyor..."
"$SCRIPT_DIR/start.sh"
