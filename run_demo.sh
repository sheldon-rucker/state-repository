#!/bin/bash

# State Repository Demo Script
# Launches the server and client for interactive testing

set -e

SOCKET_PATH="/tmp/state_repo_demo.sock"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$SCRIPT_DIR/build"

# Build if needed
if [[ ! -f "$BUILD_DIR/state_server" ]] || [[ ! -f "$BUILD_DIR/state_client" ]]; then
    echo "Building project..."
    cmake -B "$BUILD_DIR" -S "$SCRIPT_DIR"
    cmake --build "$BUILD_DIR"
fi

# Clean up any existing socket
rm -f "$SOCKET_PATH"

# Function to clean up on exit
cleanup() {
    echo ""
    echo "Shutting down server..."
    if [[ -n "$SERVER_PID" ]] && kill -0 "$SERVER_PID" 2>/dev/null; then
        kill "$SERVER_PID" 2>/dev/null || true
        wait "$SERVER_PID" 2>/dev/null || true
    fi
    rm -f "$SOCKET_PATH"
    echo "Done."
}

trap cleanup EXIT

# Start server in background
echo "Starting server on $SOCKET_PATH..."
"$BUILD_DIR/state_server" "$SOCKET_PATH" &
SERVER_PID=$!

# Wait for server to be ready
sleep 0.5

# Check if server started successfully
if ! kill -0 "$SERVER_PID" 2>/dev/null; then
    echo "Error: Server failed to start"
    exit 1
fi

echo "Server running (PID: $SERVER_PID)"
echo ""
echo "=== State Repository Client ==="
echo "Commands: SET <key> <value>, GET <key>, LIST, DELETE <key>, HELP, QUIT"
echo ""

# Run client interactively
"$BUILD_DIR/state_client" "$SOCKET_PATH"
