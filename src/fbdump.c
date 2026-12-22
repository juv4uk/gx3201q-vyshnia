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
#define LEN  (40UL << 20)
static unsigned long buf[16384];
void _start(void) {
    long fd = sys(5, (long)"/dev/mem", 0, 0, 0, 0, 0);
    if (fd < 0) sys(1, 2, 0, 0, 0, 0, 0);
    long p = sys(192, 0, LEN, 1 /*PROT_READ*/, 1 /*MAP_SHARED*/, fd, PHYS >> 12);
    if ((unsigned long)p > 0xfffff000UL) sys(1, 3, 0, 0, 0, 0, 0);
    const volatile unsigned long *s = (const volatile unsigned long *)p;
    unsigned long o, i;
    for (o = 0; o < LEN / 4; o += 16384) {
        for (i = 0; i < 16384; i++) buf[i] = s[o + i];
        unsigned long done = 0;
        while (done < sizeof buf) {
            long w = sys(4, 1, (long)buf + done, sizeof buf - done, 0, 0, 0);
            if (w <= 0) sys(1, 4, 0, 0, 0, 0, 0);
            done += w;
        }
    }
    sys(1, 0, 0, 0, 0, 0, 0);
    for (;;) ;
}
