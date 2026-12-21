#!/bin/sh
export ARDUINO_DIRECTORIES_DATA="$PWD/.tools/data"
export ARDUINO_DIRECTORIES_USER="$PWD/.tools/user"
export ARDUINO_DIRECTORIES_DOWNLOADS="$PWD/.tools/downloads"
export ARDUINO_BUILD_CACHE_PATH="$PWD/.build/cache"
exec .tools/cli/arduino-cli "$@"
