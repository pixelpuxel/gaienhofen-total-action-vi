#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
mkdir -p Ansichten Mac/Build
clang++ -O3 -Wall -std=c++20 -fobjc-arc Mac/Capture.mm -framework Metal -framework Cocoa -framework MetalKit -framework QuartzCore -o Mac/Build/Capture
Mac/Build/Capture
