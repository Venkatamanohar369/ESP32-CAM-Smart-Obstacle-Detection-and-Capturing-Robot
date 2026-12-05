# Convenience wrapper for Linux/macOS:  make setup | config | build | flash-cam | flash-nano | monitor | test | doctor
SHELL := /bin/bash
R := ./scripts/robot.sh

.PHONY: help setup config build flash-cam flash-nano monitor test doctor find clean
help:        ; @$(R) help
setup:       ; @$(R) setup
config:      ; @$(R) config
build:       ; @$(R) build all
flash-cam:   ; @$(R) flash-cam $(PORT)
flash-nano:  ; @$(R) flash-nano $(PORT)
monitor:     ; @$(R) monitor-cam $(PORT)
test:        ; @$(R) test
doctor:      ; @$(R) doctor
find:        ; @$(R) find
clean:       ; @$(R) clean
