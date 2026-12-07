# Third-party licenses

The Windows release of Bagh Chal ships these libraries as unmodified DLLs from the
[MSYS2](https://www.msys2.org) UCRT64 packages. Each one keeps its own license, included in this folder.

| DLL | Library and version | License | File | Source code |
| --- | --- | --- | --- | --- |
| `allegro-5.2.dll`, `allegro_*-5.2.dll` | Allegro 5.2.11.3 | zlib | [allegro.txt](allegro.txt) | https://github.com/liballeg/allegro5 |
| `libopenal-1.dll` | OpenAL Soft 1.25.2 | LGPL 2 | [openal-soft.txt](openal-soft.txt) | https://github.com/kcat/openal-soft/tree/1.25.2 |
| `libdumb.dll` | DUMB 2.0.3 | DUMB license (zlib-style) | [dumb.txt](dumb.txt) | https://github.com/kode54/dumb |
| `libFLAC.dll` | libFLAC 1.5.0 | BSD-3-Clause (Xiph) | [flac.txt](flac.txt) | https://github.com/xiph/flac |
| `libogg-0.dll` | libogg 1.3.6 | BSD-3-Clause | [libogg.txt](libogg.txt) | https://github.com/xiph/ogg |
| `libvorbis-0.dll`, `libvorbisfile-3.dll` | libvorbis 1.3.7 | BSD-3-Clause | [libvorbis.txt](libvorbis.txt) | https://github.com/xiph/vorbis |
| `libopus-0.dll` | Opus 1.6.1 | BSD-3-Clause | [opus.txt](opus.txt) | https://github.com/xiph/opus |
| `libopusfile-0.dll` | opusfile 0.12 | BSD-3-Clause | [opusfile.txt](opusfile.txt) | https://github.com/xiph/opusfile |
| `libwebp-7.dll`, `libsharpyuv-0.dll` | libwebp 1.6.0 | BSD-3-Clause | [libwebp.txt](libwebp.txt) | https://chromium.googlesource.com/webm/libwebp |
| `libgcc_s_seh-1.dll`, `libstdc++-6.dll` | GCC 16.2.0 runtime | GPL 3 with the GCC Runtime Library Exception | [gcc-runtime-library-exception.txt](gcc-runtime-library-exception.txt), [gcc-GPL-3.txt](gcc-GPL-3.txt) | https://gcc.gnu.org |
| `libwinpthread-1.dll` | mingw-w64 winpthreads | MIT and BSD-3-Clause | [winpthreads.txt](winpthreads.txt) | https://github.com/mingw-w64/mingw-w64 |

MSYS2 package build scripts and sources: https://github.com/msys2/MINGW-packages

OpenAL Soft is under the LGPL. The DLL is the unmodified MSYS2 build and can be replaced with any
compatible `libopenal-1.dll`. Its source code is at the link above.

The GCC Runtime Library Exception allows shipping `libgcc` and `libstdc++` with programs
of any license.
