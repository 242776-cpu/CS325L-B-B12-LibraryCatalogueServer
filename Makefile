.PHONY: configure build test run graphs headless-test clean
BUILD_DIR ?= build
BUILD_JOBS ?= $(shell nproc)

configure:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON -DB12_BUILD_GUI=ON

build: configure
	cmake --build $(BUILD_DIR) --parallel $(BUILD_JOBS)

test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure

run: build
	./$(BUILD_DIR)/app/library_catalogue_app

graphs: build
	cmake --build $(BUILD_DIR) --target generate_experiment_graphs --parallel $(BUILD_JOBS)

headless-test:
	BUILD_DIR=build-headless ./scripts/test_headless.sh

clean:
	rm -rf build build-headless build-ci
