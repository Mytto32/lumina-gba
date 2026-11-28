#include <gba.h>

void rect(int x, int y, int w, int h, u16 color) {
    u16 *video = (u16*)VRAM;
    for (int yy = 0; yy < h; yy++) {
        for (int xx = 0; xx < w; xx++) {
            int px = x + xx;
            int py = y + yy;
            if (px >= 0 && px < 240 && py >= 0 && py < 160) {
                video[py * 240 + px] = color;
            }
        }
    }
}

int main() {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;
    int estado = 0;
    while (1) {
        while (REG_VCOUNT >= 160);
        while (REG_VCOUNT < 160);
        if (estado == 0) {
            rect(0, 0, 240, 160, RGB5(18, 26, 16));
            rect(100, 60, 40, 40, RGB5(31, 31, 0));
            estado = 1;
        }
    }
    return 0;
}
