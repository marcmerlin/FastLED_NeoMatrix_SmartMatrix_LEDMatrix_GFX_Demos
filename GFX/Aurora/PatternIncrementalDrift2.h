/*
*
* Aurora: https://github.com/pixelmatix/aurora
* Copyright (c) 2014 Jason Coon
*
* Permission is hereby granted, free of charge, to any person obtaining a copy of
* this software and associated documentation files (the "Software"), to deal in
* the Software without restriction, including without limitation the rights to
* use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
* the Software, and to permit persons to whom the Software is furnished to do so,
* subject to the following conditions:
*
* The above copyright notice and this permission notice shall be included in all
* copies or substantial portions of the Software.
*
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
* IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
* FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
* COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
* IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
* CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/
#include "matrix.h"

#ifndef PatternIncrementalDrift2_H
#define PatternIncrementalDrift2_H

class PatternIncrementalDrift2 : public AuroraDrawable {
  public:
    PatternIncrementalDrift2() {
      name = (char *)"Incremental Drift Rose";
    }

    unsigned int drawFrame() {
      uint8_t dim = beatsin8(2, 170, 250);
      effects.DimAll(dim);

      for (uint16_t i = 0; i < MATRIX_WIDTH; i++)
      {
        CRGB color;

        uint16_t x = 0;
        uint16_t y = 0;

        if (MATRIX_WIDTH > 255) {
          uint16_t k = (i < MATRIX_CENTER_X) ? i : (MATRIX_WIDTH - 1 - i);
          uint16_t bpm88 = (uint16_t)(256 + k * 96); // Q8.8: 1.0 BPM at edges -> 66.25 BPM at center
          uint16_t ky = ((uint32_t)k * (MATRIX_HEIGHT / 2)) / MATRIX_CENTER_X;
          if (i < MATRIX_CENTER_X) {
            x = beatsin16(bpm88, k, MATRIX_WIDTH - 1 - k, 0, 16384);
            y = beatsin16(bpm88, ky, MATRIX_HEIGHT - 1 - ky, 0, 0);
            color = effects.ColorFromCurrentPalette(i * 14);
          } else {
            x = beatsin16(bpm88, k, MATRIX_WIDTH - 1 - k, 0, 0);
            y = beatsin16(bpm88, ky, MATRIX_HEIGHT - 1 - ky, 0, 16384);
            color = effects.ColorFromCurrentPalette((31 - i) * 14);
          }
        } else {
          if (i < MATRIX_CENTER_X) {
            x = beatcos8((i + 1) * 2, i, MATRIX_WIDTH - i);
            y = beatsin8((i + 1) * 2, i, MATRIX_HEIGHT - i);
            color = effects.ColorFromCurrentPalette(i * 14);
          }
          else
          {
            x = beatsin8((MATRIX_WIDTH  - i) * 2, MATRIX_WIDTH - i, i + 1);
            y = beatcos8((MATRIX_HEIGHT - i) * 2, MATRIX_HEIGHT - i, i + 1);
            color = effects.ColorFromCurrentPalette((31 - i) * 14);
          }
        }
        //backgroundLayer.drawPixel(x, y, color);
        matrix->drawPixel(x, y, color);
      }

      return 0;
    }
};

#endif
