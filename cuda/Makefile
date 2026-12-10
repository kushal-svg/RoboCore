NVCC ?= nvcc
ARCH ?= sm_120
all: build/inflate
build/inflate: inflate.cu
	mkdir -p build
	$(NVCC) -O3 -arch=$(ARCH) $< -o $@
bench: all
	./build/inflate 1024 2 --bench
.PHONY: all bench
