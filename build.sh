#!/bin/sh
set -eu
cd "$(dirname "$0")"
"$(pkg-config --variable=libexecdir Qt6Core)/moc" maus.h -o moc_maus.cpp
g++ -std=c++20 -fPIC -O2 -Wall katzen.cpp moc_maus.cpp -o katzen-neu $(pkg-config --cflags --libs Qt6Widgets Qt6DBus) -lLayerShellQtInterface -llz4
mv katzen-neu katzen
QT_QPA_PLATFORM=offscreen ./katzen --preview
