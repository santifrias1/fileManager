#!/bin/bash

echo "Installing dependencies..."

sudo pacman -Syu --noconfirm

sudo pacman -S --needed \
gcc \
cmake \
make \
ncurses

echo
echo "Dependencies installed successfully!"