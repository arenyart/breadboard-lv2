UNAME_S := $(shell uname -s 2>/dev/null || echo Linux)

ifeq ($(UNAME_S),Darwin)
  CXX      ?= clang++
  LIBEXT   ?= dylib
  CXXFLAGS ?= -std=c++17 -O3 -fno-math-errno -fno-trapping-math -Wall -Wextra -fPIC -fvisibility=hidden
  LDFLAGS  ?= -dynamiclib -Wl,-undefined,error -lm
  LV2DIR   ?= $(HOME)/Library/Audio/Plug-Ins/LV2
else ifneq (,$(findstring MINGW,$(UNAME_S))$(findstring MSYS,$(UNAME_S))$(findstring CYGWIN,$(UNAME_S)))
  CXX      ?= g++
  LIBEXT   ?= dll
  CXXFLAGS ?= -std=c++17 -O3 -fno-math-errno -fno-trapping-math -fno-exceptions -fno-rtti -Wall -Wextra -fvisibility=hidden
  LDFLAGS  ?= -shared -static-libgcc -static-libstdc++ -Wl,--no-undefined -s -lm
  LV2DIR   ?= C:/Program Files/Common Files/LV2
else
  CXX      ?= g++
  LIBEXT   ?= so
  CXXFLAGS ?= -std=c++17 -O3 -fno-math-errno -fno-trapping-math -Wall -Wextra -fPIC -fvisibility=hidden
  LDFLAGS  ?= -shared -Wl,--no-undefined -lm
  LV2DIR   ?= /var/modep/lv2
endif

LV2_CFLAGS  := -Ithird_party/lv2
LILV_CFLAGS := $(shell pkg-config --cflags lilv-0 lv2 2>/dev/null)
LILV_LIBS   := $(shell pkg-config --libs lilv-0 2>/dev/null)

BUNDLE   ?= build/breadboard.lv2

SRCS := \
	src/circuit/netlist.cpp \
	src/circuit/mna_solver.cpp \
	src/lv2/breadboard_lv2.cpp

MODGUI_FILES := \
	modgui/icon-breadboard.html \
	modgui/stylesheet-breadboard.css \
	modgui/script-breadboard.js \
	modgui/screenshot-breadboard.png \
	modgui/thumbnail-breadboard.png

.PHONY: all assets bundle linux aarch64 armhf win64 macos test test-circuit test-lv2 install clean

all: bundle

assets: modgui/screenshot-breadboard.png modgui/thumbnail-breadboard.png

modgui/screenshot-breadboard.png modgui/thumbnail-breadboard.png: tools/gen_assets.py
	python3 tools/gen_assets.py

bundle: assets $(BUNDLE)/breadboard.$(LIBEXT) $(BUNDLE)/manifest.ttl $(BUNDLE)/breadboard.ttl $(BUNDLE)/modgui.ttl
	mkdir -p $(BUNDLE)/modgui
	cp $(MODGUI_FILES) $(BUNDLE)/modgui/
	@echo "Built LV2 bundle: $(BUNDLE) (breadboard.$(LIBEXT))"

$(BUNDLE)/breadboard.$(LIBEXT): $(SRCS) src/circuit/components.hpp src/circuit/netlist.hpp src/circuit/mna_solver.hpp src/circuit/presets.hpp
	mkdir -p $(BUNDLE)
	$(CXX) $(CXXFLAGS) -Isrc $(LV2_CFLAGS) $(SRCS) -o $@ $(LDFLAGS)

$(BUNDLE)/manifest.ttl: ttl/manifest.ttl
	mkdir -p $(BUNDLE)
	sed 's/breadboard\.so/breadboard.$(LIBEXT)/g' $< > $@

$(BUNDLE)/breadboard.ttl: ttl/breadboard.ttl
	mkdir -p $(BUNDLE)
	cp $< $@

$(BUNDLE)/modgui.ttl: ttl/modgui.ttl
	mkdir -p $(BUNDLE)
	cp $< $@

# Native Linux x86_64 bundle
linux:
	$(MAKE) bundle \
		BUNDLE=build/linux-x86_64/breadboard.lv2 \
		LIBEXT=so \
		CXX=g++ \
		CXXFLAGS="-std=c++17 -O3 -fno-math-errno -fno-trapping-math -Wall -Wextra -fPIC -fvisibility=hidden" \
		LDFLAGS="-shared -Wl,--no-undefined -lm"

# Cross-compile ready-to-deploy 64-bit Raspberry Pi (Bookworm/Bullseye arm64) MODEP bundle
aarch64:
	$(MAKE) bundle \
		BUNDLE=build/aarch64/breadboard.lv2 \
		LIBEXT=so \
		CXX=aarch64-linux-gnu-g++ \
		CXXFLAGS="-std=c++17 -O3 -mcpu=cortex-a72 -fno-math-errno -fno-trapping-math -fno-exceptions -fno-rtti -DBREADBOARD_COMPAT_GLIBCXX -Wall -Wextra -fPIC -fvisibility=hidden" \
		LDFLAGS="-shared -Wl,--wrap=_ZSt28__throw_bad_array_new_lengthv -Wl,--no-undefined -lm"

# Cross-compile ready-to-deploy 32-bit Raspberry Pi (Patchbox OS / Bullseye armhf) MODEP bundle
armhf:
	$(MAKE) bundle \
		BUNDLE=build/armhf/breadboard.lv2 \
		LIBEXT=so \
		CXX=arm-linux-gnueabihf-g++ \
		CXXFLAGS="-std=c++17 -O3 -march=armv7-a -mfpu=neon-vfpv4 -mfloat-abi=hard -Wno-psabi -fno-math-errno -fno-trapping-math -fno-exceptions -fno-rtti -DBREADBOARD_COMPAT_GLIBCXX -Wall -Wextra -fPIC -fvisibility=hidden" \
		LDFLAGS="-shared -Wl,--wrap=_ZSt28__throw_bad_array_new_lengthv -Wl,--no-undefined -lm"

# Cross-compile (from Linux) or natively build standalone Windows x64 LV2 bundle (no MinGW DLL deps)
WIN64_CXX ?= x86_64-w64-mingw32-g++
win64:
	$(MAKE) bundle \
		BUNDLE=build/win64/breadboard.lv2 \
		LIBEXT=dll \
		CXX=$(WIN64_CXX) \
		CXXFLAGS="-std=c++17 -O3 -fno-math-errno -fno-trapping-math -fno-exceptions -fno-rtti -Wall -Wextra -fvisibility=hidden" \
		LDFLAGS="-shared -static-libgcc -static-libstdc++ -Wl,--no-undefined -s -lm"

# Native macOS Universal (Apple Silicon arm64 + Intel x86_64) LV2 bundle (run on macOS)
macos:
	$(MAKE) bundle \
		BUNDLE=build/macos/breadboard.lv2 \
		LIBEXT=dylib \
		CXX=clang++ \
		CXXFLAGS="-std=c++17 -O3 -arch arm64 -arch x86_64 -mmacosx-version-min=11.0 -fno-math-errno -fno-trapping-math -Wall -Wextra -fPIC -fvisibility=hidden" \
		LDFLAGS="-dynamiclib -arch arm64 -arch x86_64 -mmacosx-version-min=11.0 -Wl,-undefined,error -lm"

test: test-circuit test-lv2

test-circuit:
	mkdir -p build/tests
	$(CXX) -std=c++17 -O3 -fno-math-errno -fno-trapping-math -Wall -Wextra -Isrc \
		src/circuit/netlist.cpp src/circuit/mna_solver.cpp tests/test_circuit.cpp \
		-o build/tests/test_circuit -lm
	./build/tests/test_circuit

test-lv2: bundle
	mkdir -p build/tests
	$(CXX) -std=c++17 -O2 -Wall -Wextra -Isrc $(LILV_CFLAGS) \
		tests/test_lv2_host.cpp -o build/tests/test_lv2_host $(LILV_LIBS) -lm
	./build/tests/test_lv2_host $(BUNDLE)/

install: bundle
	mkdir -p "$(DESTDIR)$(LV2DIR)"
	rm -rf "$(DESTDIR)$(LV2DIR)/breadboard.lv2"
	cp -r $(BUNDLE) "$(DESTDIR)$(LV2DIR)/breadboard.lv2"
	@echo "Installed breadboard.lv2 to $(DESTDIR)$(LV2DIR)/breadboard.lv2"

clean:
	rm -rf build
