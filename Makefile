.PHONY: configure build test run clean
BUILD_DIR ?= build

configure:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON

build: configure
	cmake --build $(BUILD_DIR) --parallel 2

test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure

run: build
	./$(BUILD_DIR)/app/library_catalogue_app

clean:
	rm -rf $(BUILD_DIR)
