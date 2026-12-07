# Bagh Chal - Allegro 5 build (MSYS2 UCRT64)
#   make        build bagh_chal.exe and copy the DLLs it needs next to it
#   make clean

CXX      = g++
PKGS     = allegro-5 allegro_image-5 allegro_font-5 allegro_audio-5 allegro_acodec-5 allegro_dialog-5
CXXFLAGS = -O2 -Wall $(shell pkg-config --cflags $(PKGS))
LIBS     = $(shell pkg-config --libs $(PKGS)) -mwindows
BIN      = bagh_chal.exe

all: $(BIN) dlls

$(BIN): main.cpp resource.o
	$(CXX) $(CXXFLAGS) main.cpp resource.o -o $(BIN) $(LIBS)

# icon + version info
resource.o: bagh_chal.rc bagh_chal.ico
	windres bagh_chal.rc -O coff -o resource.o

# copy every non-Windows DLL the exe depends on (from /ucrt64/bin)
dlls: $(BIN)
	ldd $(BIN) | grep -i '/ucrt64/' | awk '{print $$3}' | xargs -r -I{} cp -u {} .

VERSION  = 2.0
RELNAME  = BagChal-$(VERSION)-win64
ASSETS   = bord.bmp tiger.bmp goat.bmp target.bmp pointer.bmp \
           background.WAV tiger.WAV goat.WAV clapping.WAV

# release/BagChal-<version>-win64.zip: exe + DLLs + images + sounds + README
release: all
	rm -rf release/$(RELNAME) release/$(RELNAME).zip
	mkdir -p release/$(RELNAME)
	cp $(BIN) *.dll $(ASSETS) README.md release/$(RELNAME)/
	cp -r LICENSES release/$(RELNAME)/
	cd release && zip -r -9 -q $(RELNAME).zip $(RELNAME)
	@echo "created release/$(RELNAME).zip"

clean:
	rm -f $(BIN) main.o resource.o *.dll
	rm -rf release

.PHONY: all dlls release clean
