CMAKE ?= cmake
BUILD_DIR ?= build
BUILD_TYPE ?= Release

.PHONY: all configure build run clean

all: build

configure:
	@echo "Configuring the project and checking dependencies..."
	"$(CMAKE)" -S . -B "$(BUILD_DIR)" -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)

build: configure
	@echo "Building Murky..."
	"$(CMAKE)" --build "$(BUILD_DIR)" --config $(BUILD_TYPE)

run: build
	"$(CMAKE)" --build "$(BUILD_DIR)" --target run --config $(BUILD_TYPE)

clean:
	"$(CMAKE)" -E rm -rf "$(BUILD_DIR)"
