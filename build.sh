#!/usr/bin/env bash
set -e

HERE="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="$HERE/build"

echo "Cleaning old build dir..."
rm -rf "$BUILD_DIR"
mkdir -p "$BUILD_DIR"

echo "Running phpize..."
phpize

echo "Configuring..."
./configure --enable-customrandom

echo "Making..."
make -j$(nproc || echo 1)

# Find produced .so (module name depends on extensionname)
SO_FILE="$(pwd)/modules/custom_random.so"
if [ ! -f "$SO_FILE" ]; then
    echo "Error: built module not found at $SO_FILE"
    exit 1
fi

cp "$SO_FILE" "$BUILD_DIR/"
echo "Copied $SO_FILE -> $BUILD_DIR/"

echo "Build finished. Extension located at: $BUILD_DIR/$(basename $SO_FILE)"
echo
echo "To test run:"
echo "  php -d extension=$BUILD_DIR/$(basename $SO_FILE) -f test.php"
