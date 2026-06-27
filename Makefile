BUILD_DIR := build
SPEED     ?= 500

.PHONY: all build run-2x2 demo clean

all: build

build:
	@mkdir -p $(BUILD_DIR)
	@cd $(BUILD_DIR) && cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON 2>&1 | tail -3
	@cd $(BUILD_DIR) && $(MAKE) -j$(shell nproc 2>/dev/null || sysctl -n hw.logicalcpu 2>/dev/null || echo 4)
	@echo "Build complete."

run-2x2: build
	./$(BUILD_DIR)/matmul_2x2 --speed $(SPEED)

demo: build
	./$(BUILD_DIR)/matmul_2x2 --speed 300

clean:
	rm -rf $(BUILD_DIR)

help:
	@echo "Targets:"
	@echo "  make build              Build the project"
	@echo "  make run-2x2            Run 2x2 demo (default 500 ms/cycle)"
	@echo "  make run-2x2 SPEED=200  Run faster (smaller = faster)"
	@echo "  make run-2x2 SPEED=0    Run without visualization"
	@echo "  make demo               Quick demo at 300 ms/cycle"
	@echo "  make clean              Remove build artifacts"
