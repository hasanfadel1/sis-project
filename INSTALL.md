# Installation Guide — Student Information System (SIS)

## Prerequisites
- Ubuntu / Linux environment
- Docker Engine (Bash orchestration scripts; Docker Compose is not used)
- `g++` (C++17), `make`, `libpqxx-dev`, `libpq-dev`, and `shellcheck`
- `.env` configured from `.env.example`

## Setup Steps
1. Clone the repository:
   ```bash
   git clone [https://github.com/hasanfadell/sis-project.git](https://github.com/hasanfadell/sis-project.git)
   cd sis-project
cp .env.example .env
./scripts/start.sh
./scripts/status.sh
make clean
make
make test
./scripts/stop.sh
./scripts/reset.sh
