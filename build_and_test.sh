#!/bin/bash
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${SCRIPT_DIR}/build"

echo "==> Configuring..."
cmake -B "$BUILD_DIR" -S "$SCRIPT_DIR"

echo "==> Building..."
cmake --build "$BUILD_DIR"

echo "==> Running tests..."
ctest --test-dir "$BUILD_DIR" --output-on-failure

echo "==> Done"
