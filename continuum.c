/*
 * NOISE METER (continuum): total noise power against time, to peak a feed or a dish on the noise of the Sun or the Moon.
 * The tinySA sits in zero span on the IF of a transverter. Every zero span sweep is averaged in linear power
 * and smoothed with the time constant of the selected speed. The page shows the level in dB relative to a
 * zero set by the user, whether it rises or falls, the maximum reached and the level against time.
 *
 * Copyright (c) 2026 DC-Lab
 *
 * This is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3, or (at your option)
 * any later version.
 *
 * The software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */
// Included by plot.c, and by the host test

#define CONT_POINTS       207           // chart points
#define CONT_PX           2             // pixels per point
#define CONT_GUTTER       36            // scale values left of the chart
#define CONT_TOP          124           // chart top
#define CONT_DIV_PX       29
#define CONT_DIVS         6
#define CONT_HEIGHT       (CONT_DIV_PX * CONT_DIVS)
#define CONT_BIG          5             // size of the main value
#define CONT_HIST_ONE     200           // history units per dB
#define CONT_EMPTY        INT16_MIN

static const struct {
  const char *name;
  float tau;                            // time constant, seconds
  float chart;                          // time over the whole chart, seconds
} cont_speeds[] = {
  { "FAST",   0.3f,  30.0f },
  { "MEDIUM", 1.0f,  90.0f },
  { "SLOW",   5.0f, 450.0f },
};
static const float cont_scales[] = { 0.1f, 0.2f, 0.5f, 1.0f, 2.0f, 5.0f, 10.0f };
#define CONT_SCALES ((int)(sizeof(cont_scales)/sizeof(cont_scales[0])))

uint8_t cont_speed = 0;
bool    cont_autoscale = true;
uint8_t cont_scale = 2;                 // index in cont_scales

static struct {
  float   power;                        // smoothed power, relative to 0 dBm / 10^(base/10)
  float   base;                         // dBm, keeps the powers near 1
  float   weight;                       // averaged time until the time constant is reached
  float   level;                        // smoothed level in dBm
  float   slow;                         // the level some time constants ago, for the trend
  float   var;                          // variance of a single block, dB^2
  float   last_block;
  float   zero;
  float   max;
  float   hist_time;                    // time since the last chart point
  float   chart_bottom;                 // dB relative to zero
  float   since_draw;
  int8_t  trend;
  bool    valid;
  bool    set_zero;                     // take the zero as soon as there is a level
} cont;
static int16_t cont_hist[CONT_POINTS];  // level - base, oldest first

// 10^(x/10) with an error below 0.001 dB: expf() is too slow for every sample
float cont_from_dB(float x)
{
  x *= 0.33219281f;                     // log2(10)/10
  if (x < -60) return 0;
  if (x > 60) x = 60;
  int i = (int)x;
  if (x < i) i--;
  float f = x - i;
  union { float f; uint32_t u; } p;
  p.u = (uint32_t)(i + 127) << 23;
  return p.f * (1.0f + f*(0.69315168f + f*(0.24013971f + f*(0.05586657f + f*0.01084204f))));
}

static void cont_clear_chart(void)
{
  for (int i = 0; i < CONT_POINTS; i++)
    cont_hist[i] = CONT_EMPTY;
  cont.hist_time = 0;
}

void continuum_restart(void)            // other receiver settings: nothing measured before is comparable
{
  cont.valid = false;
  cont.set_zero = true;
  cont.weight = 0;
  cont.trend = 0;
  cont_clear_chart();
}

void continuum_reset_max(void)
{
  cont.max = cont.level;
}

void continuum_zero(void)
{
  cont.zero = cont.level;
  continuum_reset_max();
}

void continuum_set_speed(int s)
{
  const int count = sizeof(cont_speeds)/sizeof(cont_speeds[0]);
  cont_speed = s < 0 ? count - 1 : s % count;
  cont_clear_chart();                   // the time axis changes, zero and maximum stay
}

void continuum_next_scale(void)
{
  cont_autoscale = false;
  cont_scale = (cont_scale + 1) % CONT_SCALES;
}

const char *continuum_speed_name(void) { return cont_speeds[cont_speed].name; }
float continuum_scale(void) { return cont_scales[cont_scale]; }

// One block of samples in dBm, taken in dt seconds
void continuum_add(const float *data, int count, float dt)
{
  if (!cont.valid)
    cont.base = data[count/2];
  float sum = 0;
  for (int i = 0; i < count; i++)
    sum += cont_from_dB(data[i] - cont.base);
  sum /= count;
  if (sum <= 0) return;
  if (dt > 1.0f) dt = 1.0f;             // a menu or keypad kept the sweep waiting
  const float block = cont.base + 10.0f * log10f(sum);
  const float tau = cont_speeds[cont_speed].tau;

  if (!cont.valid) {
    cont.valid = true;
    cont.power = sum;
    cont.weight = 0;
    cont.level = cont.slow = cont.last_block = block;
    cont.var = 0.01f;
  }
  cont.weight += dt;
  if (cont.weight > tau) cont.weight = tau;
  const float a = dt < cont.weight ? 1.0f - expf(-dt / cont.weight) : 1.0f;
  cont.power += (sum - cont.power) * a;
  cont.level = cont.base + 10.0f * log10f(cont.power);

  // Scatter of the blocks from their differences, a slow drift does not count
  const float d = block - cont.last_block;
  cont.last_block = block;
  const float d2 = d*d*0.5f;
  cont.var += ((d2 > cont.var*9 ? cont.var*9 : d2) - cont.var) * 0.05f;

  // Rising or falling: against the level about 3 time constants ago, when it is more than noise
  cont.slow += (cont.level - cont.slow) * (dt < 3*tau ? dt/(3*tau) : 1.0f);
  const float diff = cont.level - cont.slow;
  float gate = 3.0f * sqrtf(cont.var * dt / (2*tau + dt));
  if (gate < 0.03f) gate = 0.03f;
  if (cont.trend && diff * cont.trend > gate*0.5f) ;                  // hysteresis
  else cont.trend = diff > gate ? 1 : (diff < -gate ? -1 : 0);

  if (cont.set_zero && cont.weight >= tau) {
    cont.set_zero = false;
    continuum_zero();
    cont.slow = cont.level;
    cont.trend = 0;
  }
  if (cont.set_zero)
    cont.zero = cont.max = cont.level;
  else if (cont.level > cont.max)
    cont.max = cont.level;

  const float step = cont_speeds[cont_speed].chart / CONT_POINTS;
  cont.hist_time += dt;
  while (cont.hist_time >= step) {
    cont.hist_time -= step;
    memmove(cont_hist, cont_hist + 1, sizeof(cont_hist) - sizeof(cont_hist[0]));
    float h = (cont.level - cont.base) * CONT_HIST_ONE;
    if (h >  32000) h =  32000;
    if (h < -32000) h = -32000;
    cont_hist[CONT_POINTS-1] = (int16_t)h;
  }
  cont.since_draw += dt;
}

// The dB per division and the bottom of the chart, relative to zero
static void cont_fit_chart(int points)
{
  const float offset = cont.base - cont.zero;
  float lo = cont.level - cont.zero, hi = lo;
  if (cont_autoscale) {
    for (int i = CONT_POINTS - points; i < CONT_POINTS; i++) {
      if (cont_hist[i] == CONT_EMPTY) continue;
      const float v = cont_hist[i] / (float)CONT_HIST_ONE + offset;
      if (v < lo) lo = v;
      if (v > hi) hi = v;
    }
    while (cont_scale < CONT_SCALES-1 && hi - lo > cont_scales[cont_scale] * (CONT_DIVS-1))
      cont_scale++;
    while (cont_scale > 0 && hi - lo < cont_scales[cont_scale-1] * (CONT_DIVS-2))
      cont_scale--;
  }
  const float s = cont_scales[cont_scale];
  const float b = cont.chart_bottom;
  const float on_grid = b/s - floorf(b/s + 0.5f);
  if (lo < b || hi > b + s*CONT_DIVS || on_grid > 0.01f || on_grid < -0.01f)
    cont.chart_bottom = floorf((lo + hi)/2/s + 0.5f) * s - s*(CONT_DIVS/2);
}

static int cont_y(float v)              // chart row of a level relative to zero, clipped
{
  float y = CONT_HEIGHT - 1 - (v - cont.chart_bottom) * CONT_DIV_PX / cont_scales[cont_scale];
  return y < 0 ? 0 : (y > CONT_HEIGHT-1 ? CONT_HEIGHT-1 : (int)y);
}

static void cont_draw_chart(int width)
{
  const int points = width / CONT_PX < CONT_POINTS ? width / CONT_PX : CONT_POINTS;
  cont_fit_chart(points);
  const pixel_t bg = GET_PALTETTE_COLOR(LCD_BG_COLOR), grid = GET_PALTETTE_COLOR(LCD_GRID_COLOR);
  const pixel_t line = GET_PALTETTE_COLOR(LCD_TRACE_1_COLOR), top = GET_PALTETTE_COLOR(LCD_BRIGHT_COLOR_RED);
  const pixel_t zero = GET_PALTETTE_COLOR(LCD_FG_COLOR);
  const float bottom = cont.chart_bottom, range = cont_scales[cont_scale] * CONT_DIVS;
  const float max = cont.max - cont.zero;
  const int max_y  = max >= bottom && max <= bottom + range ? cont_y(max) : -1;
  const int zero_y = 0 >= bottom && 0 <= bottom + range ? cont_y(0) : -1;
  const float offset = cont.base - cont.zero;
  int last_y = -1;
  enum { STRIP = 8 };                   // STRIP * CONT_HEIGHT pixels fit in spi_buffer
  for (int x = 0; x < points * CONT_PX; x += STRIP) {
    const int w = points * CONT_PX - x < STRIP ? points * CONT_PX - x : STRIP;
    for (int c = 0; c < w; c++) {
      pixel_t *p = spi_buffer + c;
      const int gx = points * CONT_PX - 1 - (x + c);  // from now backwards
      for (int y = 0; y < CONT_HEIGHT; y++, p += w)
        *p = y == max_y && ((x + c) & 7) < 5 ? top :
             y == zero_y ? zero :
             ((y + 1) % CONT_DIV_PX == 0 || y == 0) && ((x + c) & 3) == 0 ? grid :
             gx % (CONT_POINTS * CONT_PX / 6) == 0 && (y & 3) == 0 ? grid : bg;
      const int16_t h = cont_hist[CONT_POINTS - points + (x + c) / CONT_PX];
      if (h == CONT_EMPTY) { last_y = -1; continue; }
      const int y = cont_y(h / (float)CONT_HIST_ONE + offset);
      int y0 = last_y < 0 ? y : last_y, y1 = y;
      if (y0 > y1) { int t = y0; y0 = y1; y1 = t; }
      if (y1 < CONT_HEIGHT-1) y1++;     // 2 pixels thick
      for (int i = y0; i <= y1; i++)
        spi_buffer[i*w + c] = line;
      last_y = y;
    }
    ili9341_bulk(OFFSETX + CONT_GUTTER + x, CONT_TOP, w, CONT_HEIGHT);
  }
  ili9341_set_foreground(LCD_GRID_VALUE_COLOR);
  ili9341_set_background(LCD_BG_COLOR);
  for (int i = 0; i <= CONT_DIVS; i++) {
    char text[10];
    plot_printf(text, sizeof(text), "%+6.1f", bottom + range - i * cont_scales[cont_scale]);
    ili9341_drawstring(text, OFFSETX + 2, CONT_TOP + i*CONT_DIV_PX - (i == 0 ? 0 : (i == CONT_DIVS ? 8 : 4)));
  }
}

// A character of the 10x14 font enlarged row by row: any size fits in spi_buffer
static int cont_draw_big(uint8_t ch, int x, int y, int size, pixel_t fg, pixel_t bg)
{
  const uint16_t *font = (const uint16_t *)wFONT_GET_DATA(ch);
  const int w = wFONT_GET_WIDTH(ch);
  for (int r = 0; r < wFONT_GET_HEIGHT; r++) {
    uint16_t bits = *font++;
    bits = (bits >> 8) | (bits << 8);
    pixel_t *p = spi_buffer;
    for (int i = 0; i < size; i++)
      for (int c = 0; c < w * size; c++)
        *p++ = (0x8000 >> (c / size)) & bits ? fg : bg;
    ili9341_bulk(x, y + r*size, w*size, size);
  }
  return x + w*size;
}

static void cont_clear(int x, int y, int x_end, int h)
{
  ili9341_set_background(LCD_BG_COLOR);
  if (x < x_end)
    ili9341_fill(x, y, x_end - x, h);
}

static void cont_draw_trend(int x, int y)
{
  enum { SIZE = 44 };
  cont_clear(x, y, x + SIZE, SIZE);
  ili9341_set_background(cont.trend > 0 ? LCD_BRIGHT_COLOR_GREEN : cont.trend < 0 ? LCD_LOW_BAT_COLOR : LCD_GRID_COLOR);
  if (cont.trend == 0)
    ili9341_fill(x, y + SIZE/2 - 4, SIZE, 8);
  else
    for (int i = 0; i < SIZE/2; i++)    // a triangle, 2 rows a step
      ili9341_fill(x + SIZE/2 - 1 - i, y + 2*(cont.trend > 0 ? i : SIZE/2 - 1 - i), 2 + 2*i, 2);
}

#define CONT_BUTTON_X   (OFFSETX + WIDTH - 88)
#define CONT_BUTTON_H   40
static void cont_draw_buttons(void)
{
  static const char * const names[] = { "ZERO", "MAX RESET" };
  for (int i = 0; i < 3; i++) {
    const char *s = i < 2 ? names[i] : cont_speeds[cont_speed].name;
    int w = 0;
    for (const char *p = s; *p; p++) w += bFONT_GET_WIDTH((uint8_t)*p);
    ili9341_set_background(LCD_MENU_COLOR);
    ili9341_fill(CONT_BUTTON_X, i*CONT_BUTTON_H + 1, 87, CONT_BUTTON_H - 3);
    ili9341_set_foreground(LCD_MENU_TEXT_COLOR);
    ili9341_drawstring_7x13(s, CONT_BUTTON_X + (87 - w)/2, i*CONT_BUTTON_H + 14);
  }
}

bool continuum_touch(int x, int y)      // the buttons of the page
{
  if (x < CONT_BUTTON_X || y >= 3*CONT_BUTTON_H)
    return false;
  switch (y / CONT_BUTTON_H) {
    case 0: continuum_zero(); break;
    case 1: continuum_reset_max(); break;
    default: continuum_set_speed(cont_speed + 1); break;
  }
  redraw_request |= REDRAW_AREA;
  return true;
}

void continuum_draw(bool all)
{
  static uint8_t slow_count;
  static uint16_t last_width;
  if (last_width != area_width) {       // a menu opened or closed
    last_width = area_width;
    all = true;
  }
  if (!all && cont.since_draw < 0.08f) return;          // at most 12 times a second, measuring goes first
  cont.since_draw = 0;
  const int right = OFFSETX + area_width;
  const bool buttons = area_width == AREA_WIDTH_NORMAL; // else the menu is there
  if (all) {
    cont_clear(OFFSETX, 0, right, CHART_BOTTOM);
    if (buttons) cont_draw_buttons();
  }
  if (!cont.valid) return;
  char text[24];
  const int text_end = buttons ? CONT_BUTTON_X - 2 : right;
  const float level = cont.level - cont.zero, max = cont.max - cont.zero;

  plot_printf(text, sizeof(text), "%+.2f", level);
  const pixel_t fg = GET_PALTETTE_COLOR(cont.trend > 0 ? LCD_BRIGHT_COLOR_GREEN : cont.trend < 0 ? LCD_BRIGHT_COLOR_RED : LCD_FG_COLOR);
  int x = OFFSETX + 4;
  const int trend_x = text_end - 48;
  for (const char *p = text; *p && x + wFONT_GET_WIDTH((uint8_t)*p)*CONT_BIG <= trend_x; p++)
    x = cont_draw_big(*p, x, 2, CONT_BIG, fg, GET_PALTETTE_COLOR(LCD_BG_COLOR));
  cont_clear(x, 2, trend_x, wFONT_GET_HEIGHT*CONT_BIG);
  cont_draw_trend(trend_x, 14);

  ili9341_set_background(LCD_BG_COLOR);
  ili9341_set_foreground(LCD_BRIGHT_COLOR_RED);
  plot_printf(text, sizeof(text), "MAX%+.2f", max);
  x = ili9341_drawstring_size(text, OFFSETX + 4, 77, 2, text_end);
  cont_clear(x, 77, OFFSETX + 196, 28);
  ili9341_set_background(LCD_BG_COLOR);
  ili9341_set_foreground(LCD_FG_COLOR);
  plot_printf(text, sizeof(text), "%.2fdB", level - max);
  x = ili9341_drawstring_size(text, OFFSETX + 198, 77, 2, text_end);
  cont_clear(x, 77, text_end, 28);

  if (all || ++slow_count >= 3) {       // the chart needs less updates
    slow_count = 0;
    cont_draw_chart(area_width - CONT_GUTTER);
    char info[64];
    const float t = cont_speeds[cont_speed].chart;
    plot_printf(info, sizeof(info), "%.2fdBm  %.1fdB/div%s  %ds  ", cont.level,
                cont_scales[cont_scale], cont_autoscale ? " AUTO" : "", (int)t);
    ili9341_set_foreground(LCD_GRID_VALUE_COLOR);
    ili9341_set_background(LCD_BG_COLOR);
    cont_clear(OFFSETX + 4, 109, text_end, 13);
    ili9341_drawstring_7x13(info, OFFSETX + 4, 109);
  }
}
