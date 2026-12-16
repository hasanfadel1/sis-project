#!/usr/bin/env bash
set -euo pipefail

# shellcheck source=/dev/null
set -a && source .env && set +a

docker network inspect sis-net >/dev/null 2>&1 || docker network create sis-net
docker volume inspect sis-pgdata >/dev/null 2>&1 || docker volume create sis-pgdata

if docker ps -a --format '{{.Names}}' | grep -qx 'sis-postgres'; then
  docker start sis-postgres >/dev/null
else
  docker run -d \
    --name sis-postgres \
    --network sis-net \
    -p 127.0.0.1:5432:5432 \
    -e POSTGRES_USER="$POSTGRES_USER" \
    -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
    -e POSTGRES_DB="$POSTGRES_DB" \
    -v sis-pgdata:/var/lib/postgresql/data \
    postgres:16-alpine >/dev/null
fi

echo "PostgreSQL hazır! (sis-postgres)"
