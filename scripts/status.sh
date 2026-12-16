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
fi

POSTGRES_CONTAINER="${POSTGRES_CONTAINER:-sis-postgres}"
APP_CONTAINER="${APP_CONTAINER:-sis-app}"
DOCKER_NETWORK="${DOCKER_NETWORK:-sis-net}"
POSTGRES_VOLUME="${POSTGRES_VOLUME:-sis-pgdata}"

echo "=== Containers ==="
docker ps -a --filter "name=${POSTGRES_CONTAINER}" --filter "name=${APP_CONTAINER}"

echo "=== Network ==="
docker network inspect "$DOCKER_NETWORK" --format '{{.Name}} ({{.Driver}})' 2>/dev/null || echo "Network not found: $DOCKER_NETWORK"

echo "=== Volume ==="
docker volume inspect "$POSTGRES_VOLUME" --format '{{.Name}} ({{.Driver}})' 2>/dev/null || echo "Volume not found: $POSTGRES_VOLUME"
