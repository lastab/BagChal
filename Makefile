# Bagh Chal - Allegro 5 build (MSYS2 UCRT64)
#   make        build bagh_chal.exe and copy the DLLs it needs next to it
#   make clean

CXX      = g++
PKGS     = allegro-5 allegro_image-5 allegro_font-5 allegro_audio-5 allegro_acodec-5 allegro_dialog-5
CXXFLAGS = -O2 -Wall $(shell pkg-config --cflags $(PKGS))
LIBS     = $(shell pkg-config --libs $(PKGS)) -mwindows
BIN      = bagh_chal.exe

all: $(BIN) dlls

$(BIN): main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o $(BIN) $(LIBS)

# copy every non-Windows DLL the exe depends on (from /ucrt64/bin)
dlls: $(BIN)
	ldd $(BIN) | grep -i '/ucrt64/' | awk '{print $$3}' | xargs -r -I{} cp -u {} .

clean:
	rm -f $(BIN) main.o *.dll

.PHONY: all dlls clean
