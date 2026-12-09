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

IMAGE_TAG="${1:-$DOCKERHUB_IMAGE}"

echo "Docker imajı derleniyor: $IMAGE_TAG"
docker build -t "$IMAGE_TAG" "$PROJECT_ROOT"

echo "Docker Hub'a yükleniyor: $IMAGE_TAG"
docker push "$IMAGE_TAG"

echo "Başarıyla yayınlandı: $IMAGE_TAG"
