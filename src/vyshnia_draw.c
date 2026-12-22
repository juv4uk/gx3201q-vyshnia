/* SPDX-License-Identifier: LicenseRef-VOLNOSTI */
/* Лише читання, без libc: системні виклики напряму (ядро 2.6.27, C-SKY ABIv1). */
static long sys(long n, long a, long b, long c, long d, long e, long f) {
    register long r1 asm("r1") = n;
    register long r2 asm("r2") = a;
    register long r3 asm("r3") = b;
    register long r4 asm("r4") = c;
    register long r5 asm("r5") = d;
    register long r6 asm("r6") = e;
    register long r7 asm("r7") = f;
    asm volatile("trap 0" : "+r"(r2) : "r"(r1), "r"(r3), "r"(r4), "r"(r5), "r"(r6), "r"(r7) : "memory");
    return r2;
}
#define PHYS 0x1d800000UL
#define W 1280
#define H 720
#define BLACK 0xff000000u
#define WHITE 0xffffffffu
#define RED   0xffb0102au
#define GREEN 0xff2e7d32u
#define X0 340
#define Y0 190
#define WW 600
#define WH 340
static const unsigned char font[5][7] = {{30,17,17,30,17,17,30},{17,17,19,21,25,17,17},{21,21,21,21,21,21,31},{17,17,17,31,17,17,17},{15,17,17,15,5,9,17}};
static const char *cherry[9] = {"......GG....",".....G.G....","....G...G...","...G.....G..","..RRR...RRR.",".RRRRR.RRRRR",".RWRRR.RWRRR",".RRRRR.RRRRR","..RRR...RRR."};
static unsigned int saved[WW * WH], drawn[WW * WH];
static void box(int x, int y, int w, int h, unsigned int c) {
    int i, j;
    for (j = y; j < y + h; j++) for (i = x; i < x + w; i++) drawn[j * WW + i] = c;
}
void _start(void) {
    long fd = sys(5, (long)"/dev/mem", 2 | 010000 /* O_RDWR|O_SYNC */, 0, 0, 0, 0);
    if (fd < 0) sys(1, 2, 0, 0, 0, 0, 0);
    long p = sys(192, 0, W * H * 4, 3, 1, fd, PHYS >> 12);
    if ((unsigned long)p > 0xfffff000UL) sys(1, 3, 0, 0, 0, 0, 0);
    volatile unsigned int *fb = (volatile unsigned int *)p;
    int i, j, k;
    box(0, 0, WW, WH, BLACK);
    box(3, 3, WW - 6, WH - 6, WHITE);
    for (j = 12; j < 44; j += 6) box(10, j, WW - 20, 2, BLACK);
    box(3, 50, WW - 6, 3, BLACK);
    box(22, 14, 26, 26, WHITE); box(25, 17, 20, 20, BLACK); box(28, 20, 14, 14, WHITE);
    for (j = 0; j < 9; j++) for (i = 0; i < 12; i++) {
        char c = cherry[j][i];
        if (c != '.') box(228 + i * 12, 80 + j * 12, 12, 12, c == 'R' ? RED : c == 'G' ? GREEN : WHITE);
    }
    for (k = 0; k < 5; k++) for (j = 0; j < 7; j++) for (i = 0; i < 5; i++)
        if (font[k][j] & (16 >> i)) box(126 + k * 72 + i * 12, 220 + j * 12, 12, 12, BLACK);
    for (j = 0; j < WH; j++) for (i = 0; i < WW; i++) {
        saved[j * WW + i] = fb[(Y0 + j) * W + X0 + i];
        fb[(Y0 + j) * W + X0 + i] = drawn[j * WW + i];
    }
    long ts[2] = {60, 0};
    sys(162, (long)ts, 0, 0, 0, 0, 0);
    for (j = 0; j < WH; j++) for (i = 0; i < WW; i++)
        if (fb[(Y0 + j) * W + X0 + i] == drawn[j * WW + i]) fb[(Y0 + j) * W + X0 + i] = saved[j * WW + i];
    sys(1, 0, 0, 0, 0, 0, 0);
    for (;;) ;
}
