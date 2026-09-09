#!/bin/bash

echo "Installing dependencies..."

sudo apt update

sudo apt install -y \
g++ \
cmake \
make \
libncurses-dev

echo
echo "Dependencies installed successfully!"