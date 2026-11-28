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
    int x = 100;
    int y = 60;
    while (1) {
        while (REG_VCOUNT >= 160);
        while (REG_VCOUNT < 160);

        if (!(REG_KEYINPUT & KEY_LEFT)) x--;
        if (!(REG_KEYINPUT & KEY_RIGHT)) x++;
        if (!(REG_KEYINPUT & KEY_UP)) y--;
        if (!(REG_KEYINPUT & KEY_DOWN)) y++;

        if (x < 0) x = 0;
        if (x > 220) x = 220;
        if (y < 0) y = 0;
        if (y > 140) y = 140;

        rect(0, 0, 240, 160, RGB5(18, 26, 16));
        rect(x, y, 20, 20, RGB5(31, 31, 0));
    }
    return 0;
}
