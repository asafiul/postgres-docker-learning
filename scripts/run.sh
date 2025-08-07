#!/bin/bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"


if [ ! -f "$PROJECT_DIR/.env" ]; then
    exit 1
fi

export $(grep -v '^#' "$PROJECT_DIR/.env" | xargs)

if [ -z "$DB_PASSWORD" ]; then
    echo "DB_PASSWORD is required!"
    exit 1
fi

# if [ ! -d "$PROJECT_DIR/build" ] || [ ! -f "$PROJECT_DIR/build/app" ]; then
mkdir -p "$PROJECT_DIR/build"
cd "$PROJECT_DIR/build"
cmake ..
make
# fi

echo "🏃 Running application..."
cd "$PROJECT_DIR/build"
./app