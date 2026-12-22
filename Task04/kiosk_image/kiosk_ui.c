/* Task 4 - the only application of the reduced kiosk OS: the ticket screen.
   It draws straight into the Linux frame buffer, so no desktop, window system or browser is needed.
   Vino Aldrin E, 192511481 */
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include "font.h"

static unsigned char *fb; static struct fb_var_screeninfo v; static struct fb_fix_screeninfo x;
static void box(int x0, int y0, int w, int h, unsigned c) {
  for (int y = y0; y < y0 + h && y < (int)v.yres; y++)
    for (int i = x0; i < x0 + w && i < (int)v.xres; i++) *(unsigned *)(fb + y * x.line_length + i * 4) = c;
}
static void text(int px, int py, const char *s, unsigned c, int k) {      /* k: size of one font pixel */
  for (; *s; s++, px += 16 * k)
    for (int y = 0; y < 32; y++) for (int i = 0; i < 16; i++)
      if (font[*s - 32][y] >> (15 - i) & 1) box(px + i * k, py + y * k, k, k, c);
}
int main(void) {
  int f = open("/dev/fb0", O_RDWR); struct timespec t; char s[64];
  if (f < 0 || ioctl(f, FBIOGET_VSCREENINFO, &v) || ioctl(f, FBIOGET_FSCREENINFO, &x)) { perror("/dev/fb0"); return 1; }
  v.activate = FB_ACTIVATE_NOW | FB_ACTIVATE_FORCE;  /* switch the screen on in graphics mode */
  ioctl(f, FBIOPUT_VSCREENINFO, &v); ioctl(f, FBIOBLANK, FB_BLANK_UNBLANK);
  fb = mmap(NULL, x.smem_len, PROT_READ | PROT_WRITE, MAP_SHARED, f, 0);
  if (fb == MAP_FAILED || v.bits_per_pixel != 32) { fprintf(stderr, "need a 32-bit frame buffer\n"); return 1; }
  const char *st[] = { "1 Airport", "2 Central", "3 Museum", "4 Stadium", "5 University", "6 Harbour" };
  box(0, 0, v.xres, v.yres, 0x0f172a); box(0, 0, v.xres, 96, 0x1e3a8a);
  text(40, 16, "METRO TICKETS", 0xffffff, 2);
  text(40, 124, "Touch your destination", 0xfde68a, 1);
  for (int i = 0; i < 6; i++) {
    int bx = 40 + (i % 2) * 480, by = 180 + (i / 2) * 130;
    box(bx, by, 450, 104, 0x2563eb); text(bx + 30, by + 36, st[i], 0xffffff, 1); text(bx + 330, by + 36, i % 2 ? "Rs 40" : "Rs 30", 0xbbf7d0, 1);
  }
  box(40, 590, 450, 96, 0x16a34a); text(110, 622, "PAY BY CARD", 0xffffff, 1);
  box(520, 590, 450, 96, 0x475569); text(640, 622, "CANCEL", 0xffffff, 1);
  clock_gettime(CLOCK_BOOTTIME, &t);
  snprintf(s, sizeof s, "ready %ld.%02ld s after the kernel started", (long)t.tv_sec, t.tv_nsec / 10000000);
  text(40, 712, s, 0x94a3b8, 1);
  printf("KIOSK READY: ticket screen shown, %s\n", s); fflush(stdout);
  for (;;) pause();                                 /* touch events would be handled here */
}
