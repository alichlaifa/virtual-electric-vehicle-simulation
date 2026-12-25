
#!/bin/bash

set -e

echo "===== Configuring CMake ====="
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug

echo "===== Building project ====="
cmake --build build -j$(nproc)

echo "===== Starting Vehicle Server ====="
./build/vehicle_server

