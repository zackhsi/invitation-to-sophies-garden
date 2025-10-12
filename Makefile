.PHONY: build
PROJECT_NAME := ServoArt

build:
	arduino-cli compile --fqbn arduino:renesas_uno:unor4wifi ${PROJECT_NAME}

setup:
	./setup.sh

run: build
	arduino-cli upload -p /dev/cu.usbmodem14101 --fqbn arduino:renesas_uno:unor4wifi ${PROJECT_NAME}