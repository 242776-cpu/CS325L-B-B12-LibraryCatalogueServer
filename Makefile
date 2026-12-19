.PHONY: all build run test graphs xv6-test components headless-test clean
all: build
build:
	$(MAKE) -f lab/build.mk
run:
	bash run.sh
test:
	bash run.sh --test
graphs:
	bash run.sh --graphs
xv6-test:
	bash run.sh --kernel
components:
	bash scripts/build_and_test.sh
headless-test:
	bash scripts/test_headless.sh
clean:
	rm -rf .lab-bin build build-headless
