#include <gba.h>

int px = 100;
int py = 100;
int starter = 0;
int selectCursor = 0;
int pauseSel = 0;
int frameAnim = 0;
int npcX = 60;
int npcY = 80;

#define SRAM ((volatile unsigned char*)0x0E000000)

void rect(int x, int y, int w, int h, u16 color) {
    u16 *video = (u16*)VRAM;
    for (int yy = 0; yy < h; yy++) {
        for (int xx = 0; xx < w; xx++) {
            int pxx = x + xx;
            int pyy = y + yy;
            if (pxx >= 0 && pxx < 240 && pyy >= 0 && pyy < 160) {
                video[pyy * 240 + pxx] = color;
            }
        }
    }
}

const u8 font[26][5] = {
    {2,5,7,5,5}, {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7}, {7,1,1,1,6},
    {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5}, {5,7,6,5,5}, {2,5,5,5,2},
    {6,5,6,4,4}, {2,5,5,6,3}, {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2},
    {5,5,5,5,7}, {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2}, {7,1,2,4,7}
};

void drawChar(int x, int y, char c, u16 color, int scale) {
    if (c >= 'a' && c <= 'z') c -= 32;
    if (c < 'A' || c > 'Z') return;
    int idx = c - 'A';
    for (int row = 0; row < 5; row++) {
        u8 bits = font[idx][row];
        for (int col = 0; col < 3; col++) {
            if (bits & (1 << (2 - col))) {
                rect(x + col * scale, y + row * scale, scale, scale, color);
            }
        }
    }
}

void drawText(int x, int y, const char *s, u16 color, int scale) {
    int cx = x;
    for (int i = 0; s[i] != 0; i++) {
        char c = s[i];
        if (c == ' ') { cx += 4 * scale; continue; }
        drawChar(cx, y, c, color, scale);
        cx += 4 * scale;
    }
}

u16 bgColor(int x, int y) {
    if (x >= 15 && x < 85 && y >= 10 && y < 24) return RGB5(31, 5, 5);
    if (x >= 45 && x < 55 && y >= 40 && y < 60) return RGB5(10, 5, 0);
    if (x >= 25 && x < 35 && y >= 30 && y < 40) return RGB5(31, 31, 31);
    if (x >= 60 && x < 70 && y >= 30 && y < 40) return RGB5(31, 31, 31);
    if (x >= 20 && x < 80 && y >= 20 && y < 60) return RGB5(25, 18, 10);
    if (x >= 187 && x < 193 && y >= 38 && y < 46) return RGB5(15, 8, 2);
    if (x >= 180 && x < 200 && y >= 20 && y < 40) return RGB5(5, 20, 5);
    if (x >= 187 && x < 193 && y >= 118 && y < 126) return RGB5(15, 8, 2);
    if (x >= 180 && x < 200 && y >= 100 && y < 120) return RGB5(5, 20, 5);
    if (x >= 37 && x < 43 && y >= 128 && y < 136) return RGB5(15, 8, 2);
    if (x >= 30 && x < 50 && y >= 110 && y < 130) return RGB5(5, 20, 5);
    if (x >= 170 && x < 210 && y >= 110 && y < 140) return RGB5(10, 15, 31);
    if (x >= 110 && x < 130) return RGB5(22, 15, 5);
    if (x >= 50 && x < 53 && y >= 78 && y < 81) return RGB5(31, 5, 5);
    if (x >= 160 && x < 163 && y >= 78 && y < 81) return RGB5(31, 25, 5);
    return RGB5(18, 26, 16);
}

void drawBackground() {
    u16 *video = (u16*)VRAM;
    for (int y = 0; y < 160; y++) {
        for (int x = 0; x < 240; x++) {
            video[y * 240 + x] = bgColor(x, y);
        }
    }
}

u16 spriteColor(char c) {
    switch (c) {
        case 'H': return RGB5(12, 8, 2);
        case 'S': return RGB5(31, 20, 12);
        case 'E': return RGB5(0, 0, 0);
        case 'T': return RGB5(5, 10, 31);
        case 'P': return RGB5(5, 5, 15);
        case 'F': return RGB5(15, 8, 2);
        case 'G': return RGB5(5, 20, 5);
        case 'L': return RGB5(15, 25, 10);
        case 'B': return RGB5(10, 25, 10);
        case 'R': return RGB5(31, 5, 5);
        case 'Y': return RGB5(31, 25, 5);
        case 'O': return RGB5(31, 12, 2);
        case 'W': return RGB5(31, 31, 31);
        case 'C': return RGB5(15, 25, 31);
        case 'N': return RGB5(5, 15, 31);
        case 'D': return RGB5(31, 5, 5);
        default: return RGB5(31, 31, 31);
    }
}

const char *player0[16] = {
    ".....HHHHHH.....",
    "...HHHHHHHHHH...",
    "...HSSSSSSSS H..",
    "...HSESSSSESH...",
    "....SSSSSSSS....",
    ".....SSSSSS.....",
    "...TTTTTTTTTT...",
    "..TTTTTTTTTTTT..",
    "..TTSTTTTTSTT...",
    "...TTTTTTTTTT...",
    "...PPPPPPPPPP...",
    "...PPPPPPPPPP...",
    "....PPPPPP......",
    "....PP..PP......",
    "...FFF....FFF...",
    "...FFF....FFF..."
};
const char *player1[16] = {
    ".....HHHHHH.....",
    "...HHHHHHHHHH...",
    "...HSSSSSSSS H..",
    "...HSESSSSESH...",
    "....SSSSSSSS....",
    ".....SSSSSS.....",
    "...TTTTTTTTTT...",
    "..TTTTTTTTTTTT..",
    "..TTSTTTTTSTT...",
    "...TTTTTTTTTT...",
    "...PPPPPPPPPP...",
    "...PPPPPPPPPP...",
    "...PP....PP.....",
    "...PP....PP.....",
    "..FFF......FFF..",
    "..FFF......FFF.."
};
const char *brotin[16] = {
    ".....GGGGG......",
    "....GGGGGGG.....",
    "...GGGGGGGGG....",
    "....GGGGGGG.....",
    "....BBBBBBB.....",
    "...BBBBBBBBB....",
    "..BBEBBBBBEBB...",
    "..BBBBBBBBBBB...",
    "...BBBBBBBBB....",
    "....BBBBBBB.....",
    ".....BBBBB......",
    "....BB...BB.....",
    "....BB...BB.....",
    "...GGG...GGG....",
    "................",
    "................"
};
const char *flamar[16] = {
    ".....RRRR.......",
    "...RRYYYYRR.....",
    "..RYYYYYYYR.....",
    "..RYYRRRYYR.....",
    "...OOOOOOO......",
    "..OOOOOOOOO.....",
    ".OOEOOOOOEOO....",
    ".OOOOOOOOOOO....",
    "..OOOOOOOOO.....",
    "...OOOOOOO......",
    "....OOOOO.......",
    "...OO...OO......",
    "...OO...OO......",
    "..RRR...RRR.....",
    "................",
    "................"
};
const char *nebula[16] = {
    "....NNNN........",
    "..NNNNNNNN......",
    ".NNNNNNNNNN.....",
    ".NNWWWWWWNN.....",
    ".NWWNNNNWWN.....",
    "..NNNNNNNN......",
    "...NNNNNN.......",
    "..NNNNNNNN......",
    ".NNENNNNNENN....",
    ".NNNNNNNNNN.....",
    "..NNNNNNNN......",
    "...NNNNNN.......",
    "..NN....NN......",
    "..NN....NN......",
    ".CCC....CCC.....",
    "................"
};

void drawSprite16(int x, int y, const char **spr) {
    u16 *video = (u16*)VRAM;
    for (int yy = 0; yy < 16; yy++) {
        for (int xx = 0; xx < 16; xx++) {
            char c = spr[yy][xx];
            if (c == 0 || c == '.' || c == ' ') continue;
            int pxx = x + xx;
            int pyy = y + yy;
            if (pxx >= 0 && pxx < 240 && pyy >= 0 && pyy < 160) {
                video[pyy * 240 + pxx] = spriteColor(c);
            }
        }
    }
}

void drawPlayer(int x, int y) {
    if (frameAnim == 0) drawSprite16(x, y, player0);
    else drawSprite16(x, y, player1);
}

void drawNPC(int x, int y) {
    u16 *video = (u16*)VRAM;
    for (int yy = 0; yy < 16; yy++) {
        for (int xx = 0; xx < 16; xx++) {
            char c = player0[yy][xx];
            if (c == 0 || c == '.' || c == ' ') continue;
            u16 col = spriteColor(c);
            if (c == 'T') col = RGB5(31, 5, 5);
            int pxx = x + xx;
            int pyy = y + yy;
            if (pxx >= 0 && pxx < 240 && pyy >= 0 && pyy < 160) {
                video[pyy * 240 + pxx] = col;
            }
        }
    }
}

void erasePlayer(int x, int y) {
    u16 *video = (u16*)VRAM;
    for (int yy = 0; yy < 16; yy++) {
        for (int xx = 0; xx < 16; xx++) {
            int pxx = x + xx;
            int pyy = y + yy;
            if (pxx >= 0 && pxx < 240 && pyy >= 0 && pyy < 160) {
                video[pyy * 240 + pxx] = bgColor(pxx, pyy);
            }
        }
    }
}

int choca(int x, int y) {
    if (x + 16 > 20 && x < 80 && y + 16 > 20 && y < 60) return 1;
    if (x + 16 > npcX && x < npcX + 16 && y + 16 > npcY && y < npcY + 16) return 1;
    if (x + 16 > 180 && x < 200 && y + 16 > 20 && y < 40) return 1;
    if (x + 16 > 180 && x < 200 && y + 16 > 100 && y < 120) return 1;
    if (x + 16 > 30 && x < 50 && y + 16 > 110 && y < 130) return 1;
    if (x + 16 > 170 && x < 210 && y + 16 > 110 && y < 140) return 1;
    return 0;
}

int hasSave() { return SRAM[3] == 0xAA; }
void saveGame() { SRAM[0] = starter; SRAM[1] = px; SRAM[2] = py; SRAM[3] = 0xAA; }
void loadGame() { starter = SRAM[0]; px = SRAM[1]; py = SRAM[2]; if (px > 200) px = 100; if (py > 140) py = 100; }

void drawTitle() {
    u16 *video = (u16*)VRAM;
    for (int y = 0; y < 160; y++) for (int x = 0; x < 240; x++) video[y * 240 + x] = RGB5(5, 5, 15);
    rect(110, 30, 20, 35, RGB5(15, 25, 31));
    rect(100, 40, 40, 15, RGB5(15, 25, 31));
    drawText(40, 85, "CRONICAS DE", RGB5(31, 31, 31), 2);
    drawText(60, 105, "LUMINA", RGB5(31, 25, 5), 3);
    drawText(65, 140, "PULSA A", RGB5(31, 31, 31), 1);
    drawText(35, 152, "SELECT CARGAR", RGB5(15, 25, 31), 1);
}

void drawSelect() {
    u16 *video = (u16*)VRAM;
    for (int y = 0; y < 160; y++) for (int x = 0; x < 240; x++) video[y * 240 + x] = RGB5(5, 5, 15);
    drawText(20, 15, "ELIGE TU COMPANERO", RGB5(31, 31, 31), 2);
    drawSprite16(30, 55, brotin);
    drawSprite16(100, 55, flamar);
    drawSprite16(170, 55, nebula);
    drawText(30, 85, "BROTIN", RGB5(15, 25, 10), 1);
    drawText(100, 85, "FLAMAR", RGB5(31, 12, 2), 1);
    drawText(170, 85, "NEBULA", RGB5(15, 25, 31), 1);
    int cx = 30 + selectCursor * 70;
    rect(cx + 5, 45, 6, 6, RGB5(31, 25, 5));
    drawText(50, 110, "IZQ DER PARA ELEGIR", RGB5(31, 31, 31), 1);
    drawText(70, 125, "A PARA CONFIRMAR", RGB5(31, 31, 31), 1);
    if (selectCursor == 0) drawText(30, 140, "PLANTA", RGB5(15, 25, 10), 1);
    if (selectCursor == 1) drawText(30, 140, "FUEGO", RGB5(31, 12, 2), 1);
    if (selectCursor == 2) drawText(30, 140, "AGUA", RGB5(15, 25, 31), 1);
}

void drawDialog() {
    rect(10, 110, 220, 40, RGB5(0, 0, 0));
    rect(12, 112, 216, 36, RGB5(31, 31, 31));
    drawText(20, 118, "BIENVENIDO A LUMINA", RGB5(0, 0, 0), 1);
    drawText(20, 130, "TU AVENTURA EMPIEZA", RGB5(0, 0, 0), 1);
    drawText(20, 140, "PULSA A", RGB5(0, 0, 0), 1);
}

void drawPause() {
    rect(40, 30, 160, 100, RGB5(5, 5, 15));
    rect(40, 30, 160, 2, RGB5(31, 31, 31));
    rect(40, 128, 160, 2, RGB5(31, 31, 31));
    drawText(80, 40, "PAUSA", RGB5(31, 31, 31), 2);
    drawText(60, 70, "CONTINUAR", RGB5(31, 31, 31), 1);
    drawText(60, 90, "GUARDAR", RGB5(31, 31, 31), 1);
    drawText(60, 110, "TITULO", RGB5(31, 31, 31), 1);
    int yy = 70 + pauseSel * 20;
    drawText(48, yy, ">", RGB5(31, 25, 5), 1);
}

int main() {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;
    int state = 0;
    int needDraw = 1;
    int prevKeys = 0xFFFF;
    px = 100; py = 100;
    while (1) {
        while (REG_VCOUNT >= 160);
        while (REG_VCOUNT < 160);
        u16 keys = REG_KEYINPUT;
        int aPressed = ((keys & KEY_A) == 0) && ((prevKeys & KEY_A) != 0);
        int startPressed = ((keys & KEY_START) == 0) && ((prevKeys & KEY_START) != 0);
        int selectPressed = ((keys & KEY_SELECT) == 0) && ((prevKeys & KEY_SELECT) != 0);
        int upPressed = ((keys & KEY_UP) == 0) && ((prevKeys & KEY_UP) != 0);
        int downPressed = ((keys & KEY_DOWN) == 0) && ((prevKeys & KEY_DOWN) != 0);
        int leftPressed = ((keys & KEY_LEFT) == 0) && ((prevKeys & KEY_LEFT) != 0);
        int rightPressed = ((keys & KEY_RIGHT) == 0) && ((prevKeys & KEY_RIGHT) != 0);

        if (state == 0) {
            if (needDraw) { drawTitle(); needDraw = 0; }
            if (aPressed) { state = 1; needDraw = 1; selectCursor = 0; }
            if (selectPressed && hasSave()) { loadGame(); state = 2; needDraw = 1; }
        } else if (state == 1) {
            if (needDraw) { drawSelect(); needDraw = 0; }
            if (leftPressed) { selectCursor = (selectCursor + 2) % 3; drawSelect(); }
            if (rightPressed) { selectCursor = (selectCursor + 1) % 3; drawSelect(); }
            if (aPressed) { starter = selectCursor; px = 100; py = 100; state = 2; needDraw = 1; }
        } else if (state == 2) {
            if (needDraw) { drawBackground(); drawNPC(npcX, npcY); drawPlayer(px, py); needDraw = 0; }
            int nx = px;
            int ny = py;
            if (!(keys & KEY_LEFT)) nx -= 2;
            if (!(keys & KEY_RIGHT)) nx += 2;
            if (!(keys & KEY_UP)) ny -= 2;
            if (!(keys & KEY_DOWN)) ny += 2;
            if (nx < 0) nx = 0;
            if (nx > 224) nx = 224;
            if (ny < 0) ny = 0;
            if (ny > 144) ny = 144;
            if ((nx != px || ny != py) && !choca(nx, ny)) {
                erasePlayer(px, py);
                px = nx; py = ny;
                frameAnim = 1 - frameAnim;
                drawPlayer(px, py);
            }
            if (aPressed) {
                int dx = px - npcX; if (dx < 0) dx = -dx;
                int dy = py - npcY; if (dy < 0) dy = -dy;
                if (dx < 25 && dy < 25) { state = 3; needDraw = 1; }
            }
            if (startPressed) { state = 4; needDraw = 1; pauseSel = 0; }
        } else if (state == 3) {
            if (needDraw) { drawDialog(); needDraw = 0; }
            if (aPressed) { state = 2; needDraw = 1; }
        } else if (state == 4) {
            if (needDraw) { drawPause(); needDraw = 0; }
            if (upPressed) { pauseSel = (pauseSel + 2) % 3; drawPause(); }
            if (downPressed) { pauseSel = (pauseSel + 1) % 3; drawPause(); }
            if (aPressed) {
                if (pauseSel == 0) { state = 2; needDraw = 1; }
                else if (pauseSel == 1) { saveGame(); drawText(70, 115, "GUARDADO", RGB5(31, 25, 5), 1); for (int i = 0; i < 40; i++) { while (REG_VCOUNT >= 160); while (REG_VCOUNT < 160); } state = 2; needDraw = 1; }
                else if (pauseSel == 2) { state = 0; needDraw = 1; }
            }
            if (startPressed) { state = 2; needDraw = 1; }
        }
        prevKeys = keys;
    }
    return 0;
}
