CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
LIBS = -lbe -ltracker -ltranslation -lz
.DELETE_ON_ERROR:

all: TheHiveLauncher

TheHiveLauncher: src/TheHiveLauncher.cpp $(wildcard src/*.h) TheHiveLauncher.rsrc HiveIconTool
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -Wl,--export-dynamic $< -o $@ $(LIBS)
	xres -o $@ TheHiveLauncher.rsrc
	./HiveIconTool $@
	mimeset -f $@

TheHiveLauncher.rsrc: TheHiveLauncher.rdef
	rc -o $@ $<

check: TheHiveLauncher
	nm -D -C TheHiveLauncher | grep 'HexDockView::Instantiate(BMessage'

test:
	@set -e; for source in tests/*.cpp; do \
		$(CXX) $(CXXFLAGS) "$$source" -o TheHiveLauncher-test -lz; \
		./TheHiveLauncher-test; \
	done
	@rm -f TheHiveLauncher-test

clean:
	rm -f HiveIconTool TheHiveLauncher TheHiveLauncher.rsrc TheHiveLauncher-test
.PHONY: all check test clean

HiveIconTool: tools/SetIcon.cpp tools/IconData.h
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $< -o $@ -lbe

.PHONY: hpkg
hpkg:
	bash ./make-hpkg.sh
