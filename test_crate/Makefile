RUST_SRC_DIR = .
RUST_LIB = test_crate
RUST_PROFILE = release
RUST_OUT = ${UBX_BUILD_DIR}/updatebox
BOARD ?= linux

# Standard Linux
target_linux = x86_64-unknown-linux-gnu

# ESP32 boards (require special ESP-IDF toolchain)
target_esp32s3_devkitm = xtensa-esp32-espidf
target_esp32s3_devkitc = xtensa-esp32-espidf
target_esp32c3_devkitm = riscv32imc-unknown-none-elf

# ARM Cortex-M boards
target_rpi_pico2 = thumbv8m.base-none-eabi
target_bbc_microbit_v2 = thumbv7em-none-eabihf
target_nrf52840dk = thumbv7em-none-eabihf
target_nrf5340dk = thumbv8m.base-none-eabi
target_rpi_pico = thumbv6m-none-eabi
target_stm32f4_disco = thumbv7em-none-eabihf
target_stm32h573i_dk = thumbv8m.main-none-eabihf
target_arduino_nano_33_ble = thumbv7em-none-eabihf
target_arduino_nano_33_iot = thumbv6m-none-eabi
target_nucleo_wba52cg = thumbv8m.main-none-eabihf

# QEMU targets for testing
target_qemu_cortex_m3 = thumbv7m-none-eabi
target_qemu_cortex_m0 = thumbv6m-none-eabi
target_qemu_riscv32 = riscv32imac-unknown-none-elf

# Native simulation target
target_native_sim = i686-unknown-linux-gnu

# Resolve the target triple for the selected board
RUST_TARGET := $(target_${BOARD})

# =============================================================================
# Build targets and dependencies
# =============================================================================

.PHONY: clean default build test

default: build

# Common cargo build arguments - reused across xtensa and non-xtensa build scenarios
CARGO_BUILD_ARGS = --workspace --no-default-features --config $(RUST_SRC_DIR)/Cargo.toml --target $(RUST_TARGET) --profile $(RUST_PROFILE) --quiet

# ESP32 specific setup - only search if not set or file doesn't exist
ifeq ($(and $(LIBCLANG_ESP_PATH),$(wildcard $(LIBCLANG_ESP_PATH))),)
	LIBCLANG_ESP_PATH := $(shell find $(HOME)/.rustup/toolchains/esp/ -name "libclang.so")
endif

build: $(RUST_OUT)/lib$(RUST_LIB).a

$(RUST_OUT)/lib$(RUST_LIB).a: $(shell find -name '*.rs')
ifeq ($(RUST_TARGET),xtensa-esp32-espidf)
	# ESP32 build path - requires special toolchain and libclang setup
	$(if $(LIBCLANG_ESP_PATH),,$(error ESP libclang files not found, check if the Rust Toolchains are correctly installed))
	LIBCLANG_PATH=$(LIBCLANG_ESP_PATH) cargo +esp -Z build-std build $(CARGO_BUILD_ARGS)
else
	# Standard embedded Rust build path
	@cargo build $(CARGO_BUILD_ARGS)
endif
	@mkdir -p ${RUST_OUT}/lib
	@cp $(RUST_SRC_DIR)/target/$(RUST_TARGET)/$(RUST_PROFILE)/lib$(RUST_LIB).a $(RUST_OUT)/lib/
	@cp -r $(RUST_SRC_DIR)/target/$(RUST_TARGET)/$(RUST_PROFILE)/build/ubx-export/include $(RUST_OUT)/

test:
	cargo test --workspace --features=tests

clean: 
	@cargo clean

