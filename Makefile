.PHONY: build
ifeq ($(shell whoami),zackhsi)
    PORT := /dev/cu.usbmodem1051DB36C04C2
else
    PORT := /dev/cu.usbmodem14101
endif
FQBN := arduino:renesas_uno:unor4wifi
PROJECT_NAME := ServoArt

build:
	arduino-cli compile --fqbn ${FQBN} ${PROJECT_NAME}

setup:
	./setup.sh

run: build
	arduino-cli upload -p ${PORT} --fqbn ${FQBN} ${PROJECT_NAME}

logs: 
	arduino-cli monitor -p ${PORT} --fqbn ${FQBN}