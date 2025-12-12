.PHONY: clean default build run

BUILD_DIR := /media/aleccondry/linux_extra/testing/standalone_bindings/build
SRC_DIR ?=
OVERRIDE_OPTION ?=
VERBOSE ?= 1

default: run

all: over select callbacks

over:
	@echo "\n========================================"
	@echo "Testing OVERRIDE"
	@echo "========================================\n"
	@$(MAKE) run SRC_DIR=system/override OVERRIDE_OPTION="TEST_OVERRIDE=1" --no-print-directory

select:
	@echo "\n========================================"
	@echo "Testing SELECT"
	@echo "========================================\n"
	@$(MAKE) run SRC_DIR=system/select OVERRIDE_OPTION="TEST_SELECT=1" --no-print-directory

callbacks:
	@echo "\n========================================"
	@echo "Testing CALLBACKS"
	@echo "========================================\n"
	@$(MAKE) run SRC_DIR=system/callbacks OVERRIDE_OPTION="TEST_CALLBACKS=1" --no-print-directory

build_c:
	@rm -rf $(BUILD_DIR)
	@if [ "$(VERBOSE)" -eq "0" ]; \
	then \
		cd $(SRC_DIR) && \
		cmake -B $(BUILD_DIR) . $(CFG) > /dev/null 2>&1 && \
		cd $(BUILD_DIR) && $(MAKE) --no-print-directory > /dev/null 2>&1; \
	else \
		cd $(SRC_DIR) && \
		cmake -B $(BUILD_DIR) . $(CFG) && \
		cd $(BUILD_DIR) && $(MAKE) --no-print-directory; \
	fi

run: build_c
	@if [ "$(VERBOSE)" -eq "0" ]; 
	then \
		cd test_crate && $(OVERRIDE_OPTION) UBX_BUILD_DIR=$(BUILD_DIR) cargo run --quiet 2>&1 | tee cargo_run.log; \
	else \
		cd test_crate && $(OVERRIDE_OPTION) UBX_BUILD_DIR=$(BUILD_DIR) cargo run; \
	fi
	

clean:
	cd test_crate && cargo clean
	rm -rf $(BUILD_DIR)
