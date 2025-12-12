SAMPLE_NAME = user_stack
BUILD_DIR ?= ./build
CURR_TEST ?= callbacks
VERBOSE ?= 0

# Determine output redirection based on VERBOSE flag
ifeq ($(VERBOSE),1)
    REDIRECT :=
else
    REDIRECT := > /dev/null 2>&1
endif

.PHONY: default all over select callbacks build run clean

default: all

all: over select callbacks

over: clean
	@echo "\n========================================"
	@echo "Testing OVERRIDE"
	@echo "========================================\n"
	@$(MAKE) run CURR_TEST=override --no-print-directory

select: clean
	@echo "\n========================================"
	@echo "Testing SELECT"
	@echo "========================================\n"
	@$(MAKE) run CURR_TEST=select --no-print-directory

callbacks: clean
	@echo "\n========================================"
	@echo "Testing CALLBACKS"
	@echo "========================================\n"
	@$(MAKE) run CURR_TEST=callbacks --no-print-directory

run: build
	@echo "Running sample $(SAMPLE_NAME):"
	@$(BUILD_DIR)/$(SAMPLE_NAME)

build:
	@mkdir -p ./build && \
		cd ./build && \
		cmake -DCURR_TEST=$(CURR_TEST) .. $(REDIRECT) && \
		cmake --build . -- --no-print-directory $(REDIRECT) && \
		cd ..
	
clean:
# 	@cd ../test_crate && cargo clean
	@rm -rf build/

