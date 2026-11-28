#include <gba.h>

#define SRAM ((volatile u8*)0x0E000000)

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

const u8 font[26][5] = {
    {2,5,7,5,5}, {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6},
    {7,4,6,4,7}, {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5},
    {7,2,2,2,7}, {1,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7},
    {5,7,7,5,5}, {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4},
    {2,5,5,2,1}, {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2},
    {5,5,5,5,7}, {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5},
    {5,5,2,2,2}, {7,1,2,4,7}
};

void drawChar(int x, int y, char c, u16 color) {
    if (c < 'A' || c > 'Z') return;
    int idx = c - 'A';
    for (int r = 0; r < 5; r++) {
        for (int col = 0; col < 3; col++) {
            if ((font[idx][r] >> (2 - col)) & 1) {
                rect(x + col * 2, y + r * 2, 2, 2, color);
            }
        }
    }
}

void drawText(int x, int y, const char *s, u16 color) {
    int cx = x;
    while (*s) {
        if (*s >= 'A' && *s <= 'Z') drawChar(cx, y, *s, color);
        cx += 8;
        s++;
    }
}

int saveExists() {
    if (SRAM[0] != 0x4C) return 0;
    if (SRAM[1] != 0x55) return 0;
    if (SRAM[4] != (SRAM[2] ^ SRAM[3] ^ 0x55)) return 0;
    return 1;
}

void saveGame(int x, int y) {
    SRAM[0] = 0x4C;
    SRAM[1] = 0x55;
    SRAM[2] = x;
    SRAM[3] = y;
    SRAM[4] = x ^ y ^ 0x55;
}

void loadGame(int *x, int *y) {
    *x = SRAM[2];
    *y = SRAM[3];
}

int choca(int x, int y) {
    if (x + 14 > 20 && x < 80 && y + 14 > 20 && y < 60) return 1;
    if (x + 14 > 180 && x < 200 && y + 14 > 20 && y < 40) return 1;
    if (x + 14 > 180 && x < 200 && y + 14 > 100 && y < 120) return 1;
    if (x + 14 > 30 && x < 50 && y + 14 > 110 && y < 130) return 1;
    return 0;
}

int main() {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;
    int estado = 0;
    int seleccion = 0;
    int px = 100;
    int py = 100;
    int mensaje = 0;
    u16 prevKeys = 0xFFFF;

    while (1) {
        while (REG_VCOUNT >= 160);
        while (REG_VCOUNT < 160);

        u16 keys = REG_KEYINPUT;
        int pressedA = (prevKeys & KEY_A) && !(keys & KEY_A);
        int pressedStart = (prevKeys & KEY_START) && !(keys & KEY_START);
        int pressedUp = (prevKeys & KEY_UP) && !(keys & KEY_UP);
        int pressedDown = (prevKeys & KEY_DOWN) && !(keys & KEY_DOWN);
        prevKeys = keys;

        if (estado == 0) {
            rect(0, 0, 240, 160, RGB5(5, 5, 18));
            drawText(30, 20, "CRONICAS", RGB5(31, 31, 0));
            drawText(50, 35, "DE LUMINA", RGB5(31, 31, 31));
            if (seleccion == 0) rect(30, 70, 6, 6, RGB5(31, 31, 0));
            else rect(30, 90, 6, 6, RGB5(31, 31, 0));
            drawText(45, 70, "NUEVO JUEGO", RGB5(31, 31, 31));
            if (saveExists()) drawText(45, 90, "CONTINUAR", RGB5(31, 31, 31));
            else drawText(45, 90, "CONTINUAR", RGB5(10, 10, 10));
            drawText(20, 125, "A ELEGIR FLECHAS MOVER", RGB5(15, 15, 15));

            if (pressedUp || pressedDown) seleccion = 1 - seleccion;
            if (pressedA) {
                if (seleccion == 0) { px = 100; py = 100; estado = 1; }
                else if (saveExists()) { loadGame(&px, &py); estado = 1; }
            }
        } else if (estado == 1) {
            int nx = px;
            int ny = py;
            if (!(keys & KEY_LEFT)) nx -= 2;
            if (!(keys & KEY_RIGHT)) nx += 2;
            if (!(keys & KEY_UP)) ny -= 2;
            if (!(keys & KEY_DOWN)) ny += 2;
            if (nx < 0) nx = 0;
            if (nx > 226) nx = 226;
            if (ny < 0) ny = 0;
            if (ny > 146) ny = 146;
            if (!choca(nx, ny)) { px = nx; py = ny; }

            rect(0, 0, 240, 160, RGB5(18, 26, 16));
            rect(110, 0, 20, 160, RGB5(22, 15, 5));
            rect(20, 20, 60, 40, RGB5(25, 18, 10));
            rect(15, 10, 70, 14, RGB5(31, 5, 5));
            rect(180, 20, 20, 20, RGB5(5, 20, 5));
            rect(180, 100, 20, 20, RGB5(5, 20, 5));
            rect(30, 110, 20, 20, RGB5(5, 20, 5));
            rect(px + 2, py, 10, 7, RGB5(31, 20, 10));
            rect(px + 4, py + 2, 2, 2, RGB5(0, 0, 0));
            rect(px + 8, py + 2, 2, 2, RGB5(0, 0, 0));
            rect(px + 1, py + 8, 12, 6, RGB5(5, 10, 31));
            drawText(5, 5, "LUMINA", RGB5(31, 31, 31));
            if (mensaje > 0) { drawText(80, 70, "GUARDADO", RGB5(31, 31, 0)); mensaje--; }
            if (pressedStart) { estado = 2; seleccion = 0; }
        } else if (estado == 2) {
            rect(0, 0, 240, 160, RGB5(5, 5, 18));
            drawText(70, 20, "PAUSA", RGB5(31, 31, 0));
            rect(40, 50 + seleccion * 20, 6, 6, RGB5(31, 31, 0));
            drawText(55, 50, "CONTINUAR", RGB5(31, 31, 31));
            drawText(55, 70, "GUARDAR", RGB5(31, 31, 31));
            drawText(55, 90, "TITULO", RGB5(31, 31, 31));
            if (pressedUp) { if (seleccion > 0) seleccion--; else seleccion = 2; }
            if (pressedDown) { if (seleccion < 2) seleccion++; else seleccion = 0; }
            if (pressedA) {
                if (seleccion == 0) estado = 1;
                else if (seleccion == 1) { saveGame(px, py); mensaje = 60; estado = 1; }
                else if (seleccion == 2) { estado = 0; seleccion = 0; }
            }
            if (pressedStart) estado = 1;
        }
    }
    return 0;
}
