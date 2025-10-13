#!/bin/bash

if ! command -v arduino-cli &> /dev/null; then
    echo "Error: arduino-cli is not installed."
    echo "Install it using:"
    echo "    brew install arduino-cli"
    echo "See https://arduino.github.io/arduino-cli/1.3/installation/ for more details."
    exit 1
fi

arduino-cli core update-index
arduino-cli core install arduino:renesas_uno
echo "Installed arduino:renesas_uno."

arduino-cli lib install Servo
echo "Installed Servo library."