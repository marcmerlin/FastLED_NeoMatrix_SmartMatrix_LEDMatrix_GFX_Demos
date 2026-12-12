#ifndef neomatrix_config_h
#define neomatrix_config_h


/* 
Yes, this file is a bit complicated looking, that's because it supports lots
of different hardware backends (listed below). A single define will let you
switch from one backend to another one without changing your code.
If you'd like to see this file (likely out of date somewhat) with a bunch of
defines removed, so it looks more flat, see neomatrix_config_tftonly.h
But this big file is the one I'll maintain instead of maintaining 5 or more
separate files, one per backend, when most of the code/init can be shared
between them.

All backends end up using the same Framebuffer::GFX as the base class
but SmartMatrix is sufficiently different to need its own exceptions and handling
(for one, with SmartMatrix, the buffer is actually handled by SmartMatrix whereas
the other libraries define their own FastLED CRGB buffer (RGB888) ).

Backends you should choose from (define 1):
- FRAMEBUFFER (dumb framebuffer that doens't display anywhere)
- SMARTMATRIX (if you are using the old SMARTMATRIX3, also define SMARTMATRIXV3)
- ILI9341
- ST7735_128b160
- ST7735_128b128
- SSD1331 (96x64 TFT)
- ESP32_HUB75_MATRIXPANEL_S3_PORTAL_64BY64 (or anything ESP32_HUB75_MATRIXPANEL)
- RP2XXX_HUB75_INTERSTATE75W_64BY64 (or anything RP2XXX_HUB75_PROTOMATTER)
- Everything below is NeoMatrix in different patterns:
  M24BY24 M32BY8X3 M16BY16T4 M64BY64 are 4 examples of NEOMATRIX defines
  (3 tiled 32x8, 4 tiled 16x16, and a single zigzag 64x64 array)
- ARDUINOONPC is auto defined by https://github.com/marcmerlin/ArduinoOnPc-FastLED-GFX-LEDMatrix
  - On ARM, we assume rPi and define RPIRGBPANEL
  - Elsewhere, we assume rendering on linux/X11
    - LINUX_RENDERER_X11 is the default with ArduinoOnPc-FastLED-GFX-LEDMatrix. It is slow!
    - LINUX_RENDERER_SDL can be defined in ArduinoOnPc-FastLED-GFX-LEDMatrix's Makefile

// For TFTs, there is original support from adafruit, but https://github.com/moononournation/Arduino_GFX/
// has better and faster support for many TFTs (ILI9341, ST7735*, SSD1331, etc...)
// define ADAFRUIT_TFT if you'd rather have the Adafruit drivers. I don't recommend them anymore.

LEDMATRIX is a separate define you'd set before including this file and
adds the LEDMatrix API if you need it.
The TL;DR is you shouldn't bother with it if you already have the GFX
and FastLED APIs, unless you can use fancy wavy scrolling colored fonts or the
sprite support in LEDMatrix.

You should not need to modify this file at all unless you are adding new matrix
definitions and/or changing pin mappings for TFT screens. To choose which backend
to use, set the define before you include the file.
*/

// vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv
// README README README README README README README README README README  README README README README
// If you have never used FastLED::NeoMatrix before, please try these 2 examples first
// https://github.com/marcmerlin/FastLED_NeoMatrix/tree/master/examples/matrixtest
// https://github.com/marcmerlin/FastLED_NeoMatrix/tree/master/examples/MatrixGFXDemo
// For FastLED just uncomment this line below (define M24BY24) and fix the matrix definition
// or use one of the other ones if they are closer ot your setup (M32BY8X3 M16BY16T4 M64BY64.
// For SmartMatrix, just use "#define SMARTMATRIX"
//
// Are all those defines confusing? Then look at neomatrix_config_tftonly.h with all the defines
// taken out and a single backend hardcoded.
// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

// Yes, you can simply define the backend you want here, or before you include this file
//#define M24BY24

// But let's allow a custom include here that can contain a single line like
// #define ESP32_HUB75_MATRIXPANEL_S3_PORTAL_64BY64
// or
// #define RP2XXX_HUB75_INTERSTATE75W_64BY64
#if __has_include("neomatrix_config_whichdefine.h")
    #include "neomatrix_config_whichdefine.h"
#endif


#if defined(ARDUINOONPC)
    // Those defines (including RPIRGBPANEL) come from makeNativeArduino.mk
    #if defined(RPI4)
	#pragma message "Detected ARDUINOONPC on rPi4, RPIRGBPANEL defined and will use FastLED_RPIRGBPanel_GFX"
    #elif defined(RPI02W)
	#pragma message "Detected ARDUINOONPC on rPi0 2 W, RPIRGBPANEL defined and will use FastLED_RPIRGBPanel_GFX"
    #elif defined(RPI3)
	#pragma message "Detected ARDUINOONPC on rPi3, RPIRGBPANEL defined and will use FastLED_RPIRGBPanel_GFX"
    #elif defined(RPILT3)
	#pragma message "Detected ARDUINOONPC on pre-rPi3, RPIRGBPANEL defined and will use FastLED_RPIRGBPanel_GFX"
    #else
	#ifndef LINUX_RENDERER_SDL
	    #pragma message "Detected ARDUINOONPC. Using LINUX_RENDERER_X11 Rendering via FastLED_ArduinoGFX_TFT. >>> This is Slow, are you sure you don't want LINUX_RENDERER_SDL? <<< "
	    #define LINUX_RENDERER_X11
	#else
            // Should be defined in ArduinoOnPc-FastLED-GFX-LEDMatrix/examples/Makefile
            #ifndef LINUX_RENDERER_SDL_SCALE
                #define LINUX_RENDERER_SDL_SCALE 4
            #endif
	    #pragma message "Detected ARDUINOONPC. Using LINUX_RENDERER_SDL FastLED_NeoMatrix Rendering."
	    #pragma message "Comment out LINUX_RENDERER_SDL for X11 rendering instead of SDL. Use + for brighter."
	#endif
    #endif
#endif



#include <Adafruit_GFX.h>
bool init_done = 0;
uint32_t tft_spi_speed;
#define ARRAY_SIZE(A) (sizeof(A) / sizeof((A)[0]))

// min/max are complicated. Arduino and ESP32 layers try to be helpful by using
// templates that take specific kinds of arguments, but those do not always work
// with mixed types:
// error: no matching function for call to 'max(byte&, int16_t&)'
// These defines get around this problem.
#define mmin(a,b) ((a<b)?(a):(b))
#define mmax(a,b) ((a>b)?(a):(b))

// The ESP32 FastLED defines below must be defined before FastLED.h is loaded
// They are not relevant if you don't actually use FastLED pixel output but cause
// no harm if we only include FastLED for its CRGB struct.
#if defined(CONFIG_IDF_TARGET_ESP32S3)
    //#define FASTLED_USES_ESP32S3_I2S
#elif defined(ESP32)
    // Enables the 16-way DMA parallel driver (LCD_CAM/I80 on ESP32-S3) instead of RMT5
    #define FASTLED_ESP32_I2S
#endif
#include <FastLED.h>

#ifdef LEDMATRIX
// Please use https://github.com/marcmerlin/LEDMatrix/ at least as recent as
// https://github.com/marcmerlin/LEDMatrix/commit/597ce703e924d45b2e676d6558c4c74a8ebc6991
// or https://github.com/Jorgen-VikingGod/LEDMatrix/commit/a11e74c8cd5b933021b6e15eb067280a52691449
// zero copy/no malloc code to work.
#include <LEDMatrix.h>
#endif


//============================================================================
// Ok, if you're doing matrices of displays, there is also a reasonable chance
// you'll be using SPIFFS or FATFS on flash, or an sdcard, so let's define it
// here (NeoMatrix-FastLED-IR actually also uses this to read a config file)
//============================================================================

// Note, you can use an sdcard on ESP32 or ESP8266 if you really want,
// but if your data fits in built in flash, why not use it?
// Use built in flash via SPIFFS/FATFS
// esp8266com/esp8266/libraries/SD/src/File.cpp
// ESP8266: http://esp8266.github.io/Arduino/versions/2.3.0/doc/filesystem.html#uploading-files-to-file-system
// ESP32: https://github.com/me-no-dev/arduino-esp32fs-plugin
// https://github.com/marcmerlin/esp32_fatfsimage/blob/master/README.md
#if defined(ESP8266)
    #define gif_size 32
    #define FS_PREFIX ""
    #include <FS.h>
    #define FSO SPIFFS
    #define FSOSPIFFS
    #define GIF_DIRECTORY FS_PREFIX "/gifs/"
    extern "C" {
        #include "user_interface.h"
    }
#elif defined(ESP32)
    #define gif_size 64
    #define FS_PREFIX ""
    //#define ESP32LITTLEFS
    #define ESP32FATFS
    #ifdef ESP32FATFS
        #include "FFat.h"
        #define FSO FFat
        #define FSOFAT
    #elif defined(ESP32LITTLEFS) // Out of tree LITTLEFS for older ESP32 core
        #include "FS.h"
        #include <LittleFS.h>
        #define FSO LittleFS
        #define FSOLITTLEFS
    #else // default LittleFS in newer ESP32 core
        // LittleFS is more memory efficient than FatFS
        #include "FS.h"
        #include <LittleFS.h>
        #define FSO LittleFS
        #define FSOLittleFS
    #endif
    #if gif_size == 64
        #define GIF_DIRECTORY FS_PREFIX "/gifs64"
    #elif gif_size == 32
        #define GIF_DIRECTORY FS_PREFIX "/gifs"
    #else
        #define GIF_DIRECTORY FS_PREFIX "/"
    #endif
#elif defined(ARDUINOONPC)
    #define UNIXFS
    #define FS_PREFIX "/root/NM/"
    #define GIF_DIRECTORY FS_PREFIX "gifs/"
#else
    #define FS_PREFIX ""
    #define FSO SD
    #define FSOSD
    #if defined (ARDUINO)
    #include <SD.h>
    #endif
    // Chip select for SD card on the SmartMatrix Shield or Photon
    // Teensy 3.5/3.6
    #if defined(__MK64FX512__) || defined(__MK66FX1M0__)
        #define SD_CS BUILTIN_SDCARD
    #elif defined(ESP32)
        #define SD_CS 5
    #elif defined (ARDUINO)
        #define SD_CS 15
        //#define SD_CS BUILTIN_SDCARD
    #elif defined (SPARK)
        #define SD_CS SS
    #endif

    // Teensy SD Library requires a trailing slash in the directory name
    #if gif_size == 64
        #define GIF_DIRECTORY FS_PREFIX "/gifs64/"
    #else
        #define GIF_DIRECTORY FS_PREFIX "/gifs/"
    #endif
#endif




//============================================================================
//         Matrix creation and Init based on Defines setup higher up
//============================================================================
// Ideally should not need to edit anything past here, unless you're creating
// a new Matrix type
//============================================================================

#if defined(RPIRGBPANEL) || defined(LINUX_RENDERER_SDL) || defined(LINUX_RENDERER_X11)
   #ifdef GFXDISPLAY_M384BY256
       #pragma message "M384BY256 read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 384;
       const uint16_t MATRIX_TILE_HEIGHT= 256;
   #elif GFXDISPLAY_M64BY64_multi4
       #pragma message "M64BY64_multi4 read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 64;
       const uint16_t MATRIX_TILE_HEIGHT= 64;
   #elif GFXDISPLAY_M192BY160
       #pragma message "M192BY160 read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 192;
       const uint16_t MATRIX_TILE_HEIGHT= 160;
   #elif GFXDISPLAY_M128BY128
       #pragma message "M128BY128ABC read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 128;
       const uint16_t MATRIX_TILE_HEIGHT= 128;
   #elif GFXDISPLAY_M128BY128ABC
       #pragma message "M128BY128ABC read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 128;
       const uint16_t MATRIX_TILE_HEIGHT= 128;
   // 2 panels with magnets on metal frame, shift register line addressing
   #elif GFXDISPLAY_128BY128ABC_PWM6373_SR1
       #pragma message "128BY128ABC_PWM6373_SR1 read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 128;
       const uint16_t MATRIX_TILE_HEIGHT= 128;
   // Pre-made square plastic array, direct line addressing
   #elif GFXDISPLAY_128BY128ABC_PWM6373
       #pragma message "128BY128ABC_PWM6373 read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 128;
       const uint16_t MATRIX_TILE_HEIGHT= 128;
   #elif GFXDISPLAY_M192BY128_4_3_Umap_Rot
       #pragma message "M192BY128_4_3_Umap_Rot read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 192;
       const uint16_t MATRIX_TILE_HEIGHT= 128;
   #elif GFXDISPLAY_M128BY192
       #pragma message "M128BY192 read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 128;
       const uint16_t MATRIX_TILE_HEIGHT= 192;
   #elif GFXDISPLAY_M128BY192ABC
       #pragma message "M128BY192ABC read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 128;
       const uint16_t MATRIX_TILE_HEIGHT= 192;
   #elif GFXDISPLAY_M128BY192ABCPWM
       #pragma message "M128BY192ABCPWM read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 128;
       const uint16_t MATRIX_TILE_HEIGHT= 192;
   #elif GFXDISPLAY_M288BY192_9_3_Zmap_Rot
       #pragma message "M288BY192_9_3_Zmap_Rot read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 288;
       const uint16_t MATRIX_TILE_HEIGHT= 192;
   #elif GFXDISPLAY_M288BY192_9_3_Zmap
       #pragma message "M288BY192_9_3_Zmap read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 192;
       const uint16_t MATRIX_TILE_HEIGHT= 288;
   #elif GFXDISPLAY_M128BY192_4_3_Zmap
       #pragma message "M128BY192_4_3_Zmap read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 128;
       const uint16_t MATRIX_TILE_HEIGHT= 192;
   #elif GFXDISPLAY_M208BY128_13_2_Vmap_Rot
       #pragma message "M208BY128_13_2_Vmap_Rot read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 208;
       const uint16_t MATRIX_TILE_HEIGHT= 128;
   #elif GFXDISPLAY_M128BY208_13_2_Vmap
       #pragma message "M128BY208_13_2_Vmap read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 128;
       const uint16_t MATRIX_TILE_HEIGHT= 208;
   #elif GFXDISPLAY_M128BY192_4_3
       #pragma message "M128BY192_4_3 read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 128;
       const uint16_t MATRIX_TILE_HEIGHT= 192;
   #elif GFXDISPLAY_M64BY96
       #pragma message "M64Y96 read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH =  64;
       const uint16_t MATRIX_TILE_HEIGHT=  96;
   #elif GFXDISPLAY_M192BY256_8_3_Zmap
       #pragma message "M192BY256_8_3_Zmap read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 192;
       const uint16_t MATRIX_TILE_HEIGHT= 256;
   #elif GFXDISPLAY_M288BY192_9_3_Zmap_Rot
       #pragma message "M288BY192_9_3_Zmap_Rot read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 288;
       const uint16_t MATRIX_TILE_HEIGHT= 192;
   #elif GFXDISPLAY_M288BY192_9_3_Zmap
       #pragma message "M288BY192_9_3_Zmap read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 192;
       const uint16_t MATRIX_TILE_HEIGHT= 288;
   #elif GFXDISPLAY_M350BY12
       #pragma message "M350BY12 read from /root/NM/gfxdisplay"
       const uint16_t MATRIX_TILE_WIDTH = 350;
       const uint16_t MATRIX_TILE_HEIGHT= 12;
   #else
       #pragma message "Please write M384BY256 or equivalent to /root/NM/gfxdisplay (see ../../makeNativeArduino.mk)"
       const uint16_t MATRIX_TILE_WIDTH = 320;
       const uint16_t MATRIX_TILE_HEIGHT= 240;
   #endif
#endif 

//============================================================================
// Matrix defines (SMARTMATRIX vs NEOMATRIX and size)
// You should #define one and only one of them and if you need to edit it,
// edit both the block below and the 2nd block in setup() at the bottom of this file
//============================================================================
//
#if defined(M24BY24)
    #include <FastLED_NeoMatrix.h>
    #define FASTLED_NEOMATRIX

    const uint8_t MATRIXPIN = 13;

    uint8_t matrix_brightness = 64;
    // Used by LEDMatrix
    const uint16_t MATRIX_TILE_WIDTH = 24; // width of EACH NEOPIXEL MATRIX (not total display)
    const uint16_t MATRIX_TILE_HEIGHT= 24; // height of each matrix
    const uint8_t MATRIX_TILE_H     = 1;  // number of matrices arranged horizontally
    const uint8_t MATRIX_TILE_V     = 1;  // number of matrices arranged vertically

    CRGB *matrixleds;
    #ifdef LEDMATRIX
    // cLEDMatrix defines
    // Unfortunately LEDMatrix has its own matrix definition that isn't as well documented
    // and easy to use. Look for examples if you need to setup a matrix of matrices.
    cLEDMatrix<MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
    #endif

    // MATRIX DECLARATION:
    // Parameter 1 = width of EACH NEOPIXEL MATRIX (not total display)
    // Parameter 2 = height of each matrix
    // Parameter 3 = number of matrices arranged horizontally
    // Parameter 4 = number of matrices arranged vertically
    // Parameter 5 = pin number (most are valid)
    // Parameter 6 = matrix layout flags, add together as needed:
    //   NEO_MATRIX_TOP, NEO_MATRIX_BOTTOM, NEO_MATRIX_LEFT, NEO_MATRIX_RIGHT:
    //     Position of the FIRST LED in the FIRST MATRIX; pick two, e.g.
    //     NEO_MATRIX_TOP + NEO_MATRIX_LEFT for the top-left corner.
    //   NEO_MATRIX_ROWS, NEO_MATRIX_COLUMNS: LEDs WITHIN EACH MATRIX are
    //     arranged in horizontal rows or in vertical columns, respectively;
    //     pick one or the other.
    //   NEO_MATRIX_PROGRESSIVE, NEO_MATRIX_ZIGZAG: all rows/columns WITHIN
    //     EACH MATRIX proceed in the same order, or alternate lines reverse
    //     direction; pick one.
    //   NEO_TILE_TOP, NEO_TILE_BOTTOM, NEO_TILE_LEFT, NEO_TILE_RIGHT:
    //     Position of the FIRST MATRIX (tile) in the OVERALL DISPLAY; pick
    //     two, e.g. NEO_TILE_TOP + NEO_TILE_LEFT for the top-left corner.
    //   NEO_TILE_ROWS, NEO_TILE_COLUMNS: the matrices in the OVERALL DISPLAY
    //     are arranged in horizontal rows or in vertical columns, respectively;
    //     pick one or the other.
    //   NEO_TILE_PROGRESSIVE, NEO_TILE_ZIGZAG: the ROWS/COLUMS OF MATRICES
    //     (tiles) in the OVERALL DISPLAY proceed in the same order for every
    //     line, or alternate lines reverse direction; pick one.  When using
    //     zig-zag order, the orientation of the matrices in alternate rows
    //     will be rotated 180 degrees (this is normal -- simplifies wiring).
    //   See example below for these values in action.
    //
    // Note that matrixleds can be a global static array, in which case the definition
    // below works, but global static arrays cannot get as much RAM on ESP32 as malloc'ed
    // RAM at runtime in setup, so it's now preferable to pass a NULL value here, which will
    // make the code crash if you use matrix without calling matrix->newLedsPtr(matrixleds)
    // after it's gotten a proper malloc'ed value (this replaces the pointer inside Framebuffer_GFX)
    FastLED_NeoMatrix *matrix = new FastLED_NeoMatrix(matrixleds, MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT,
        NEO_MATRIX_BOTTOM + NEO_MATRIX_LEFT +
        NEO_MATRIX_COLUMNS + NEO_MATRIX_ZIGZAG );

//----------------------------------------------------------------------------
#elif defined(M32BY8X3)
    #include <FastLED_NeoMatrix.h>
    #define FASTLED_NEOMATRIX

    #define NUM_LEDS_PER_STRIP 256

    uint8_t matrix_brightness = 64;
    // Used by LEDMatrix
    const uint16_t MATRIX_TILE_WIDTH = 8; // width of EACH NEOPIXEL MATRIX (not total display)
    const uint16_t MATRIX_TILE_HEIGHT= 32; // height of each matrix
    const uint8_t MATRIX_TILE_H     = 3;  // number of matrices arranged horizontally
    const uint8_t MATRIX_TILE_V     = 1;  // number of matrices arranged vertically

    #ifdef LEDMATRIX
    // cLEDMatrix defines
#ifdef ESP8266
    cLEDMatrix<-MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, HORIZONTAL_ZIGZAG_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
#else
    cLEDMatrix<-MATRIX_TILE_WIDTH, -MATRIX_TILE_HEIGHT, HORIZONTAL_ZIGZAG_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
#endif
    #endif
    CRGB *matrixleds;

    // MATRIX DECLARATION:
    // Parameter 1 = width of EACH NEOPIXEL MATRIX (not total display)
    // Parameter 2 = height of each matrix
    // Parameter 3 = number of matrices arranged horizontally
    // Parameter 4 = number of matrices arranged vertically
    // Parameter 5 = pin number (most are valid)
    // Parameter 6 = matrix layout flags, add together as needed:
    //   NEO_MATRIX_TOP, NEO_MATRIX_BOTTOM, NEO_MATRIX_LEFT, NEO_MATRIX_RIGHT:
    //     Position of the FIRST LED in the FIRST MATRIX; pick two, e.g.
    //     NEO_MATRIX_TOP + NEO_MATRIX_LEFT for the top-left corner.
    //   NEO_MATRIX_ROWS, NEO_MATRIX_COLUMNS: LEDs WITHIN EACH MATRIX are
    //     arranged in horizontal rows or in vertical columns, respectively;
    //     pick one or the other.
    //   NEO_MATRIX_PROGRESSIVE, NEO_MATRIX_ZIGZAG: all rows/columns WITHIN
    //     EACH MATRIX proceed in the same order, or alternate lines reverse
    //     direction; pick one.
    //   NEO_TILE_TOP, NEO_TILE_BOTTOM, NEO_TILE_LEFT, NEO_TILE_RIGHT:
    //     Position of the FIRST MATRIX (tile) in the OVERALL DISPLAY; pick
    //     two, e.g. NEO_TILE_TOP + NEO_TILE_LEFT for the top-left corner.
    //   NEO_TILE_ROWS, NEO_TILE_COLUMNS: the matrices in the OVERALL DISPLAY
    //     are arranged in horizontal rows or in vertical columns, respectively;
    //     pick one or the other.
    //   NEO_TILE_PROGRESSIVE, NEO_TILE_ZIGZAG: the ROWS/COLUMS OF MATRICES
    //     (tiles) in the OVERALL DISPLAY proceed in the same order for every
    //     line, or alternate lines reverse direction; pick one.  When using
    //     zig-zag order, the orientation of the matrices in alternate rows
    //     will be rotated 180 degrees (this is normal -- simplifies wiring).
    //   See example below for these values in action.
    //
    // Note that matrixleds can be a global static array, in which case the definition
    // below works, but global static arrays cannot get as much RAM on ESP32 as malloc'ed
    // RAM at runtime in setup, so it's now preferable to pass a NULL value here, which will
    // make the code crash if you use matrix without calling matrix->newLedsPtr(matrixleds)
    // after it's gotten a proper malloc'ed value (this replaces the pointer inside Framebuffer_GFX)
    FastLED_NeoMatrix *matrix = new FastLED_NeoMatrix(matrixleds, MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, MATRIX_TILE_H, MATRIX_TILE_V,
      NEO_MATRIX_TOP     + NEO_MATRIX_RIGHT +
        NEO_MATRIX_ROWS + NEO_MATRIX_ZIGZAG +
        NEO_TILE_TOP + NEO_TILE_LEFT +  NEO_TILE_PROGRESSIVE);

//----------------------------------------------------------------------------
#elif defined(M16BY16T4)
    #include <FastLED_NeoMatrix.h>
    #define FASTLED_NEOMATRIX

    uint8_t matrix_brightness = 64;

    const uint16_t MATRIX_TILE_WIDTH = 16; // width of EACH NEOPIXEL MATRIX (not total display)
    const uint16_t MATRIX_TILE_HEIGHT= 16; // height of each matrix
    const uint8_t MATRIX_TILE_H     = 2; // number of matrices arranged horizontally
    const uint8_t MATRIX_TILE_V     = 2; // number of matrices arranged vertically

    #ifdef LEDMATRIX
    // cLEDMatrix defines
    cLEDMatrix<-MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, HORIZONTAL_ZIGZAG_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, VERTICAL_BLOCKS> ledmatrix(false);
    #endif
    CRGB *matrixleds;

    //
    // Note that matrixleds can be a global static array, in which case the definition
    // below works, but global static arrays cannot get as much RAM on ESP32 as malloc'ed
    // RAM at runtime in setup, so it's now preferable to pass a NULL value here, which will
    // make the code crash if you use matrix without calling matrix->newLedsPtr(matrixleds)
    // after it's gotten a proper malloc'ed value (this replaces the pointer inside Framebuffer_GFX)
    FastLED_NeoMatrix *matrix = new FastLED_NeoMatrix(matrixleds, MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, MATRIX_TILE_H, MATRIX_TILE_V,
      NEO_MATRIX_BOTTOM     + NEO_MATRIX_RIGHT +
        NEO_MATRIX_COLUMNS + NEO_MATRIX_ZIGZAG +
        NEO_TILE_TOP + NEO_TILE_RIGHT +  NEO_TILE_PROGRESSIVE);

    const uint8_t MATRIXPIN = 13;

//----------------------------------------------------------------------------
#elif defined(M64BY64) // 64x64 straight connection (no matrices)
    #include <FastLED_NeoMatrix.h>
    #define FASTLED_NEOMATRIX

    // http://marc.merlins.org/perso/arduino/post_2018-07-30_Building-a-64x64-Neopixel-Neomatrix-_4096-pixels_-running-NeoMatrix-FastLED-IR.html
    uint8_t matrix_brightness = 128;
    //
    // Used by LEDMatrix
    const uint16_t MATRIX_TILE_WIDTH = 64; // width of EACH NEOPIXEL MATRIX (not total display)
    const uint16_t MATRIX_TILE_HEIGHT= 64; // height of each matrix
    const uint8_t MATRIX_TILE_H     = 1;  // number of matrices arranged horizontally
    const uint8_t MATRIX_TILE_V     = 1;  // number of matrices arranged vertically

    #define NUM_STRIPS 16
    #define NUM_LEDS_PER_STRIP 256

    CRGB *matrixleds;
    #ifdef LEDMATRIX
    // cLEDMatrix defines
    cLEDMatrix<MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, VERTICAL_ZIGZAG_MATRIX> ledmatrix(false);
    #endif
    //
    // Note that matrixleds can be a global static array, in which case the definition
    // below works, but global static arrays cannot get as much RAM on ESP32 as malloc'ed
    // RAM at runtime in setup, so it's now preferable to pass a NULL value here, which will
    // make the code crash if you use matrix without calling matrix->newLedsPtr(matrixleds)
    // after it's gotten a proper malloc'ed value (this replaces the pointer inside Framebuffer_GFX)
    FastLED_NeoMatrix *matrix = new FastLED_NeoMatrix(matrixleds, MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT,
        NEO_MATRIX_BOTTOM + NEO_MATRIX_LEFT +
        NEO_MATRIX_COLUMNS + NEO_MATRIX_ZIGZAG );

#elif defined(GFXDISPLAY_M350BY12) && !defined(ARDUINOONPC)
    #include <FastLED_NeoMatrix.h>
    #define FASTLED_NEOMATRIX

    #define NUM_STRIPS 12
    #define NUM_LEDS_PER_STRIP 350

    uint8_t matrix_brightness = 128;
    //
    // Used by LEDMatrix
    const uint16_t MATRIX_TILE_HEIGHT= NUM_STRIPS;
    const uint16_t MATRIX_TILE_WIDTH = NUM_LEDS_PER_STRIP;
    const uint8_t MATRIX_TILE_H     = 1;  // number of matrices arranged horizontally
    const uint8_t MATRIX_TILE_V     = 1;  // number of matrices arranged vertically


    CRGB *matrixleds;
    #ifdef LEDMATRIX
    // cLEDMatrix defines
    cLEDMatrix<-MATRIX_TILE_WIDTH, -MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX> ledmatrix(false);
    #endif
    //
    // Note that matrixleds can be a global static array, in which case the definition
    // below works, but global static arrays cannot get as much RAM on ESP32 as malloc'ed
    // RAM at runtime in setup, so it's now preferable to pass a NULL value here, which will
    // make the code crash if you use matrix without calling matrix->newLedsPtr(matrixleds)
    // after it's gotten a proper malloc'ed value (this replaces the pointer inside Framebuffer_GFX)
    FastLED_NeoMatrix *matrix = new FastLED_NeoMatrix(matrixleds, MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT,
        NEO_MATRIX_TOP + NEO_MATRIX_RIGHT + NEO_MATRIX_ROWS + NEO_MATRIX_PROGRESSIVE  );
    #pragma message "M350BY12 set"

//----------------------------------------------------------------------------
#elif defined(FRAMEBUFFER)
    #include <Framebuffer_GFX.h>
    uint8_t matrix_brightness = 255;

    #pragma message "Dumb Framebuffer for ESP32 with 64x96 resolution"
    const uint16_t MATRIX_TILE_WIDTH = 64; // width of EACH NEOPIXEL MATRIX (not total display)
    const uint16_t MATRIX_TILE_HEIGHT= 96; // height of each matrix

    // Used by LEDMatrix
    const uint8_t MATRIX_TILE_H     = 1;  // number of matrices arranged horizontally
    const uint8_t MATRIX_TILE_V     = 1;  // number of matrices arranged vertically

    #ifdef LEDMATRIX
    // cLEDMatrix defines
    cLEDMatrix<MATRIX_TILE_WIDTH, -MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
    #endif
    CRGB *matrixleds;

    void show_callback() {};
    Framebuffer_GFX *matrix = new Framebuffer_GFX(matrixleds, MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, show_callback);


//----------------------------------------------------------------------------
#elif defined(ESP32_HUB75_MATRIXPANEL_S3_PORTAL_64BY64) || defined(ESP32_HUB75_MATRIXPANEL_S3_PORTAL_64Y32X2)
    // This impacts ESP32-HUB75-MatrixPanel-I2S-DMA.h. Lower bits to go faster
    // I get this below for PIXEL_COLOR_DEPTH_BITS = 8:
    // Requested 8 BPP, I2S: 30Mhz, effective bpp to match minimum requested Hz (120): >7<, Panel Refresh: 206hz
    // 206Hz for 7BPP is not bad but Adafruit Protomatter runs at 5BPP, so let's match that
    // Requested and received BPP: 5, I2S: 30Mhz, minimum requested 120Hz, Panel Refresh: 732Hz 
    // Requested and received BPP: 4, I2S: 30Mhz, minimum requested 120Hz, Panel Refresh: 1331hz (adafruit does 224Hz)

    #define PIXEL_COLOR_DEPTH_BITS 4
    #include <FastLED_ESP32-HUB75-MatrixPanel_FrameBuffer_GFX.h>
    // Common code in matrix_setup() below
    #define ESP32_HUB75_MATRIXPANEL

    // take down to 20Mhz or 25Mhz if 30 is too fast for your panels
    uint32_t mxconfig_i2sspeed = 30000000;

    uint16_t mxconfig_minrefreshrate = 120; // 120Hz refresh at least

    #ifdef ESP32_HUB75_MATRIXPANEL_S3_PORTAL_64BY64
        // Step 1) Provide the size of each individual physical panel LED Matrix panel that is chained (or not) together
        #define PANEL_RES_X 64 // Number of pixels wide of each INDIVIDUAL panel module. 
        #define PANEL_RES_Y 64 // Number of pixels tall of each INDIVIDUAL panel module.
        
        // Step 2) Provide details of the physical panel chaining that is in place.
        #define NUM_ROWS 1 // Number of rows of chained INDIVIDUAL PANELS
        #define NUM_COLS 1 // Number of INDIVIDUAL PANELS per ROW
        #define PANEL_CHAIN NUM_ROWS*NUM_COLS    // total number of panels chained one to another
        
        // Step 3) How are the panels chained together?
        #define PANEL_CHAIN_TYPE CHAIN_TOP_RIGHT_DOWN
        
        // Refer to: https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA/tree/master/examples/VirtualMatrixPanel
        //      and: https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA/blob/master/doc/VirtualMatrixPanel.pdf
        #define VPANEL_W PANEL_RES_X*NUM_COLS
        #define VPANEL_H PANEL_RES_Y*NUM_ROWS
        
        // Step 4) Pin definitions
        // custom pin mapping (this one is Adafruit Matrixportal ESP32S3
        #define R1 42
        #define G1 41
        #define B1 40
        #define R2 38
        #define G2 39
        #define B2 37
        #define CH_A 45
        #define CH_B 36
        #define CH_C 48
        #define CH_D 35
        #define CH_E 21
        #define CLK 2
        #define LAT 47
        #define OE  14

        uint8_t matrix_brightness = 255;
    #elif defined(ESP32_HUB75_MATRIXPANEL_S3_PORTAL_64Y32X2)
        // Step 1) Provide the size of each individual physical panel LED Matrix panel that is chained (or not) together
        #define PANEL_RES_X 64 // Number of pixels wide of each INDIVIDUAL panel module. 
        #define PANEL_RES_Y 32 // Number of pixels tall of each INDIVIDUAL panel module.
        
        // Step 2) Provide details of the physical panel chaining that is in place.
        #define NUM_ROWS 2 // Number of rows of chained INDIVIDUAL PANELS
        #define NUM_COLS 1 // Number of INDIVIDUAL PANELS per ROW
        #define PANEL_CHAIN NUM_ROWS*NUM_COLS    // total number of panels chained one to another
        
        // Step 3) How are the panels chained together?
        #define PANEL_CHAIN_TYPE CHAIN_TOP_RIGHT_DOWN
        
        // Refer to: https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA/tree/master/examples/VirtualMatrixPanel
        //      and: https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA/blob/master/doc/VirtualMatrixPanel.pdf
        #define VPANEL_W PANEL_RES_X*NUM_COLS
        #define VPANEL_H PANEL_RES_Y*NUM_ROWS
        
        // Step 4) Pin definitions
        // custom pin mapping (this one is Adafruit Matrixportal ESP32S3
        #define R1 42
        #define G1 41
        #define B1 40
        #define R2 38
        #define G2 39
        #define B2 37
        #define CH_A 45
        #define CH_B 36
        #define CH_C 48
        #define CH_D 35
        #define CH_E 21
        #define CLK 2
        #define LAT 47
        #define OE  14

        // I have bigger panels that take more power and get powered from USB-C, run at 50%
        // to prevent reboots.
        uint8_t matrix_brightness = 128;
    #else
        #error "please define pins for new ESP32_HUB75_MATRIXPANEL mapping"
    #endif

    // Step 5, how do you adjust RGB LED order for weird panels?
    // the underlying library does not have an option for this, but you can just
    // swap the pin numbers above for 2 colors and it'll do the same thing.
    // Unfortunately color order can be different across different panels on the
    // same hardware, so you may have to use multiple definitions like ESP32_HUB75_MATRIXPANEL_S3_PORTAL_64Y32X2
    // to support other color orders.

    // Below is common code for all ESP32_HUB75_MatrixPanel mappings, you shouldn't have to edit it
    #ifdef LEDMATRIX
    // Please use https://github.com/marcmerlin/LEDMatrix/ at least as recent as
    // https://github.com/marcmerlin/LEDMatrix/commit/597ce703e924d45b2e676d6558c4c74a8ebc6991
    // or https://github.com/Jorgen-VikingGod/LEDMatrix/commit/a11e74c8cd5b933021b6e15eb067280a52691449
    // zero copy/no malloc code to work.
        #include <LEDMatrix.h>
    #endif

    HUB75_I2S_CFG::i2s_pins _pins={R1, G1, B1, R2, G2, B2, CH_A, CH_B, CH_C, CH_D, CH_E, LAT, OE, CLK};

    /// Please ignore the "TILE" part, for externally managed framebuffers like RGBPanels,
    /// the resolution is coded here.
    const uint16_t MATRIX_TILE_WIDTH = VPANEL_W;
    const uint16_t MATRIX_TILE_HEIGHT= VPANEL_H;

    // and these are used by LEDMatrix for Neopixel Matrices but do not change from 1 for RGBPanels
    const uint8_t MATRIX_TILE_H     = 1;  // number of matrices arranged horizontally
    const uint8_t MATRIX_TILE_V     = 1;  // number of matrices arranged vertically

    MatrixPanel_I2S_DMA *hub75matrix = nullptr;
    VirtualMatrixPanel  *virtualDisp = nullptr;

    #ifdef LEDMATRIX
        // cLEDMatrix creation, don't allocate memory since we will feed it the framebuffer
        // created by SmartMatrix at runtime ledmatrix(false)
        cLEDMatrix<MATRIX_TILE_WIDTH, -MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
            MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
    #endif
    CRGB *matrixleds = nullptr;

    // matrixleds doesn't point to anything useful yet because on ESP32 not as much
    // RAM is available as static array allocation in global space, as RAM you can
    // get via malloc in setup (or even ps_malloc to use PSRAM as needed).
    // So we'll call Framebuffer_GFX->newLedsPtr and setvirtdisp to set those pointers correctly
    // Same thing with hub75matrix, which is passed so we can call brightness
    FastLED_ESP32_HUB75_MatrixPanel_FrameBuffer_GFX *matrix = new FastLED_ESP32_HUB75_MatrixPanel_FrameBuffer_GFX(matrixleds, MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, virtualDisp, hub75matrix);
//----------------------------------------------------------------------------
#elif defined(RP2XXX_HUB75_INTERSTATE75W_64BY64) || defined(RP2XXX_HUB75_INTERSTATE75W_PLACEHOLDER)
    #include <FastLED_Protomatter_RGBPanel_FrameBuffer_GFX.h>

    // Common code in matrix_setup() below
    #define RP2XXX_HUB75_PROTOMATTER

    uint8_t matrix_brightness = 128;

    #ifdef RP2XXX_HUB75_INTERSTATE75W_64BY64
        #define WIDTH      64
        #define HEIGHT     64
        #define BIT_DEPTH  4 // oh boy, 4 BPP is not much, but it's needed for 224Hz refresh
        
        // Hardware pins mapping for Pimoroni Interstate 75 W (RP2350)
        uint8_t rgbPins[]  = {0, 1, 2, 3, 4, 5};
        uint8_t addrPins[] = {6, 7, 8, 9, 10}; 
        uint8_t clockPin   = 11;
        uint8_t latchPin   = 12;
        uint8_t oePin      = 13;
    #elif defined(RP2XXX_HUB75_INTERSTATE75W_PLACEHOLDER)
        // TODO
    #else
        #error "please define pins for new mapping"
    #endif

    Adafruit_Protomatter *pm_matrix = nullptr;

    /// Please ignore the "TILE" part, for externally managed framebuffers like RGBPanels,
    /// the resolution is coded here.
    const uint16_t MATRIX_TILE_WIDTH = 64;
    const uint16_t MATRIX_TILE_HEIGHT= 64;
    
    // and these are used by LEDMatrix for Neopixel Matrices but do not change from 1 for RGBPanels
    const uint8_t MATRIX_TILE_H     = 1;  // number of matrices arranged horizontally
    const uint8_t MATRIX_TILE_V     = 1;  // number of matrices arranged vertically
    
    // Below is common code for all ESP32_HUB75_MatrixPanel mappings, you shouldn't have to edit it
    #ifdef LEDMATRIX
    // Please use https://github.com/marcmerlin/LEDMatrix/ at least as recent as
    // https://github.com/marcmerlin/LEDMatrix/commit/597ce703e924d45b2e676d6558c4c74a8ebc6991
    // or https://github.com/Jorgen-VikingGod/LEDMatrix/commit/a11e74c8cd5b933021b6e15eb067280a52691449
    // zero copy/no malloc code to work.
        #include <LEDMatrix.h>
    #endif
    
    #ifdef LEDMATRIX
    // cLEDMatrix creation, don't allocate memory since we will feed it the framebuffer
    // created by SmartMatrix at runtime ledmatrix(false)
    cLEDMatrix<MATRIX_TILE_WIDTH, -MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> *ledmatrix_ptr = nullptr;
    #define ledmatrix (*ledmatrix_ptr)
    #endif
    CRGB *matrixleds = nullptr;

    // Neither matrixleds point to anything useful yet because on ESP32 not as much
    // RAM is available as static array allocation in global space, as RAM you can
    // get via malloc in setup (or even ps_malloc to use PSRAM as needed).
    // So we'll call Framebuffer_GFX->newLedsPtr and setvirtdisp to set those pointers correctly
    FastLED_Protomatter_RGBPanel_FrameBuffer_GFX *matrix = nullptr;

//----------------------------------------------------------------------------
#elif defined(SMARTMATRIX)
    // CHANGEME for ESP32, see MatrixHardware_ESP32_V0.h in SmartMatrix/src
    #define GPIOPINOUT 8
    // This is defined by you before including this file if you are using the old SmartMatrixv3
    #ifdef SMARTMATRIXV3
        #include <SmartLEDShieldV4.h>
        #include <SmartMatrix3.h>
    #else // As of 2020/11, SmartMatrix v4 has a new interface
        // https://community.pixelmatix.com/t/smartmatrix-library-4-0-changes-to-matrixhardware-includes/709/9
        #ifdef ESP32
            // This saves RAM but could make your code unstable if you do Flash + Wifi + PSRAM
            //#define SMARTMATRIX_USE_PSRAM
            #include <MatrixHardware_ESP32_V0.h> // ESP32
        #elif defined( __IMXRT1062__) // Teensy 4.0/4.1
            #include <MatrixHardware_Teensy4_ShieldV4Adapter.h> // Teensy 4 Adapter attached to SmartLED Shield for Teensy 3 (V4)
            //#include <MatrixHardware_Teensy4_ShieldV5.h>        // SmartLED Shield for Teensy 4 (V5)
        #else
            #include <MatrixHardware_Teensy3_ShieldV4.h>        // SmartLED Shield for Teensy 3 (V4)
            //#include <MatrixHardware_Teensy3_ShieldV1toV3.h>    // SmartMatrix Shield for Teensy 3 V1-V3
        #endif
        #include <SmartMatrix.h>
    #endif
    #include <SmartMatrix_GFX.h>
    uint8_t matrix_brightness = 255;

    #ifdef ESP32
    #pragma message "SmartMatrix for ESP32 with 64x32 16 scan panel and 64x96 resolution"
    const uint8_t kPanelType = SMARTMATRIX_HUB75_32ROW_MOD16SCAN;   // use SMARTMATRIX_HUB75_16ROW_MOD8SCAN for common 16x32 panels
    const uint16_t MATRIX_TILE_WIDTH = 64; // width of full matrix after it's been merged by SmartMatrix
    const uint16_t MATRIX_TILE_HEIGHT= 96; // height of full matrix after it's been merged by SmartMatrix
    #elif defined(__MK66FX1M0__) // my teensy 3.6 is connected to a 64x64 panel
    #pragma message "SmartMatrix for Teensy with 64x64 32 scan panel"
    //const uint8_t kPanelType = SMARTMATRIX_HUB75_32ROW_MOD16SCAN;   // use SMARTMATRIX_HUB75_16ROW_MOD8SCAN for common 16x32 panels
    const uint8_t kPanelType = SMARTMATRIX_HUB75_64ROW_MOD32SCAN;
    const uint16_t MATRIX_TILE_WIDTH = 64;
    const uint16_t MATRIX_TILE_HEIGHT= 64;
    #elif defined(__IMXRT1062__) // teensy v.4
    const uint8_t kPanelType = SMARTMATRIX_HUB75_64ROW_MOD32SCAN;
    const uint16_t MATRIX_TILE_WIDTH = 64;
    const uint16_t MATRIX_TILE_HEIGHT= 64;
    #else
    #error Unknown architecture (not ESP32 or teensy 3.5/6 or teensy 4.0, please write a panel config)
    #endif

    // Used by LEDMatrix, do not change from 1 for SmartMatrix
    const uint8_t MATRIX_TILE_H     = 1;
    const uint8_t MATRIX_TILE_V     = 1;

    /// SmartMatrix Defines
    #define COLOR_DEPTH 24         // known working: 24, 48 - If the sketch uses type `rgb24` directly, COLOR_DEPTH must be 24
    const uint8_t kMatrixWidth =  MATRIX_TILE_WIDTH *  MATRIX_TILE_H;
    const uint8_t kMatrixHeight = MATRIX_TILE_HEIGHT * MATRIX_TILE_V;
    const uint8_t kRefreshDepth = 24;       // known working: 24, 36, 48
    const uint8_t kDmaBufferRows = 2;       // known working: 2-4, use 2 to save memory, more to keep from dropping frames and automatically lowering refresh rate
    const uint8_t kMatrixOptions = (SMARTMATRIX_OPTIONS_FM6126A_RESET_AT_START);      // see http://docs.pixelmatix.com/SmartMatrix for options
    //const uint8_t kMatrixOptions = 0;
    const uint8_t kBackgroundLayerOptions = (SM_BACKGROUND_OPTIONS_NONE);

    SMARTMATRIX_ALLOCATE_BUFFERS(matrixLayer, kMatrixWidth, kMatrixHeight, kRefreshDepth, kDmaBufferRows, kPanelType, kMatrixOptions);
    SMARTMATRIX_ALLOCATE_BACKGROUND_LAYER(backgroundLayer, kMatrixWidth, kMatrixHeight, COLOR_DEPTH, kBackgroundLayerOptions);

    #ifdef LEDMATRIX
    // cLEDMatrix creation, don't allocate memory since we will feed it the framebuffer
    // created by SmartMatrix at runtime ledmatrix(false)
    cLEDMatrix<MATRIX_TILE_WIDTH, -MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
    #endif
    CRGB *matrixleds;

    void show_callback();
    SmartMatrix_GFX *matrix = new SmartMatrix_GFX(matrixleds, kMatrixWidth, kMatrixHeight, show_callback);

    // Sadly this callback function must be copied around with this init code
    void show_callback() {
    //    memcpy(backgroundLayer.backBuffer(), matrixleds, kMatrixHeight*kMatrixWidth*3);
    //    backgroundLayer.swapBuffers(false);
        backgroundLayer.swapBuffers(true);
        //matrixleds = (CRGB *)backgroundLayer.getRealBackBuffer());
        // Get pointer to new SM framebuffer to write in
        matrixleds = (CRGB *)backgroundLayer.backBuffer();
        matrix->newLedsPtr(matrixleds);
    #ifdef LEDMATRIX
        ledmatrix.SetLEDArray(matrixleds);
    #endif
        matrix->showfps();
    }

//----------------------------------------------------------------------------
#elif defined(SMARTMATRIXMCE)
// MCE is the same as SMARTMATRIX later down in setup(), so we don't duplicate
// the code and after these defines here, we behave the same. 
// This is for Mark Estes. Other people can ignore :)
#define SMARTMATRIX
// https://community.pixelmatix.com/t/smartmatrix-library-4-0-changes-to-matrixhardware-includes/709/9
#if defined( __IMXRT1062__) // Teensy 4.0/4.1
//#include <MatrixHardware_Teensy4_ShieldV4Adapter.h> // Teensy 4 Adapter attached to SmartLED Shield for Teensy 3 (V4)
#pragma message "SmartMatrix for Teensy 4.x"
#include <MatrixHardware_Teensy4_ShieldV5.h>        // SmartLED Shield for Teensy 4 (V5)
#else
#include <MatrixHardware_Teensy3_ShieldV4.h>        // SmartLED Shield for Teensy 3 (V4)
#pragma message "SmartMatrix for Teensy 3.6"
//#include <MatrixHardware_Teensy3_ShieldV1toV3.h>    // SmartMatrix Shield for Teensy 3 V1-V3
#endif
#include <SmartMatrix.h>

#include <SmartMatrix_GFX.h>
uint8_t matrix_brightness = 255;

#pragma message "Compiling for Teensy"
//const uint8_t kPanelType = SMARTMATRIX_HUB75_32ROW_MOD16SCAN;

//const uint8_t kPanelType = SMARTMATRIX_HUB75_16ROW_MOD8SCAN; //for common 16x32 panels

const uint8_t kPanelType = SMARTMATRIX_HUB75_64ROW_MOD32SCAN;


// Used by LEDMatrix
const uint8_t MATRIX_TILE_H     = 1;  // LEDMATRIX compat, leave at 1
const uint8_t MATRIX_TILE_V     = 1;  // LEDMATRIX compat, leave at 1
const uint8_t MATRIX_TILE_WIDTH = 128;
const uint8_t MATRIX_TILE_HEIGHT= 192;


/// SmartMatrix Defines

#define COLOR_DEPTH 24       // known working: 24, 48 - If the sketch uses type `rgb24` directly, COLOR_DEPTH must be 24
const uint8_t kMatrixWidth =  MATRIX_TILE_WIDTH *  MATRIX_TILE_H;
const uint8_t kMatrixHeight = MATRIX_TILE_HEIGHT * MATRIX_TILE_V;
const uint8_t kRefreshDepth = 16;       // known working: 12, 24, 36, 48  normal to use 24  lower = brighter
const uint8_t kDmaBufferRows = 2;       // known working: 2-4, use 2 to save memory, more to keep from dropping frames and automatically lowering refresh rate
const uint8_t kMatrixOptions = (SMARTMATRIX_OPTIONS_NONE);      // see http://docs.pixelmatix.com/SmartMatrix for options
const uint8_t kBackgroundLayerOptions = (SM_BACKGROUND_OPTIONS_NONE);

SMARTMATRIX_ALLOCATE_BUFFERS(matrixLayer, kMatrixWidth, kMatrixHeight, kRefreshDepth, kDmaBufferRows, kPanelType, kMatrixOptions);
SMARTMATRIX_ALLOCATE_BACKGROUND_LAYER(backgroundLayer, kMatrixWidth, kMatrixHeight, COLOR_DEPTH, kBackgroundLayerOptions);

#ifdef LEDMATRIX
// cLEDMatrix defines
cLEDMatrix < MATRIX_TILE_WIDTH, -MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
           MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS > ledmatrix(false);
#endif
CRGB *matrixleds;

void show_callback();
SmartMatrix_GFX *matrix = new SmartMatrix_GFX(matrixleds, kMatrixWidth, kMatrixHeight, show_callback);

// Sadly this callback function must be copied around with this init code
void show_callback() {
  backgroundLayer.swapBuffers(true);
  //matrixleds = (CRGB *)backgroundLayer.getRealBackBuffer());
  matrixleds = (CRGB *)backgroundLayer.backBuffer();
  matrix->newLedsPtr(matrixleds);
#ifdef LEDMATRIX
  ledmatrix.SetLEDArray(matrixleds);
#endif
  matrix->showfps();
}

//----------------------------------------------------------------------------
#elif defined(M5STACK)
    #define HAS_TFT

    #include <M5Stack.h>
    #include <FastLED_SPITFT_GFX.h>

    uint8_t matrix_brightness = 255;
    const uint16_t MATRIX_TILE_WIDTH = 320;
    const uint16_t MATRIX_TILE_HEIGHT= 240;
    //
    // Used by LEDMatrix for non Neopixel arrays, LEDMAtrix isn't doing layout, leave at 1
    const uint8_t MATRIX_TILE_H     = 1;
    const uint8_t MATRIX_TILE_V     = 1;

    #ifdef LEDMATRIX
    // cLEDMatrix defines
    cLEDMatrix<MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
    #endif
    CRGB *matrixleds;

    // M5 gets defined in M5Stack
    FastLED_SPITFT_GFX *matrix = new FastLED_SPITFT_GFX(matrixleds, mw, mh, mw, mh, &M5.lcd, 100);

//----------------------------------------------------------------------------
#elif defined(ILI9341)
    #define HAS_TFT

    #ifdef ADAFRUIT_TFT
        #include "Adafruit_ILI9341.h"
        #include <FastLED_SPITFT_GFX.h>
    #else
        #define NO_TFT_SPI_PIN_DEFAULTS
        #include <FastLED_ArduinoGFX_TFT.h>
    #endif

    /*  https://pinout.xyz/pinout/spi
    SD1331 Pin	    Arduino	ESP8266		ESP32	ESP32	rPi     rPi
    1 GND                                       VSPI    HSPI	SPI0    SPI1
    2 VCC
    3 SCL/SCK/CLK/D0	13	GPIO14/D5	18	14	BC11/22	BC21/40
    4 SDA/SDI/MOSI/D1	11	GPIO13/D7	23	13	BC10/19	BC20/38
    ---- 2 pins above and MISO are HWSPI, pins below are anything
    ---- RST is not part of SPI, it's an out of band signal to reset a TFT
    ---- This could be wired to the ESP32 EN(reset) pin
    5 RES/RST		9	GPIO15/D8	26	26	BC24
    ---- Data/Command pin is not part of SPI but used to tell the TFT if incoming SPI
    ---- data is actually a command, or pixel data.
    6 DC/A0/RS (data)	8	GPIO05/D1	25	25	BC23
    ---- Cable select chooses which SPI device we're talking to, if there is only
    ---- one, it can be tied to ground. Any pin is fine
    7 CS/SS => GND	10	GPIO04/D2	0	2	BC08

    CS2: 2 => if you have 2 different screens, need 2 CS pins

    ---- MISO is not used to talk to TFTs, but is one of the 3 SPI hardware pins
      MISO		12	GPIO12/D6	19	12	BM11/23	BC19/35
    */

    // this is the TFT reset pin. Some boards may have an auto-reset
    // circuitry on the breakout so this pin might not required but it can
    // be helpful sometimes to reset the TFT if your setup is not always
    // resetting cleanly. Connect to ground to reset the TFT
    #define TFT_RST 26 // Grey
    //#define TFT_RST -1 // Grey, can be wired to ESP32 EN to save a pin
    #define TFT_DC  25 // Purple
    //#define TFT_CS -1 // for display without CS pin
    #define TFT_CS  0 // White can be wired to ground if you only have one device
    #define TFT_CS2 2 // Orange if you have 2 different screens
    
    #define TFT_MOSI 23 // Blue
    #define TFT_CLK  18 // Green
    #define TFT_MISO 19 // Yellow
    #define TFT_BL 15
    #define TFT_SCK TFT_CLK

    #ifdef ADAFRUIT_TFT
        //Adafruit_ILI9341 *tft = new Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK, TFT_RST, TFT_MISO);
        Adafruit_ILI9341 *tft = new Adafruit_ILI9341((int8_t) TFT_CS2, TFT_DC, TFT_RST);
    #else
        // There used to be support for DMA and ESP32 DMA, but it was removed
        // https://github.com/moononournation/Arduino_GFX/commit/3461afcc4288892cea54da1a82ffdfafd68eeac9
        Arduino_DataBus *bus2 = new Arduino_HWSPI(TFT_DC, TFT_CS2);  // 42fps ILI9341 at 80Mhz
        Arduino_ILI9341 *tft = new Arduino_ILI9341(bus2, TFT_RST, 3 /* rotation */);
    #endif
    // It would be great if we could do this, but many programs use size related variables to
    // define static arrays, which required constants
    //uint16_t tftw = tft->width();
    //uint16_t tfth = tft->height();
    const uint16_t tftw = 320;
    const uint16_t tfth = 240;
    const uint16_t mw =   tftw;


    // if you are using ILI9341 on ESP32, the framebuffer does not fit in memory (224KB)
    // If PSRAM is available, it will get used. If not, you need to make the framebuffer
    // smaller than the TFT. One simple way is to have the framebuffer be half the screen
    // size, render what you need in one half, display it, render the other half and then
    // render that.
    // Before you ask "why would I do this, in that case I can just render to the TFT directly"
    // the answer is "yes, you can as long as you are using GFX directly, you can indeed skip
    // the framebuffer, but if you use FastLED/LEDMatrix code that requires a CRGB 24bpp buffer
    // and does transformations like reading the framebuffer and flipping parts of it, you do
    // need the framebuffer and therefore it could make sense to split the screen in two and
    // render each half separately.
    // In my case, I can use LEDText for fancy font rendering not supported by Adafruit's GFX
    // and then display the 24bpp framebuffer on the 16bpp TFT

    #ifdef ESP32
        #ifdef BOARD_HAS_PSRAM
            #pragma message "Compiling for ILI9341 on ESP32 with PSRAM"
            const uint16_t mh = tfth;
        #else
            #pragma message "Compiling for ILI9341 on ESP32 without PSRAM, framebuffer will only be half height"
            const uint16_t mh = tfth/2;
        #endif
    #else
        #pragma message "Compiling for ILI9341. Most chips except teensy 3.6 and better, won't have enough RAM"
        const uint16_t mh = tfth;
    #endif

    // Used by LEDMatrix
    // templates prevents being able to get the screen size at runtime. This is why templates must die
    const uint16_t MATRIX_TILE_WIDTH =  mw;
    const uint16_t MATRIX_TILE_HEIGHT = mh;

    // Used by LEDMatrix for non Neopixel arrays, LEDMAtrix isn't doing layout, leave at 1
    const uint8_t MATRIX_TILE_H     = 1;
    const uint8_t MATRIX_TILE_V     = 1;
    #ifdef LEDMATRIX
    cLEDMatrix<-MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,  MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
    #endif

    // matrixleds is malloced at runtime as there is more memory available once setup runs
    CRGB *matrixleds;
    uint8_t matrix_brightness = 255;

    // create the matrix object, and reset the matrixleds pointer in matrix_setup
    #ifdef ADAFRUIT_TFT
        FastLED_SPITFT_GFX *matrix = new FastLED_SPITFT_GFX(matrixleds, mw, mh, mw, mh, tft, 0);
    #else
        FastLED_ArduinoGFX_TFT *matrix = new FastLED_ArduinoGFX_TFT(matrixleds, mw, mh, tft);;
    #endif

//----------------------------------------------------------------------------
#elif defined(ST7735_128b128) || defined(ST7735_128b160)
    #define HAS_TFT

    #ifdef ADAFRUIT_TFT
        #include <Adafruit_ST7735.h>
        #include <FastLED_SPITFT_GFX.h>
    #else
        #define NO_TFT_SPI_PIN_DEFAULTS
        #include <FastLED_ArduinoGFX_TFT.h>
    #endif

    /*  https://pinout.xyz/pinout/spi
    SD1331 Pin	    Arduino	ESP8266		ESP32	ESP32	rPi     rPi
    1 GND                                       VSPI    HSPI	SPI0    SPI1
    2 VCC
    3 SCL/SCK/CLK/D0	13	GPIO14/D5	18	14	BC11/22	BC21/40
    4 SDA/SDI/MOSI/D1	11	GPIO13/D7	23	13	BC10/19	BC20/38
    ---- 2 pins above and MISO are HWSPI, pins below are anything
    ---- RST is not part of SPI, it's an out of band signal to reset a TFT
    ---- This could be wired to the ESP32 EN(reset) pin
    5 RES/RST		9	GPIO15/D8	26	26	BC24
    ---- Data/Command pin is not part of SPI but used to tell the TFT if incoming SPI
    ---- data is actually a command, or pixel data.
    6 DC/A0/RS (data)	8	GPIO05/D1	25	25	BC23
    ---- Cable select chooses which SPI device we're talking to, if there is only
    ---- one, it can be tied to ground. Any pin is fine
    7 CS/SS => GND	10	GPIO04/D2	0	2	BC08

    CS2: 2 => if you have 2 different screens, need 2 CS pins

    ---- MISO is not used to talk to TFTs, but is one of the 3 SPI hardware pins
      MISO		12	GPIO12/D6	19	12	BM11/23	BC19/35
    */

    #ifdef ESP32
        #define TFT_RST       26 // Grey
        #define TFT_DC        25 // Purple
        #define TFT_CS         0 // White can be wired to ground if you only have one device
        #define TFT_CS2        2 // Orange if you have 2 different screens
    #elif defined(ESP8266)
        #define TFT_RST       15
        #define TFT_DC         5
        #define TFT_CS         4 // this can be wired to ground if you have one device
        #define TFT_CS2        4
    #else
        #define TFT_RST        9 // Or set to -1 and connect to Arduino RESET pin
        #define TFT_DC         8
        #define TFT_CS         4 // this can be wired to ground if you have one device
        #define TFT_CS2        4
    #endif
    
    #define TFT_MOSI 23 // Blue
    #define TFT_CLK  18 // Green
    #define TFT_MISO 19 // Yellow
    #define TFT_BL 15
    #define TFT_SCK TFT_CLK

    #ifdef ADAFRUIT_TFT
        Adafruit_ST7735 *tft = new Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);
        FastLED_SPITFT_GFX *matrix = new FastLED_SPITFT_GFX(matrixleds, mw, mh, mw, mh, tft, 0);
    #else
        Arduino_DataBus *bus = new Arduino_HWSPI(TFT_DC, TFT_CS);  // 42fps ILI9341 at 80Mhz
        Arduino_ILI9341 *tft = new Arduino_ILI9341(bus, TFT_RST, 0 /* rotation */);
    #endif

    // It would be great if we could do this, but many programs use size related variables to
    // define static arrays, which required constants
    const uint16_t mw = 128;
    #ifdef ST7735_128b128
    const uint16_t mh = 128;
    #else
    const uint16_t mh = 160;
    #endif
    const uint16_t tftw = mw;
    const uint16_t tfth = mh;

    // Used by LEDMatrix
    // templates prevents being able to get the screen size at runtime. This is why templates must die
    const uint16_t MATRIX_TILE_WIDTH =  mw;
    const uint16_t MATRIX_TILE_HEIGHT = mh;

    // Used by LEDMatrix for non Neopixel arrays, LEDMAtrix isn't doing layout, leave at 1
    const uint8_t MATRIX_TILE_H     = 1;
    const uint8_t MATRIX_TILE_V     = 1;
    #ifdef LEDMATRIX
    // cLEDMatrix defines
    cLEDMatrix<-MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
    #endif

    // create the matrix object, and reset the matrixleds pointer in matrix_setup
    CRGB *matrixleds;
    uint8_t matrix_brightness = 255;

    #ifdef ADAFRUIT_TFT
        FastLED_SPITFT_GFX *matrix = new FastLED_SPITFT_GFX(matrixleds, mw, mh, mw, mh, tft, 0);
    #else
        FastLED_ArduinoGFX_TFT *matrix = new FastLED_ArduinoGFX_TFT(matrixleds, mw, mh, tft);
    #endif


//----------------------------------------------------------------------------
#elif defined(SSD1331)
    #define HAS_TFT

    #ifdef ADAFRUIT_TFT
        #include <Adafruit_SSD1331.h>
        #include <FastLED_SPITFT_GFX.h>
    #else
        #define NO_TFT_SPI_PIN_DEFAULTS
        #include <FastLED_ArduinoGFX_TFT.h>
    #endif

    /*  https://pinout.xyz/pinout/spi
    SD1331 Pin	    Arduino	ESP8266		ESP32	ESP32	rPi     rPi
    1 GND                                       VSPI    HSPI	SPI0    SPI1
    2 VCC
    3 SCL/SCK/CLK/D0	13	GPIO14/D5	18	14	BC11/22	BC21/40
    4 SDA/SDI/MOSI/D1	11	GPIO13/D7	23	13	BC10/19	BC20/38
    ---- 2 pins above and MISO are HWSPI, pins below are anything
    ---- RST is not part of SPI, it's an out of band signal to reset a TFT
    ---- This could be wired to the ESP32 EN(reset) pin
    5 RES/RST		9	GPIO15/D8	26	26	BC24
    ---- Data/Command pin is not part of SPI but used to tell the TFT if incoming SPI
    ---- data is actually a command, or pixel data.
    6 DC/A0/RS (data)	8	GPIO05/D1	25	25	BC23
    ---- Cable select chooses which SPI device we're talking to, if there is only
    ---- one, it can be tied to ground. Any pin is fine
    7 CS/SS => GND	10	GPIO04/D2	0	2	BC08

    CS2: 2 => if you have 2 different screens, need 2 CS pins

    ---- MISO is not used to talk to TFTs, but is one of the 3 SPI hardware pins
      MISO		12	GPIO12/D6	19	12	BM11/23	BC19/35
    */

    #ifdef ESP32
        #define TFT_RST  26 // Grey
        #define TFT_DC   25 // Purple
        #define TFT_CS    0 // White can be wired to ground if you only have one device
        #define TFT_CS2   2 // Orange if you have 2 different screens

        #define TFT_MOSI 23 // Blue
        #define TFT_CLK  18 // Yellow
        #define TFT_MISO 19 // Green

    #else
        // ESP8266 + Teensy?
        #define TFT_RST  15
        #define TFT_DC   5
        #define TFT_CS   4

        // You can use any (4 or) 5 pins
        // hwspi hardcodes those pins, no need to redefine them
        #define TFT_MOSI 13
        #define TFT_CLK  14
    #endif
    #define TFT_SCK TFT_CLK

    #ifdef ADAFRUIT_TFT
        #ifdef ESP32
            // Option 1: use any pins but a little slower
            #pragma message "Using SWSPI"
            Adafruit_SSD1331 *tft  = new Adafruit_SSD1331(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK, TFT_RST);
            // HWSPI hangs on ESP32 the moment it is run
            // https://github.com/adafruit/Adafruit-SSD1331-OLED-Driver-Library-for-Arduino/issues/27
            //Adafruit_SSD1331 *tft  = new Adafruit_SSD1331(TFT_CS, TFT_DC, TFT_RST);
        #else
            #pragma message "Using HWSPI"
            Adafruit_SSD1331 *tft = new Adafruit_SSD1331(&SPI, TFT_CS, TFT_DC, TFT_RST);
        #endif
    #else
        Arduino_DataBus *bus = new Arduino_HWSPI(TFT_DC, TFT_CS);
        // do not add 4th IPS argument, even FALSE. On the multi-board, it is sensitive to
        // tft_spi_speed, maybe 80Mhz only (24 seems unstable)
        #if SSD1331_ROTATE == 0
        Arduino_SSD1331 *tft = new Arduino_SSD1331(bus, TFT_RST, 0 /* rotation */);
        #else
        Arduino_SSD1331 *tft = new Arduino_SSD1331(bus, TFT_RST, 1 /* rotation */);
        #endif
    #endif

    uint8_t matrix_brightness = 255;
    #if SSD1331_ROTATE == 0
    const uint16_t mw = 96;
    const uint16_t mh = 64;
    #else
    const uint16_t mw = 64;
    const uint16_t mh = 96;
    #endif
    const uint16_t tftw = mw;
    const uint16_t tfth = mh;
    
    // Used by LEDMatrix
    // templates prevents being able to get the screen size at runtime. This is why templates must die
    const uint16_t MATRIX_TILE_WIDTH =  mw;
    const uint16_t MATRIX_TILE_HEIGHT = mh;

    // Used by LEDMatrix for non Neopixel arrays, LEDMAtrix isn't doing layout, leave at 1
    const uint8_t MATRIX_TILE_H     = 1;
    const uint8_t MATRIX_TILE_V     = 1;


    #ifdef LEDMATRIX
    // cLEDMatrix defines
    cLEDMatrix<-MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
    #endif
    CRGB *matrixleds;


    #ifdef ADAFRUIT_TFT
        #if SSD1331_ROTATE == 0
        FastLED_SPITFT_GFX *matrix = new FastLED_SPITFT_GFX(matrixleds, mw, mh, 96, 64, tft, 0);
        #else
        FastLED_SPITFT_GFX *matrix = new FastLED_SPITFT_GFX(matrixleds, mw, mh, 96, 64, tft, 1);
        #endif
    #else
        FastLED_ArduinoGFX_TFT *matrix = new FastLED_ArduinoGFX_TFT(matrixleds, mw, mh, tft);
    #endif

//----------------------------------------------------------------------------
#elif defined(LINUX_RENDERER_X11)

    #include "TFT_LinuxWrapper.h"
    #include <FastLED_TFTWrapper_GFX.h>

    uint8_t matrix_brightness = 255;


    // Used by LEDMatrix for non Neopixel arrays, LEDMAtrix isn't doing layout, leave at 1
    const uint8_t MATRIX_TILE_H     = 1;
    const uint8_t MATRIX_TILE_V     = 1;

    #ifdef LEDMATRIX
    // cLEDMatrix defines
    cLEDMatrix<MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
    #endif
    CRGB *matrixleds;

    TFT_LinuxWrapper *tft = new TFT_LinuxWrapper(MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT);
    FastLED_TFTWrapper_GFX *matrix = new FastLED_TFTWrapper_GFX(matrixleds, MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT , tft);

//----------------------------------------------------------------------------
#elif defined(LINUX_RENDERER_SDL)
    #include <FastLED_NeoMatrix.h>

    uint8_t matrix_brightness = 128;
    //
    // Used by LEDMatrix
    // All running 1D neopixel code
    #ifdef NEOPIXEL_STRIP
	#pragma message "Neopixel 1D code"
	const uint16_t MATRIX_TILE_WIDTH =  64; // width of EACH NEOPIXEL MATRIX (not total display)
	const uint16_t MATRIX_TILE_HEIGHT=   1; // height of each matrix
    #else
        #undef gif_size
        #define gif_size 192
    #endif
    const uint8_t MATRIX_TILE_H     = 1;  // number of matrices arranged horizontally
    const uint8_t MATRIX_TILE_V     = 1;  // number of matrices arranged vertically

    CRGB *matrixleds;
    #ifdef LEDMATRIX
    // cLEDMatrix defines
    cLEDMatrix<MATRIX_TILE_WIDTH, -MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
    #endif
    //
    // Note that matrixleds can be a global static array, in which case the definition
    // below works, but global static arrays cannot get as much RAM on ESP32 as malloc'ed
    // RAM at runtime in setup, so it's now preferable to pass a NULL value here, which will
    // make the code crash if you use matrix without calling matrix->newLedsPtr(matrixleds)
    // after it's gotten a proper malloc'ed value (this replaces the pointer inside Framebuffer_GFX)
    FastLED_NeoMatrix *matrix = new FastLED_NeoMatrix(matrixleds, MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT,
        NEO_MATRIX_TOP + NEO_MATRIX_LEFT + NEO_MATRIX_ROWS );

//----------------------------------------------------------------------------
#elif defined(RPIRGBPANEL)

    #include <FastLED_RPIRGBPanel_GFX.h>
    // https://github.com/hzeller/rpi-rgb-led-matrix
    // Arduino min/max conflict with g++ math min/max
    #undef min
    #undef max
    #define min(a,b) ((a<b)?(a):(b))
    #define max(a,b) ((a>b)?(a):(b))
    #include <led-matrix.h>
    #define gif_size 192

    uint8_t matrix_brightness = 255;

    // Used by LEDMatrix for non Neopixel arrays, LEDMAtrix isn't doing layout, leave at 1
    const uint8_t MATRIX_TILE_H     = 1;
    const uint8_t MATRIX_TILE_V     = 1;

    #ifdef LEDMATRIX
    // cLEDMatrix defines
    cLEDMatrix<MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX,
        MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS> ledmatrix(false);
    #endif
    CRGB *matrixleds;

    FastLED_RPIRGBPanel_GFX *matrix = new FastLED_RPIRGBPanel_GFX(matrixleds, MATRIX_TILE_WIDTH, MATRIX_TILE_HEIGHT);


//============================================================================
#else
    #error "Please write a matrix config or choose one of the definitions above. If you have a FastLED matrix, define something like M24BY24 at the top of this file. Or put your define in neomatrix_config_whichdefine.h"
#endif

//============================================================================
// End Matrix defines (SMARTMATRIX vs NEOMATRIX and size)
//============================================================================

// Compat for some other demos
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
const uint16_t MATRIX_WIDTH  = MATRIX_TILE_WIDTH *  MATRIX_TILE_H;
const uint16_t MATRIX_HEIGHT = MATRIX_TILE_HEIGHT * MATRIX_TILE_V;

// If the actual display is bigger than the framebuffer (this is needed
// for TFTs which require more FB RAM than you can get on chips like ESP32)
#ifdef HAS_TFT
    uint8_t gfx_scale = (tftw*tfth)/(mw*mh);
#else
// Used by NeoMatrix
    const uint16_t mw = MATRIX_WIDTH;
    const uint16_t mh = MATRIX_HEIGHT;
#endif

// Used by some demos
const uint32_t NUMMATRIX = mw*mh;
const uint32_t NUM_LEDS = NUMMATRIX;

// Compat with SmartMatrix code that uses those variables
// (but don't redefine for SmartMatrix backend)
#ifndef SMARTMATRIX
const uint16_t kMatrixWidth = mw;
const uint16_t kMatrixHeight = mh;
#endif
#pragma GCC diagnostic pop

#ifdef ESP8266
// Turn off Wifi in setup()
// https://www.hackster.io/rayburne/esp8266-turn-off-wifi-reduce-current-big-time-1df8ae
//
#include "ESP8266WiFi.h"
extern "C" {
#include "user_interface.h"
}
#endif // ESP8266

uint8_t gHue = 0; // rotating "base color" used by many of the patterns
uint16_t speed = 255;

float matrix_gamma = 1; // higher number is darker, needed for Neomatrix more than SmartMatrix

// Like XY, but for a mirror image from the top (used by misconfigured code)
int XY2( int x, int y, bool wrap=false) {
    wrap = wrap; // squelch compiler warning
    return matrix->XY(x,MATRIX_HEIGHT-1-y);
}

// FastLED::colorutils needs a signature with uint8_t
uint16_t XY( uint8_t x, uint8_t y) {
    return matrix->XY(x,y);
}
// but x/y can be bigger than 256
uint16_t XY16( uint16_t x, uint16_t y) {
    return matrix->XY(x,y);
}

#if FASTLED_VERSION >= 3009000
static uint16_t fl_matrix_xy(uint16_t x, uint16_t y, uint16_t width, uint16_t height) {
    (void)width;
    (void)height;
    return matrix->XY(x, y);
}
#endif

// Portable blur2d wrapper: passes explicit XYMap on FastLED 3.9+ (avoids weak-XY assert)
static inline void matrix_blur2d(CRGB *leds, uint8_t width, uint8_t height, fract8 blur_amount) {
    if (!leds) return;
#if FASTLED_VERSION >= 3009000
    fl::XYMap xymap = fl::XYMap::constructWithUserFunction(width, height, fl_matrix_xy);
    blur2d(leds, width, height, blur_amount, xymap);
#elif FASTLED_VERSION >= 3001000
    blur2d(leds, width, height, blur_amount);
#else
    (void)width; (void)height; (void)blur_amount;
#endif
}

int wrapX(int x) {
    if (x < 0 ) return 0;
    if (x >= MATRIX_WIDTH) return (MATRIX_WIDTH-1);
    return x;
}

void show_free_mem(const char *pre=NULL) {
    Framebuffer_GFX::show_free_mem(pre);
}

void die(const char *mesg) {
    Serial.println(mesg);
    while(1) delay((uint32_t)1); // while 1 loop only triggers watchdog on ESP chips
}

void *mallocordie(const char *varname, uint32_t req, bool psram=true) {
    // If varname starts with @, show debug for the allocation
    void *mem;

#ifndef BOARD_HAS_PSRAM
    psram = false;
#endif
    if (varname[0] == '@') {
        if (psram) Serial.print("PS");
        Serial.print("Malloc ");
        Serial.print(varname);
        Serial.print(" . Requested bytes: ");
        Serial.println(req);
    }
#ifdef ESP32
    if (psram) {
        mem = ps_malloc(req);
    } else {
        // ESP-IDF routes plain malloc/calloc > CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL (4096)
        // into PSRAM when PSRAM is enabled; request internal 8-bit RAM explicitly.
        mem = heap_caps_calloc(1, req, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    }
#else
    mem = calloc(1, req);
#endif

    if (mem) {
        return mem;
    } else {
        show_free_mem();
        Serial.println("vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv");
        Serial.print("FATAL: ");
        if (psram) Serial.print("ps_");
        Serial.print("malloc failed for ");
        Serial.print(varname);
        Serial.print(" . Requested bytes: ");
        Serial.println(req);
        Serial.println("^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^");
        while (1); // delay(1);  Adding this seems to cause an ESP32 bug
    }
    return NULL;
}

void reboot() {
#if defined(ARDUINO_ARCH_RP2040)
  // Raspberry Pi RP2040 and RP2350
  rp2040.reboot();

#elif defined(ESP32) || defined(ESP8266)
  // Espressif chips
  ESP.restart();

#elif defined(CORE_TEENSY) || defined(__arm__)
  // Teensy and generic ARM Cortex-M (STM32, SAMD, etc.)
  NVIC_SystemReset();

#else
  // Fallback for 8-bit AVR (Arduino Uno, Mega, Nano)
  void (*resetFunc)(void) = 0;
  resetFunc();
#endif
}

uint32_t millisdiff(uint32_t before) {
    return((millis()-before) ? (millis()-before): 1);
}

uint16_t text_width(char *text, Adafruit_GFX *gfx = NULL) {
    if (!gfx) gfx = matrix;
    int16_t dummy;
    uint16_t w, h;

    gfx->getTextBounds(text, 0, 0, &dummy, &dummy, &w, &h);
    return(w);
}

uint16_t text_xcenter(char *text, Adafruit_GFX *gfx = NULL) {
    uint8_t fudge = 0;

    if (!gfx) gfx = matrix;
    // workaround for bug in adafruit::gfx that returns a width too large?
    if (gfx->width() == 24) fudge = 2;
    //Serial.print(gfx->width() );
    //Serial.print(" ");
    //Serial.print(text_width(text, gfx));
    //Serial.print(" ");
    //Serial.println((gfx->width() - text_width(text, gfx)) / 2);
    return(fudge + (gfx->width() - text_width(text, gfx)) / 2);
}

void matrix_setup(bool initserial=true, int reservemem = 40000) {
    reservemem = reservemem; // squelch compiler warning if var is unused.

    if (init_done) {
        Serial.println(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> BUG: matrix_setup called twice");
        return;
    }
    init_done = 1;

    // It's bad to call Serial.begin twice, if your calling script runs it first, make sure
    // you request that it isn't called a 2nd time here.
    if (initserial) {
      Serial.begin(115200);

      #ifndef ESP32
        uint32_t t0 = millis();
        while (!Serial && (millis() - t0 < 4000)) {
          delay(500);
          Serial.println("Priming Serial (especially for RP2xxx chips)");
          Serial.flush();
        }
      #endif

      #ifdef ARDUINO_ARCH_RP2040
        // this is dirty but needed. On RP2350, Serial returns ok, but the end to 
        // end connection isn't working and the boot messages are lost without this
        delay(1000);
      #endif

      // Teensy takes a while to initialize serial port.
      // Teensy 3.0, 3.1/3.2, 3.5, 3.6, 4.0+4.1
      // https://docs.platformio.org/en/latest/platforms/teensy.html
      #if defined(__MK20DX128__) || defined(__MK20DX256__) || defined(__MK64FX512__) || defined(__MK66FX1M0__) || defined(__IMXRT1062__)
          delay(3000);
      #endif

      Serial.println(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> Serial.begin");
    }
    show_free_mem("Memory after setup() starts");

    // Smartmatrix defines the framebuffers itself. Other methods make their own allocation here
    #if !defined(SMARTMATRIX)
        // ESP32 has more memory available for allocation in setup than in global
        // (if this were a global array), so we use malloc here.
        // https://forum.arduino.cc/index.php?topic=647833
        // I would expect faster speeds from non PSRAM but there is a a 32KB L1 cache in front
        // of PSRAM and tests showed that moving this to regular RAM was no faster, partially 
        // because FastLED itself uses PSRAM for the output
        matrixleds = (CRGB *) mallocordie("@matrixleds", sizeof(CRGB) * NUMMATRIX, false);
        // and then fix the until now NULL pointer in the object.
        matrix->newLedsPtr(matrixleds);
        show_free_mem("After matrixleds malloc");
        #ifdef LEDMATRIX
            Serial.println("ledmatrix.SetLEDArray");
            ledmatrix.SetLEDArray(matrixleds);
        #endif
    #endif


    //============================================================================================
    // Matrix Init Start
    //============================================================================================
    #if defined(M24BY24)
        FastLED.addLeds<NEOPIXEL,MATRIXPIN>(matrixleds, NUMMATRIX).setCorrection(TypicalLEDStrip);
        Serial.print("Neomatrix total LEDs: ");
        Serial.print(NUMMATRIX);
        Serial.print(" running on pin: ");
        Serial.println(MATRIXPIN);

    //============================================================================================
    // Example of parallel output
    #elif defined(M32BY8X3)
        // Init Matrix
        // Serialized, 768 pixels takes 26 seconds for 1000 updates or 26ms per refresh
        // FastLED.addLeds<NEOPIXEL,MATRIXPIN>(matrixleds, NUMMATRIX).setCorrection(TypicalLEDStrip);
        // https://github.com/FastLED/FastLED/wiki/Parallel-Output
        // WS2811_PORTA - pins 12, 13, 14 and 15 or pins 6,7,5 and 8 on the NodeMCU
        // This is much faster 1000 updates in 10sec
        // See  https://github.com/FastLED/FastLED/wiki/Parallel-Output for pin definitions
        #ifdef ESP8266
        FastLED.addLeds<WS2811_PORTA,3>(matrixleds, NUMMATRIX/MATRIX_TILE_H).setCorrection(TypicalLEDStrip);
        #else
            FastLED.addLeds<WS2812B,14, GRB>(matrixleds,0*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP).setCorrection(0xAAAAAA);
            FastLED.addLeds<WS2812B,12, GRB>(matrixleds,1*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP).setCorrection(0xAAAAAA);
            FastLED.addLeds<WS2812B,15, GRB>(matrixleds,2*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP).setCorrection(0xAAAAAA);
        #endif
        Serial.print("Neomatrix parallel output, total LEDs: ");
        Serial.println(NUMMATRIX);

    //============================================================================================
    // Serialized (slow-ish) output
    #elif defined(M16BY16T4)
        FastLED.addLeds<NEOPIXEL,MATRIXPIN>(matrixleds, NUMMATRIX).setCorrection(TypicalLEDStrip);
        Serial.print("Neomatrix total LEDs: ");
        Serial.print(NUMMATRIX);
        Serial.print(" running on pin: ");
        Serial.println(MATRIXPIN);

    //============================================================================================
    #elif defined(M64BY64) // 64x64 straight connection (no matrices)
        // https://github.com/FastLED/FastLED/wiki/Multiple-Controller-Examples
        FastLED.addLeds<WS2812B,23, GRB>(matrixleds, 0*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        #ifdef ESP32
            FastLED.addLeds<WS2812B,22, GRB>(matrixleds, 1*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B,27, GRB>(matrixleds, 2*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);   // was 3
            FastLED.addLeds<WS2812B,21, GRB>(matrixleds, 3*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B,19, GRB>(matrixleds, 4*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B,18, GRB>(matrixleds, 5*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B, 5, GRB>(matrixleds, 6*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B, 4, GRB>(matrixleds, 7*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);

            FastLED.addLeds<WS2812B, 0, GRB>(matrixleds, 8*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B, 2, GRB>(matrixleds, 9*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B,15, GRB>(matrixleds,10*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B,25, GRB>(matrixleds,11*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B,26, GRB>(matrixleds,12*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B,14, GRB>(matrixleds,13*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B,12, GRB>(matrixleds,14*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
            FastLED.addLeds<WS2812B,13, GRB>(matrixleds,15*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);

            Serial.print("Neomatrix 16 pin via RMT/I2S 16 way parallel output, total LEDs: ");
            Serial.println(NUMMATRIX);
        #endif // ESP32
        matrix_gamma = 2.4; // higher number is darker, needed for Neomatrix more than SmartMatrix

    //============================================================================================
    #elif defined(GFXDISPLAY_M350BY12) && !defined(ARDUINOONPC)
        // Adafruit Matrixportal HUB75 pinout
        // P01 1	R1	42	Upper half Red
        // P02 2	G1	41	Upper half Green
        // P03 3	B1	40	Upper half Blue
        //     4	GND	—	Ground
        // P04 5	R2	38	Lower half Red
        // P05 6	G2	39	Lower half Green
        // P06 7	B2	37	Lower half Blue
        //     8	E	21	Default Adafruit 64x64 jumper shorts E to Pin 8
        // P07 9	A	45	Row address bit 0
        // P08 10	B	36	Row address bit 1
        // P09 11	C	48	Row address bit 2
        //     12	D	35	Row address bit 3
        // P10 13	CLK	2	Shift clock  => glitching, moved to 41 (2) 2
        // P11 14	LAT	47	Data latch / strobe
        // P12 15	OE	14	Output enable (active low)
        //     16	GND
        #if defined(CONFIG_IDF_TARGET_ESP32S3) && (FASTLED_VERSION >= 3010010)
            // Use RMT (~17 fps, glitch-free): simultaneous 12-pin switching on FLEX_IO
            // causes 74AHCT245 SSN / HUB75 crosstalk without 100-220 ohm series resistors.
            //#define M350_FASTLED_BUS , fl::Bus::FLEX_IO // this gave 64fps but with crosstalk
            #define M350_FASTLED_BUS , fl::Bus::RMT
        #else
            #define M350_FASTLED_BUS
        #endif

        // Actively hold unused HUB75 pins (CLK=2, OE=14) and initially idle strip pins
        // LOW so 74AHCT245 inputs never float and idle ribbon wires act as 0V shields.
        for (int p : {2, 14, 42, 41, 40, 38, 39, 37, 45, 36, 48, 21, 47, 35}) {
            digitalWrite(p, LOW);
            pinMode(p, OUTPUT);
            #if defined(CONFIG_IDF_TARGET_ESP32S3)
            gpio_set_drive_capability((gpio_num_t)p, GPIO_DRIVE_CAP_0);
            #endif
        }

        FastLED.addLeds<WS2812B,42, RGB M350_FASTLED_BUS>(matrixleds, 0*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        FastLED.addLeds<WS2812B,41, RGB M350_FASTLED_BUS>(matrixleds, 1*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        FastLED.addLeds<WS2812B,40, RGB M350_FASTLED_BUS>(matrixleds, 2*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);

        FastLED.addLeds<WS2812B,38, RGB M350_FASTLED_BUS>(matrixleds, 3*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        FastLED.addLeds<WS2812B,39, RGB M350_FASTLED_BUS>(matrixleds, 4*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        FastLED.addLeds<WS2812B,37, RGB M350_FASTLED_BUS>(matrixleds, 5*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);

        FastLED.addLeds<WS2812B,45, RGB M350_FASTLED_BUS>(matrixleds, 6*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        FastLED.addLeds<WS2812B,36, RGB M350_FASTLED_BUS>(matrixleds, 7*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        FastLED.addLeds<WS2812B,48, RGB M350_FASTLED_BUS>(matrixleds, 8*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);

        //FastLED.addLeds<WS2812B, 2, GRB M350_FASTLED_BUS>(matrixleds, 9*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        // P10 was glitchy pin 13 (GPIO 2) -> pin 8 (GPIO 21)
        FastLED.addLeds<WS2812B,21, RGB M350_FASTLED_BUS>(matrixleds, 9*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        FastLED.addLeds<WS2812B,47, RGB M350_FASTLED_BUS>(matrixleds,10*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        //FastLED.addLeds<WS2812B,14, GRB M350_FASTLED_BUS>(matrixleds,11*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        // P12 was glitchy pin 15 (GPIO 14 -> pin 12 (GPIO 35)
        FastLED.addLeds<WS2812B,35, RGB M350_FASTLED_BUS>(matrixleds, 11*NUM_LEDS_PER_STRIP, NUM_LEDS_PER_STRIP);
        FastLED.addLeds<WS2812B, 4, GRB M350_FASTLED_BUS>(matrixleds, 0*NUM_LEDS_PER_STRIP, 1);  // mirror strip 1 pixel 0 to onboard NeoPixel
        #undef M350_FASTLED_BUS

        Serial.print("Neomatrix 12 pin parallel output, total LEDs: ");
        Serial.println(NUMMATRIX);
        matrix_gamma = 2.4; // higher number is darker, needed for Neomatrix more than SmartMatrix

    //============================================================================================
    #elif defined(ESP32_HUB75_MATRIXPANEL)
        Serial.print(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> ESP32_HUB75_MatrixPanel, total LEDs: ");
        Serial.println(NUMMATRIX);

        Serial.println("HUB75 Matrix Init");
        // Configure your matrix setup here
        HUB75_I2S_CFG mxconfig(PANEL_RES_X, PANEL_RES_Y, PANEL_CHAIN);

        // smoother animations, but uses double the RAM. Decrease for big panels if you are short on RAM
        // Actually there seems to be a a reression in 3.1.0 of the lib and this is broken, so disable it.
        //mxconfig.double_buff = true;

        mxconfig.gpio = _pins;
        // Can help with an off by one pixel display error on some panels
        mxconfig.clkphase = false;

        mxconfig.i2sspeed = (HUB75_I2S_CFG::clk_speed) mxconfig_i2sspeed;
        // take down to 20Mhz if 30, or 25 are too fast for your panels
        // mxconfig.i2sspeed = HUB75_I2S_CFG::HZ_20M;
        // this is the fastest latching, increase to reduce ghosting but it will decrease speed
        mxconfig.latch_blanking = 1;
        // This setting is very important, you tell the library the minimum acceptable 
        // refresh rate, and it will adjust bitplanes to match it
        mxconfig.min_refresh_rate = mxconfig_minrefreshrate;   // 120Hz minimum refresh


        // OK, now we can create our matrix object
        hub75matrix = new MatrixPanel_I2S_DMA(mxconfig);

        // Allocate memory and start DMA display
        if (! hub75matrix->begin()) die ("****** !KABOOM! I2S memory allocation failed ***********");
        matrix->sethub75matrix(hub75matrix);

        // create VirtualDisplay object based on our newly created dma_display object
        virtualDisp = new VirtualMatrixPanel((*hub75matrix), NUM_ROWS, NUM_COLS, PANEL_RES_X, PANEL_RES_Y, PANEL_CHAIN_TYPE);
        // Same comment as setfb above.
        matrix->setvirtdisp(virtualDisp);

        Serial.print("MATRIX_WIDTH: ");  Serial.println(PANEL_RES_X*PANEL_CHAIN);
        Serial.print("MATRIX_HEIGHT: "); Serial.println(PANEL_RES_Y);
        Serial.println("VIRTUAL PANEL WIDTH " + String(VPANEL_W));
        Serial.println("VIRTUAL PANEL HEIGHT " + String(VPANEL_H));

        Serial.println("================================================================================================================");
#ifdef ESP32_I2S_DMA_HAS_GET_LSBMSB
        int lsbmsb = hub75matrix->get_lsbMsbTransitionBit();
        if (lsbmsb) {
            Serial.printf( "Requested %d BPP, I2S: %dMhz, effective bpp to match minimum requested Hz (%d): >%d<, Panel Refresh: %dhz\r\n", PIXEL_COLOR_DEPTH_BITS, mxconfig.i2sspeed / 1000000, mxconfig.min_refresh_rate, PIXEL_COLOR_DEPTH_BITS-lsbmsb, hub75matrix->calculated_refresh_rate);
        } else {
            Serial.printf( "Requested and received BPP: %d, I2S: %dMhz, minimum requested %dHz, Panel Refresh: %dhz\r\n", PIXEL_COLOR_DEPTH_BITS, mxconfig.i2sspeed / 1000000, mxconfig.min_refresh_rate, hub75matrix->calculated_refresh_rate);
        }
#else
        Serial.printf( "Requested %d BPP, I2S: %dMhz, effective bpp to match minimum requested Hz (%d): Unknown, Please add https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA/pull/978 , Panel refresh: %dhz\r\n", PIXEL_COLOR_DEPTH_BITS, mxconfig.i2sspeed / 1000000, mxconfig.min_refresh_rate, PIXEL_COLOR_DEPTH_BITS-lsbmsb, hub75matrix->calculated_refresh_rate);
#endif
        Serial.println("================================================================================================================");

        Serial.println("HUB75 Virtual Matrix Init Done");

    //============================================================================================
    #elif defined(RP2XXX_HUB75_PROTOMATTER)

        #ifdef ARDUINO_ARCH_RP2040
            #ifdef USE_TINYUSB
              // Adafruit TinyUSB is active
              #include <Adafruit_TinyUSB.h>
              #define CURRENT_USB_STACK "Adafruit TinyUSB"
            #else
              // Pico SDK is active
              #define CURRENT_USB_STACK "Pico SDK CDC"
            #endif
        #endif

        Serial.print(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> RP2XXX_HUB75_PROTOMATTER MatrixPanel, total LEDs: ");
        Serial.println(NUMMATRIX);

        Serial.println("Matrix FB Init");
        Serial.flush();
        // it's not a good idea to use global arrays on microcontrollers, so we use malloc here.
        matrixleds = (CRGB *) mallocordie("@matrixleds protomatter", sizeof(CRGB) * NUMMATRIX, false);

        // if you are low on RAM, you can change to false
        // without double buffering the screen flashes a lot as it's clearing parts of the
        // framebuffer, so visually you really want it on
        bool doublebuffering = true;
        pm_matrix = new Adafruit_Protomatter( WIDTH, BIT_DEPTH, 1, rgbPins, sizeof(addrPins), addrPins, clockPin, latchPin, oePin, doublebuffering );
        if (!pm_matrix) die("Can't allocate pm_matrix");
    
        matrix = new FastLED_Protomatter_RGBPanel_FrameBuffer_GFX(pm_matrix, matrixleds, mw, mh);
        // Now we can finally set the framebuffer pointer (without this, the lib will crash)
        if (!matrix) die("Can't allocate _matrix");
        matrix->newLedsPtr(matrixleds);
    
        show_free_mem("After matrixleds malloc");
        #ifdef LEDMATRIX
            Serial.println("ledmatrix.SetLEDArray");
    	ledmatrix_ptr = new cLEDMatrix<MATRIX_TILE_WIDTH, -MATRIX_TILE_HEIGHT, HORIZONTAL_MATRIX, MATRIX_TILE_H, MATRIX_TILE_V, HORIZONTAL_BLOCKS>(false);
            ledmatrix.SetLEDArray(matrixleds);
        #endif
    
        Serial.println("HUB75 Matrix Init");
        ProtomatterStatus status = pm_matrix->begin();
        if (status != PROTOMATTER_OK) {
          Serial.print("Protomatter failed: ");
          Serial.println((int)status);
          die("FAIL");
        }

        Serial.print("Compiled with USB Stack: ");
        Serial.println(CURRENT_USB_STACK);
        #ifdef USE_TINYUSB
            Serial.println(">>>>>> WARNING: Adafruit TinyUSB does not seem to handle the reboot to bootloader command, compile with Pico SDK, or send 'F' to manually switch to bootloader before you start flashing, or hold boot, press reset, release boot before flashing <<<<<<");
            #pragma message ">>>>>> WARNING: Adafruit TinyUSB does not seem to handle the reboot to bootloader command, compile with Pico SDK, or send 'F' to manually switch to bootloader before you start flashing, or hold boot, press reset, release boot before flashing <<<<<<";
        #else 
            Serial.println(">>>>>> USB stack should support seamless flashing. If that fails, manually switch to bootloader: hold boot, press reset, release boot <<<<<<");
            #pragma message ">>>>>> USB stack should support seamless flashing. If that fails, manually switch to bootloader: hold boot, press reset, release boot <<<<<<");
        #endif


    //============================================================================================
    #elif defined(FRAMEBUFFER)
        Serial.print(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> Dummy Framebuffer GFX output, total LEDs: ");
        Serial.println(NUMMATRIX);

    //============================================================================================
    #elif defined(SMARTMATRIX)
        matrix_gamma = 1; // SmartMatrix should be good by default.
        matrixLayer.addLayer(&backgroundLayer);
        Serial.print(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> SmartMatrix GFX output, total LEDs: ");
        Serial.println(NUMMATRIX);
        // SmartMatrix takes all the RAM it can get its hands on. Get it to leave some
        // free RAM so that other libraries can work too.
        #ifdef ESP32
            if (reservemem) matrixLayer.begin(reservemem); else matrixLayer.begin();
        #else
            matrixLayer.begin();
        #endif
        matrixLayer.setRefreshRate(240);
        backgroundLayer.enableColorCorrection(true);
        
        // This used to work, now running this causes crash on teensy v4, didn't have the time
        // to check why
        #if 0
        // Quick hello world test
        #ifndef DISABLE_MATRIX_TEST
            Serial.println(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> SmartMatrix Grey Demo");
            backgroundLayer.fillScreen( {0x80, 0x80, 0x80} );
            // backgroundLayer.swapBuffers();
            delay(1000);
        #endif
        #endif
        // This sets the neomatrix and LEDMatrix pointers
        show_callback();

    //============================================================================================
    #elif defined(LINUX_RENDERER_X11)
        // Need to init the underlying TFT SPI engine
        Serial.println("ARDUINOONPC LINUX_RENDERER_X11 tft begin");
        tft->begin();
        matrix->fillScreen(LTDC_BLACK);

    //============================================================================================
    #elif defined(LINUX_RENDERER_SDL)
        FastLED.addLeds<SDL, mw, mh, LINUX_RENDERER_SDL_SCALE>(matrixleds, NUMMATRIX);
        Serial.print("Neomatrix on top of SDL. Please use '+' on numeric keypad for brighter, total LEDs: ");
        Serial.println(NUMMATRIX);
        Serial.println("vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv");
        Serial.print("Using LINUX_RENDERER_SDL_SCALE from Makefile: ");
        Serial.println(LINUX_RENDERER_SDL_SCALE);
        Serial.println(">>> export FASTLED_SCALE=[1-10] for bigger/smaller size <<<");
        Serial.println("^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^");

    //============================================================================================
    #elif defined(RPIRGBPANEL)
        Serial.println("Using rpi-rgb-led-matrix");

        rgb_matrix::RGBMatrix::Options defaults;
        rgb_matrix::RuntimeOptions ropt;
        defaults.hardware_mapping = "regular"; // or e.g. "adafruit-hat"
	// start with null, override per display or chip
        ropt.gpio_slowdown = 0;
        #ifdef GFXDISPLAY_M384BY256
            defaults.rows = 64;
            defaults.cols = 128;
            defaults.chain_length = 4;
            defaults.parallel = 3;
            // 50 is faster but makes the screen dimmer
            defaults.pwm_lsb_nanoseconds = 100;
            // lower color depth definitely helps refresh
            defaults.pwm_bits = 7;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
            // 1 is also an option
            defaults.pwm_dither_bits = 2;
            defaults.led_rgb_sequence = "RBG";
            defaults.panel_type = "FM6126A";
    	    defaults.pixel_mapper_config = "V-mapper";
        #elif GFXDISPLAY_M64BY64_multi4
            defaults.rows = 16;
            defaults.cols = 32;
            defaults.chain_length = 4;
            defaults.parallel = 2;
            // 50 is faster but makes the screen dimmer
            defaults.pwm_lsb_nanoseconds = 100;
            // lower color depth definitely helps refresh
            defaults.pwm_bits = 7;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
            // 1 is also an option
            defaults.pwm_dither_bits = 2;
            defaults.led_rgb_sequence = "RGB";
    	    defaults.pixel_mapper_config = "V-mapper";
    	    defaults.multiplexing = 4;
            // default debug value, take it down to less to remove flickering if needed
            // https://github.com/hzeller/rpi-rgb-led-matrix/issues/483
            // https://github.com/ProjectCodeKw/rpi-rgb-led-matrix/commit/e4405f90e0842e54970601b03386ac68c283d377
            defaults.limit_refresh_rate_hz = 500;
        #elif GFXDISPLAY_M192BY160
            defaults.rows = 32;
            defaults.cols = 64;
            defaults.chain_length = 5;
            defaults.parallel = 3;
            defaults.pwm_lsb_nanoseconds = 100;
            defaults.pwm_bits = 7;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
            defaults.pwm_dither_bits = 2;
            //defaults.led_rgb_sequence = "RBG";
            defaults.panel_type = "FM6126A";
            defaults.pixel_mapper_config = "V-mapper:Z";
        #elif GFXDISPLAY_M192BY128_4_3_Umap_Rot
            defaults.rows = 32;
            defaults.cols = 64;
            defaults.chain_length = 4;
            defaults.parallel = 3;
            defaults.pwm_lsb_nanoseconds = 100;
            defaults.pwm_bits = 7;
            // Time dithering of lower bits
            // 2 changes speed from 400Hz (from 160Hz)
            // or 520Hz with lsb_ns at 50 not 100
            // but things are 1/3rd as bright so
            // we go back to 0 for 333Hz with 50ns
            defaults.pwm_dither_bits = 1;
            //defaults.led_rgb_sequence = "RBG";
            defaults.pixel_mapper_config = "U-mapper;Rotate:90";
            ropt.gpio_slowdown = 2;
        #elif GFXDISPLAY_M128BY128
            defaults.rows = 64;
            defaults.cols = 128;
            defaults.chain_length = 1;
            defaults.parallel = 2;
            defaults.pwm_lsb_nanoseconds = 50;
            defaults.pwm_bits = 6;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
	    // or 520Hz with lsb_ns at 50 not 100
	    // but things are 1/3rd as bright so
	    // we go back to 0 for 333Hz with 50ns
            defaults.pwm_dither_bits = 1;
            defaults.led_rgb_sequence = "RBG";
            defaults.panel_type = "FM6126A";
	    defaults.row_address_type = 0;
            ropt.gpio_slowdown = 3;
        #elif GFXDISPLAY_M128BY128ABC
            defaults.rows = 64;
            defaults.cols = 128;
            defaults.chain_length = 1;
            defaults.parallel = 2;
            defaults.pwm_lsb_nanoseconds = 50;
            defaults.pwm_bits = 6;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
	    // or 520Hz with lsb_ns at 50 not 100
	    // but things are 1/3rd as bright so
	    // we go back to 0 for 333Hz with 50ns
            defaults.pwm_dither_bits = 1;
            defaults.led_rgb_sequence = "RBG";
            defaults.panel_type = "FM6126A";
	    defaults.row_address_type = 5;
            ropt.gpio_slowdown = 4;
        #elif GFXDISPLAY_128BY128ABC_PWM6373_SR1
	    #define PWM_PANEL
            defaults.rows = 64;
            defaults.cols = 128;
            defaults.chain_length = 1;
            defaults.parallel = 2;
            defaults.pwm_lsb_nanoseconds = 50;
            defaults.led_rgb_sequence = "RGB";
	    defaults.spwm_row_address_type = 1;
	    defaults.spwm_register_config = 31;
            defaults.panel_type = "FM6373";
	    ropt.gpio_slowdown = 3;
        #elif GFXDISPLAY_128BY128ABC_PWM6373
	    #define PWM_PANEL
            defaults.rows = 64;
            defaults.cols = 128;
            defaults.chain_length = 1;
            defaults.parallel = 2;
            defaults.pwm_lsb_nanoseconds = 50;
            defaults.led_rgb_sequence = "RGB";
	    defaults.spwm_row_address_type = 0;
	    defaults.spwm_register_config = 31;
            defaults.panel_type = "FM6373";
	    ropt.gpio_slowdown = 4;
        #elif GFXDISPLAY_M128BY192
            defaults.rows = 64;
            defaults.cols = 128;
            defaults.chain_length = 1;
            defaults.parallel = 3;
            defaults.pwm_lsb_nanoseconds = 50;
            defaults.pwm_bits = 7;
            defaults.pwm_dither_bits = 1;
            defaults.led_rgb_sequence = "RBG";
            defaults.panel_type = "FM6126A";
        #elif GFXDISPLAY_M128BY192ABC
            defaults.rows = 64;
            defaults.cols = 128;
            defaults.chain_length = 1;
            defaults.parallel = 3;
	    // 100->50: 180Hz to 333Hz refresh
            defaults.pwm_lsb_nanoseconds = 100;
            defaults.pwm_bits = 7;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
	    // or 520Hz with lsb_ns at 50 not 100
	    // but things are 1/3rd as bright so
	    // we go back to 0 for 333Hz with 50ns
            defaults.pwm_dither_bits = 1;
            defaults.led_rgb_sequence = "RGB";
            defaults.panel_type = "FM6126A";
	    defaults.row_address_type = 5;
            ropt.gpio_slowdown = 2;
            #if RPI02W
                ropt.gpio_slowdown = 3;
            #endif
        #elif GFXDISPLAY_M128BY192ABCPWM
	    #define PWM_PANEL
            defaults.rows = 64;
            defaults.cols = 128;
            defaults.chain_length = 1;
            defaults.parallel = 3;
	    defaults.spwm_row_address_type = 1;
	    defaults.spwm_register_config = 65; // or 7/18/34
            defaults.panel_type = "sm16380sh";
	    // 2, 3, 4 works, but has a few artifcats
	    ropt.gpio_slowdown = 5;
        #elif GFXDISPLAY_M128BY192_4_3_Zmap
            defaults.rows = 32;
            defaults.cols = 64;
            defaults.chain_length = 4;
            defaults.parallel = 3;
            defaults.pwm_lsb_nanoseconds = 100;
            defaults.pwm_bits = 7;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
	    // or 520Hz with lsb_ns at 50 not 100
	    // but things are 1/3rd as bright so
	    // we go back to 0 for 333Hz with 50ns
            defaults.pwm_dither_bits = 1;
            //defaults.led_rgb_sequence = "RBG";
            defaults.pixel_mapper_config = "V-mapper:Z;Rotate:90";
        #elif GFXDISPLAY_M208BY128_13_2_Vmap_Rot
            defaults.rows = 16;
            defaults.cols = 64;
            defaults.chain_length = 13;
            defaults.parallel = 2;
            defaults.pwm_lsb_nanoseconds = 100;
            defaults.pwm_bits = 7;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
	    // or 520Hz with lsb_ns at 50 not 100
	    // but things are 1/3rd as bright so
	    // we go back to 0 for 333Hz with 50ns
            defaults.pwm_dither_bits = 1;
            //defaults.led_rgb_sequence = "RBG";
            defaults.pixel_mapper_config = "V-mapper;Rotate:90";
            // not used, just here for demo
            ropt.gpio_slowdown = 8;
        #elif GFXDISPLAY_M128BY208_13_2_Vmap
            defaults.rows = 16;
            defaults.cols = 64;
            defaults.chain_length = 13;
            defaults.parallel = 2;
            defaults.pwm_lsb_nanoseconds = 100;
            defaults.pwm_bits = 7;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
	    // or 520Hz with lsb_ns at 50 not 100
	    // but things are 1/3rd as bright so
	    // we go back to 0 for 333Hz with 50ns
            // 1 is faster, but seem too dim, let's do 0
            defaults.pwm_dither_bits = 0;
            //defaults.led_rgb_sequence = "RBG";
            defaults.pixel_mapper_config = "V-mapper";
	    // Patterns full of white can cause screen wide flashes
	    // with slowdown 5 due to clock/data de-sync
            ropt.gpio_slowdown = 6;
        #elif GFXDISPLAY_M128BY192_4_3
            defaults.rows = 32;
            defaults.cols = 64;
            defaults.chain_length = 4;
            defaults.parallel = 3;
            defaults.pwm_lsb_nanoseconds = 100;
            defaults.pwm_bits = 7;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
	    // or 520Hz with lsb_ns at 50 not 100
	    // but things are 1/3rd as bright so
	    // we go back to 0 for 333Hz with 50ns
            defaults.pwm_dither_bits = 1;
            //defaults.led_rgb_sequence = "RBG";
            defaults.pixel_mapper_config = "V-mapper;Rotate:90";
        #elif GFXDISPLAY_M192BY256_8_3_Zmap
            defaults.rows = 32;
            defaults.cols = 64;
            defaults.chain_length = 8;
            defaults.parallel = 3;
            defaults.pwm_lsb_nanoseconds = 50;
            defaults.pwm_bits = 6;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
	    // or 520Hz with lsb_ns at 50 not 100
	    // but things are 1/3rd as bright so
	    // we go back to 0 for 333Hz with 50ns
            defaults.pwm_dither_bits = 1;
            //defaults.led_rgb_sequence = "RBG";
            defaults.pixel_mapper_config = "V-mapper:Z";
            // cube works at 2, but real code needs 3
            ropt.gpio_slowdown = 3;
        #elif GFXDISPLAY_M288BY192_9_3_Zmap_Rot
            defaults.rows = 32;
            defaults.cols = 64;
            defaults.chain_length = 9;
            defaults.parallel = 3;
            defaults.pwm_lsb_nanoseconds = 100;
            defaults.pwm_bits = 6;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
	    // or 520Hz with lsb_ns at 50 not 100
	    // but things are 1/3rd as bright so
	    // we go back to 0 for 333Hz with 50ns
            defaults.pwm_dither_bits = 1;
            //defaults.led_rgb_sequence = "RBG";
	    // Note that rotate is too slow on rPi3
            defaults.pixel_mapper_config = "V-mapper:Z;Rotate:270";
        #elif GFXDISPLAY_M288BY192_9_3_Zmap
            defaults.rows = 32;
            defaults.cols = 64;
            defaults.chain_length = 9;
            defaults.parallel = 3;
            defaults.pwm_lsb_nanoseconds = 100;
            defaults.pwm_bits = 6;
	    // Time dithering of lower bits
	    // 2 changes speed from 400Hz (from 160Hz)
	    // or 520Hz with lsb_ns at 50 not 100
	    // but things are 1/3rd as bright so
	    // we go back to 0 for 333Hz with 50ns
            defaults.pwm_dither_bits = 1;
            //defaults.led_rgb_sequence = "RBG";
            defaults.pixel_mapper_config = "V-mapper:Z";
        #else
            defaults.rows = 64;
            defaults.cols = 128;
            defaults.chain_length = 1;
            defaults.parallel = 3;
            defaults.pwm_lsb_nanoseconds = 100;
            defaults.pwm_bits = 7;
            defaults.pwm_dither_bits = 2;
            defaults.led_rgb_sequence = "RBG";
            defaults.panel_type = "FM6126A";
        #endif
        // default debug value, take it down to less to remove flickering if needed
        // https://github.com/hzeller/rpi-rgb-led-matrix/issues/483
        // https://github.com/ProjectCodeKw/rpi-rgb-led-matrix/commit/e4405f90e0842e54970601b03386ac68c283d377
        // defaults.limit_refresh_rate_hz = 200;

        if (!ropt.gpio_slowdown) {
        #if RPI4
            ropt.gpio_slowdown = 4;
        #elif RPI02W
            ropt.gpio_slowdown = 2;
        #else
            ropt.gpio_slowdown = 1;
        #endif
	}
	// stay root (useful for accessing /dev/ttyUSB0 and others)
	ropt.drop_privileges = -1;

        Serial.printf("\n>>>> Panel Addressing: %d and slowdown %d <<<<\n", defaults.row_address_type, ropt.gpio_slowdown);
	#ifdef PWM_PANEL
	    Serial.printf(">>>> SPwM Type: %s, SPWM Row: %d and register config: %d <<<<\n\n", defaults.panel_type, defaults.spwm_row_address_type, defaults.spwm_register_config);
	    if (defaults.spwm_row_address_type > 0) Serial.println("If init fails, make sure you export SPWM_PROFILE_DIR=/root/rpi-rgb-led-matrix_pwm_experiment/lib/spwm/registertest/data/ or something equivalent");
	#else
	    Serial.println("");
	#endif

        RGBMatrix *rgbmatrix = rgb_matrix::CreateMatrixFromOptions(defaults, ropt);
        while (rgbmatrix == NULL) { Serial.println("RGBMatrix did not initialize"); delay (1000); }
        matrix->setMatrix(rgbmatrix);
        Serial.println("RGBPanel RGBMatrix initialized");

    //============================================================================================
    #elif defined(M5STACK)
        // Need to init the underlying TFT SPI engine
        Serial.println("M5STACK begin");
        M5.begin();
        M5.Power.begin();
        M5.Lcd.fillScreen(BLUE);

    //============================================================================================
    #elif defined(ILI9341)
        // On my test bench, my ILI9341 doesn't like more than 24Mhz, although when wired properly
        // it should run at 80Mhz
        tft_spi_speed = 60 * 1000 * 1000;
        Serial.println("");
        Serial.println("ILI9341 tft begin");
        // Need to init the underlying TFT SPI engine
        tft->begin(tft_spi_speed);
        #ifdef ADAFRUIT_TFT
            // Seems that filllscreen initializes the tft so that it works (setAddrWindow)
            tft->fillScreen(ILI9341_DARKGREY);
        #endif

    //============================================================================================
    #elif defined(ST7735_128b160)
        tft_spi_speed = 40 * 1000 * 1000;
        Serial.println("");
        Serial.println("ST7735_128b160 tft begin");
        Serial.println(">>> If you get no display, try resetting, and removing cross talk between wires or decreasing SPI speed <<<<");
        Serial.println("");
        #ifdef ADAFRUIT_TFT
            // initR calls begin for us but does not allow setting SPI speed (hardcoded in the file)
            tft->initR(INITR_BLACKTAB);
            tft->setSPISpeed(tft_spi_speed);
            // fillScreen below does the job
            //tft->setAddrWindow(0, 0, 128, 160);
            // This is required for the screen to work
            tft->fillScreen(ST77XX_GREEN);
        #else
            tft->begin(tft_spi_speed);
        #endif

    //============================================================================================
    #elif defined(ST7735_128b128)
        tft_spi_speed = 40 * 1000 * 1000;
        Serial.println("");
        Serial.println("ST7735_128b128 tft begin");
        Serial.println(">>> If you get no display, try resetting, and removing cross talk between wires or decreasing SPI speed <<<<");
        Serial.println("");
        #ifdef ADAFRUIT_TFT
            // initR calls begin for us but does not allow setting SPI speed (hardcoded in the file)
            tft->initR(INITR_144GREENTAB);
            tft->setSPISpeed(tft_spi_speed);
            // This is required for the screen to work
            tft->fillScreen(ST77XX_GREEN);
        #else
            tft->begin(tft_spi_speed);
        #endif

    //============================================================================================
    #elif defined(SSD1331)
        // Need to init the underlying TFT SPI engine
        tft_spi_speed = 40 * 1000 * 1000;
        Serial.println("");
        Serial.println(">>> If you get no display, try resetting, and removing cross talk between wires or decreasing SPI speed <<<<");
        Serial.println("");
        tft->begin(tft_spi_speed);
        #ifdef ADAFRUIT_TFT
            Serial.println("SSD1331 tft begin (HWSPI broken on ESP32)");
            tft->setSPISpeed(tft_spi_speed);
            // This is very important, or FastLED_SPITFT_GFX::show will not work.
            // Size is hardcoded by TFT size.
            tft->setAddrWindow(0, 0, 96, 64);
        #endif

    //============================================================================================
    #else
        #error "Undefined Matrix"
    #endif
    //============================================================================================
    // Matrix Init End
    //============================================================================================

    #ifdef HAS_TFT
    Serial.print("TFT configured, resolution: ");
    Serial.print(tftw);
    Serial.print("x");
    Serial.print(tfth);
    Serial.print(". GFX size:");
    Serial.print(mw);
    Serial.print("x");
    Serial.print(mh);
    Serial.print(". GFX Size Ratio: ");
    Serial.print(gfx_scale);
    Serial.print(". Speed: ");
    Serial.print(tft_spi_speed);
    Serial.println(" (80Mhz is fastest but sometimes unstable)");
    #endif

    show_free_mem("Before matrix->begin");
    matrix->begin();
    //show_free_mem("After matrix->begin");

    Serial.print("Setting Brightness: ");
    Serial.println(matrix_brightness);
    #if defined(SMARTMATRIX)
        matrixLayer.setBrightness(matrix_brightness);
    #else
        matrix->setBrightness(matrix_brightness);
    #endif
    Serial.print("Gamma Correction: ");
    Serial.println(matrix_gamma);
    // Gamma is used by AnimatedGIFs and others, as such:
    // CRGB color = CRGB(matrix->gamma[red], matrix->gamma[green], matrix->gamma[blue]);
    matrix->precal_gamma(matrix_gamma);

    // Some implementations like ESP32_HUB75_MATRIXPANEL may have random unallocated memory
    // in the framebuffer, so we clear that here
    matrix->fillScreen(0x0000);
    matrix->show();

// LEDMatrix alignment is tricky, this test helps make sure things are aligned correctly
    #ifndef DISABLE_MATRIX_TEST
        #ifdef LEDMATRIX
            // This is meant to help layout panels in the right order and orientation
            Serial.println("LEDMatrix Test");
            ledmatrix.DrawLine (0, 0, ledmatrix.Width() - 1, ledmatrix.Height() - 1, CRGB(0, 255, 0));
            ledmatrix.DrawPixel(0, 0, CRGB(255, 0, 0));
            ledmatrix.DrawPixel(ledmatrix.Width() - 1, ledmatrix.Height() - 1, CRGB(0, 0, 255));

            ledmatrix.DrawLine (ledmatrix.Width() - 5, 4, 4, ledmatrix.Height() - 5, CRGB(128, 128, 128));
            ledmatrix.DrawPixel(ledmatrix.Width() - 5, 4,  CRGB(255, 64, 64));
            ledmatrix.DrawPixel(4, ledmatrix.Height() - 5, CRGB(64, 64, 255));
            matrix->show();
            delay(1000);
        #endif
    #endif

    #ifndef DISABLE_SPEED_TEST
        uint32_t before;
        Serial.println("vvvvvvvvvvvvvvvvvvvvvvvvvv Speed vvvvvvvvvvvvvvvvvvvvvvvvvv");
        #ifdef HAS_TFT
            before = millis();
            for (uint8_t i=0; i<5; i++) {
                tft->fillScreen(0);
                tft->fillScreen(0xFFFF);
            }
            Serial.print("TFT SPI Speed: ");
            Serial.print(tft_spi_speed/1000000);
            Serial.print("Mhz (");
            Serial.print(millisdiff(before));
            Serial.print("ms) Resulting fps: ");
            Serial.println(10*1000 / millisdiff(before));

            before = millis();
            for (uint8_t i=0; i<10; i++) {
              matrix->show(0, 0);
              if (gfx_scale != 1) matrix->show(0, mh);
            }
            Serial.print("Matrix->show() Speed Test: ");
            Serial.print(millisdiff(before));
            Serial.print("ms, fps: ");
            Serial.println(10*1000 / (millisdiff(before)));
            // if only one show() command is run and the whole screen 
            // isn't covered, adjust the scale
            //Serial.println(10*1000 / (millisdiff(before)*gfx_scale));

            before = millis();
            for (uint8_t i=0; i<10; i++) {
              matrix->show(0, 0, true);
              if (gfx_scale != 1) matrix->show(0, mh, true);
            }
            // this bypasses accessing PSRAM but also converting, reading, and
            // writing data in the no PSRAM case.
            Serial.print("Matrix->show() BYPASS Speed Test: ");
            Serial.print(millisdiff(before));
            Serial.print("ms, fps: ");
            Serial.println(10*1000 / (millisdiff(before)));
        #endif // HAS_TFT
        before = millis();
        for (uint16_t i=0; i<5; i++) { 
            matrix->fillScreen(0x0003);
            matrix->show();
            #ifdef HAS_TFT
                if (gfx_scale != 1) matrix->show(0, mh);
            #endif
            matrix->fillScreen(0x000A);
            matrix->show();
            #ifdef HAS_TFT
                if (gfx_scale != 1) matrix->show(0, mh);
            #endif
        }
        Serial.print("Framebuffer::GFX end to end speed test: ");
        Serial.print(millisdiff(before));
        Serial.print("ms, fps: ");
        Serial.println(10*1000 / (millisdiff(before)));
        // Arduino::GFX ILI9314
        //                     tft/gfx/bypass/copy
        // 40fhz, fps no PSRAM: 25/15/22/14       PSRAM: 25/11/21/8
        // 80fhz, fps no PSRAM: 42/19/33/18       PSRAM: 40/14/32/9 (Arduino_HWSPI)
        // 80fhz, fps no PSRAM: 53/21/38/20 Arduino_ESP32SPI
        // 80fhz, fps no PSRAM: 60/20/34/18 Arduino_ESP32SPI_DMA
        //
        // Adafruit ILI9314 (much slower)
        // 80Mhz: TFT 40fps, NO PSRAM: 32fps, PSRAM show: 12fps
        //
        // Old Adafruit numbers:
        // ST7735_128b160: 80Mhz: TFT153fps, NO PSRAM:104fps, PSRAM show: 45fps
        // ST7735_128b160: 40Mhz: TFT 68fps, NO PSRAM: 56fps, PSRAM show: 32fps
        // ST7735_128b160: 20Mhz: TFT 53fps, NO PSRAM: 45fps, PSRAM show: 29fps
        // ST7735_128b128: 40Mhz: TFT117fps, NO PSRAM: 90fps, PSRAM show: 48fps
        //
        // Arduino::GFX is a lot faster (over 100fps)
        // SSD1331: SWSPI: TFT  9fps, NO PSRAM:  9fps, PSRAM show:  8fps
        Serial.println("^^^^^^^^^^^^^^^^^^^^^^^^^^ Speed ^^^^^^^^^^^^^^^^^^^^^^^^^^");
    #endif // DISABLE_SPEED_TEST
    matrix->fillScreen(0x0000);
    matrix->show();
    #ifdef HAS_TFT
        if (gfx_scale != 1) matrix->show(0, mh);
    #endif


    // At least on teensy, due to some framework bug it seems, early
    // serial output gets looped back into serial input
    // Hence, flush input.
    while(Serial.available() > 0) { char t = Serial.read(); t = t; }
    Serial.println("matrix_setup done");
}
#endif // neomatrix_config_h
// vim:sts=4:sw=4:et
