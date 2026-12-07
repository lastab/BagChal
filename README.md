#Bagchal
=======
this is a bord game with 4 tigers and 20 goats.tiger eats goat by jumping over a goat. and goat tries to trap tigers making tigers unable to make any move.  

##Goats
-------
20 Goats can be place on the board. after all goats are placed they can move one step at a time
##Tigers
--------
4 tigers exists in the board. If there is available position tiger can move there by one position
The tiger can also jump over a single goat killing the goat.
Bord
#####
size=5X5

Building (Allegro 5)
####################
The game was originally made with Dev-C++ 4.9.9.2 and Allegro 4. It is now ported to Allegro 5.

1. Install MSYS2 (https://www.msys2.org) and, in the **MSYS2 UCRT64** terminal, run:
   `pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-allegro mingw-w64-ucrt-x86_64-pkgconf make`
2. In this folder run `make`. It builds `bagh_chal.exe` and copies the DLLs it needs next to it.
3. Double-click `bagh_chal.exe`. Keep the .bmp/.WAV files in the same folder.

Controls: left click to place/select/move, right click to cancel a selection, Esc to quit, Y/N after a game.
