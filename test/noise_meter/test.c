// Host test of the NOISE METER: simulated receiver noise through continuum.c, the page as PPM pictures
//   gcc -O1 -DTINYSA4 -I test/noise_meter/stub -I . test/noise_meter/test.c -lm -o /tmp/nm && /tmp/nm /tmp
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
typedef uint16_t pixel_t;
#define OFFSETX 30
#define LCD_WIDTH 480
#define LCD_HEIGHT 320
#define WIDTH 450
#define AREA_WIDTH_NORMAL 450
#define CHART_BOTTOM 310
#define SPI_BUFFER_SIZE 2048
#define REDRAW_AREA 1
enum { LCD_BG_COLOR, LCD_FG_COLOR, LCD_GRID_COLOR, LCD_MENU_COLOR, LCD_MENU_TEXT_COLOR, LCD_TRACE_1_COLOR,
       LCD_LOW_BAT_COLOR, LCD_BRIGHT_COLOR_RED, LCD_BRIGHT_COLOR_GREEN, LCD_GRID_VALUE_COLOR };
#define RGB(r,g,b) (((r)>>3)<<11 | ((g)>>2)<<5 | ((b)>>3))
static const pixel_t palette[] = { RGB(0,0,0), RGB(255,255,255), RGB(128,128,128), RGB(230,230,230), RGB(0,0,0),
  RGB(255,255,0), RGB(255,0,0), RGB(255,128,128), RGB(0,255,0), RGB(196,196,196) };
#define GET_PALTETTE_COLOR(i) palette[i]
static pixel_t spi_buffer[SPI_BUFFER_SIZE], screen[LCD_HEIGHT][LCD_WIDTH], fgc, bgc;
static uint16_t area_width = AREA_WIDTH_NORMAL, redraw_request;
extern const uint8_t x5x7_bits[], x7x11b_bits[];
extern const uint8_t x10x14_bits[];
#define bFONT_GET_WIDTH(ch) (8-(x7x11b_bits[((ch)-0x16)*11]&7))
#define wFONT_GET_HEIGHT 14
#define wFONT_GET_DATA(ch) (&x10x14_bits[((ch)-0x16)*28])
#define wFONT_GET_WIDTH(ch) (14-(x10x14_bits[((ch)-0x16)*28+1]&7))
static void put(int x, int y, pixel_t c)
{
  if (x < 0 || y < 0 || x >= LCD_WIDTH || y >= LCD_HEIGHT) { printf("FAIL: pixel %d,%d outside the screen\n", x, y); exit(1); }
  screen[y][x] = c;
}
static void ili9341_set_foreground(int i) { fgc = palette[i]; }
static void ili9341_set_background(int i) { bgc = palette[i]; }
static void ili9341_fill(int x, int y, int w, int h)
{ if (w <= 0 || h <= 0) { printf("FAIL: empty fill\n"); exit(1); }
  for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) put(x+i, y+j, bgc); }
static void ili9341_bulk(int x, int y, int w, int h)
{ if (w*h > SPI_BUFFER_SIZE) { printf("FAIL: spi_buffer overflow\n"); exit(1); }
  for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) put(x+i, y+j, spi_buffer[j*w+i]); }
static void bits8(const uint8_t *f, int x, int y, int w, int h)
{ for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) put(x+i, y+j, f[j] & (0x80>>i) ? fgc : bgc); }
static void ili9341_drawstring(const char *s, int x, int y)
{ for (; *s; s++) { const uint8_t *f = &x5x7_bits[(*s-0x16)*7]; int w = 8-(f[0]&7); bits8(f, x, y, w, 7); x += w; } }
static void ili9341_drawstring_7x13(const char *s, int x, int y)
{ for (; *s; s++) { const uint8_t *f = &x7x11b_bits[(*s-0x16)*11]; int w = 8-(f[0]&7); bits8(f, x, y, w, 11); x += w; } }
static int ili9341_drawstring_size(const char *s, int x, int y, int size, int x_max)
{ for (; *s; s++) { const uint8_t *f = wFONT_GET_DATA(*s); int w = wFONT_GET_WIDTH(*s);
    if (x > x_max) return x;
    if (w*size + x > x_max) w = (x_max-x)/size;
    if (w*size*14*size > SPI_BUFFER_SIZE) { printf("FAIL: spi_buffer overflow\n"); exit(1); }
    for (int j = 0; j < 14*size; j++) for (int i = 0; i < w*size; i++)
      put(x+i, y+j, (f[j/size*2]<<8 | f[j/size*2+1]) & (0x8000 >> (i/size)) ? fgc : bgc);
    x += w*size; }
  return x; }
int plot_printf(char *str, int size, const char *fmt, ...);
#include "continuum.c"

static double gauss(void)
{ return sqrt(-2*log((rand()+1.0)/(RAND_MAX+1.0))) * cos(6.283185307*rand()/RAND_MAX); }
// RSSI of band limited noise: AVG independent power samples averaged by the receiver, in 0.5 dB steps
static int AVG = 2;
static float rssi(double dBm)
{ double p = 0;
  for (int i = 0; i < 2*AVG; i++) { double g = gauss(); p += g*g; }
  return floor((dBm + 10*log10(p/(2*AVG)))*2 + 0.5)/2; }
static void picture(const char *dir, const char *name)
{ char fn[300]; snprintf(fn, sizeof fn, "%s/%s.ppm", dir, name);
  FILE *f = fopen(fn, "wb"); fprintf(f, "P6 %d %d 255\n", LCD_WIDTH, LCD_HEIGHT);
  for (int y = 0; y < LCD_HEIGHT; y++) for (int x = 0; x < LCD_WIDTH; x++) {
    pixel_t c = screen[y][x]; uint8_t rgb[3] = { (c>>11)*255/31, ((c>>5)&63)*255/63, (c&31)*255/31 }; fwrite(rgb, 3, 1, f); }
  fclose(f); }
static float data[450];
static void run(double dBm, float seconds, float dt)
{ for (float t = 0; t < seconds; t += dt) {
    for (int i = 0; i < 450; i++) data[i] = rssi(dBm);
    continuum_add(data, 450, dt); continuum_draw(false); } }
static int fails;
static void check(bool ok, const char *what) { printf("%s: %s\n", ok ? "ok" : "FAIL", what); if (!ok) fails++; }
int main(int argc, char **argv)
{
  const char *dir = argc > 1 ? argv[1] : ".";
  double worst = 0;
  for (double x = -59; x < 59; x += 0.0137) {
    double e = fabs(10*log10(cont_from_dB(x)) - x); if (e > worst) worst = e; }
  printf("cont_from_dB error %.5f dB\n", worst); check(worst < 0.001, "power conversion");

  const float dt = 0.04f;               // assumed: 450 readings and the drawing, to be measured on the instrument
  for (int s = 0; s < 3; s++) {
    continuum_set_speed(s); continuum_restart();
    const float tau = cont_speeds[s].tau;
    run(-92, 8*tau, dt); continuum_zero();
    double sum = 0, sq = 0; int n = 0, moving = 0;
    for (float t = 0; t < 60*tau; t += dt) { run(-92, dt*0.5f, dt); double v = cont.level - cont.zero; sum += v; sq += v*v; n++; moving += cont.trend != 0; }
    printf("%-6s steady: scatter %.3f dB rms, arrow on %.1f%% of the time\n", cont_speeds[s].name, sqrt(sq/n - sum/n*sum/n), 100.0*moving/n);
    check(moving < n/20, "no arrow on a steady level");
    const double steps[] = { 0.5, -0.5, 1.0, -1.0 };
    for (int k = 0; k < 4; k++) {
      run(-92, 12*tau, dt); continuum_zero();
      float t = 0, seen = -1;
      for (; t < 6*tau; t += dt) { run(-92 + steps[k], dt*0.5f, dt); if (seen < 0 && cont.trend == (steps[k] > 0 ? 1 : -1)) seen = t + dt; }
      const double v = cont.level - cont.zero;
      printf("%-6s %+.1f dB: reads %+.2f dB, arrow after %.2f s\n", cont_speeds[s].name, steps[k], v, seen);
      check(seen > 0 && seen < tau*1.5f && fabs(v - steps[k]) < 0.12, "step seen in time and read right");
    }
  }
  // Pages: a feed moved by hand on the Sun
  continuum_set_speed(0); continuum_restart(); continuum_draw(true);
  run(-92, 5, dt); continuum_zero();
  run(-91.5, 5, dt); run(-91.0, 5, dt); run(-90.4, 5, dt); run(-91.1, 0.6, dt);
  continuum_draw(true); picture(dir, "falling");
  run(-91.0, 4, dt); run(-90.4, 0.5, dt); continuum_draw(true); picture(dir, "rising");
  area_width = AREA_WIDTH_NORMAL - 80; run(-90.4, 3, dt); continuum_draw(false); picture(dir, "menu");
  area_width = AREA_WIDTH_NORMAL; run(-60, 3, dt); run(-120, 3, dt); continuum_draw(true); picture(dir, "extreme");
  cont_autoscale = false; cont_scale = 3; run(-92, 25, dt); continuum_draw(true); picture(dir, "fixed");
  printf("%s\n", fails ? "FAILED" : "ALL PASSED");
  return fails != 0;
}
