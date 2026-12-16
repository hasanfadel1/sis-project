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

echo "=== Stopping SIS Containers and Network ==="
for container in "$APP_CONTAINER" "$POSTGRES_CONTAINER"; do
if docker ps -a --format '{{.Names}}' | grep -qx "$container"; then
    echo "Removing container: $container"
    docker rm -f "$container" >/dev/null
fi
done

if docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
echo "Removing network: $DOCKER_NETWORK"
docker network rm "$DOCKER_NETWORK" >/dev/null
fi

echo "Stop completed."
