#include <gba.h>
#include <string.h>

#define SAVE_MEM ((volatile unsigned char*)0x0E000000)

int px = 120;
int py = 100;
int starter = 0; // 0 Brotin, 1 Flamar, 2 Nebula
int currentMap = 0; // 0 pueblo, 1 casa
int camX = 0;
int camY = 0;

// Tiles dedicados: puerta y valla ya no comparten tile con pared
#define T_GRASS 0
#define T_PATH 1
#define T_ROOF 2
#define T_WALL 3
#define T_TREE 4
#define T_WATER 5
#define T_FLOWER 6
#define T_WOOD 7
#define T_DOOR 8
#define T_FENCE 9

// Tablas separadas, como pide Dola
const unsigned char walkable[10] = {1,1,0,0,0,0,1,1,1,0};
const unsigned char isDoorTile[10] = {0,0,0,0,0,0,0,0,1,0};

unsigned char townMap[32*32];
unsigned char houseMap[32*32];
OBJATTR shadowOAM[128];

void fillTile(int tile, u16 pat) {
    u16 *p = (u16*)0x6000000 + tile*16;
    for(int i=0;i<16;i++) p[i]=pat;
}

void buildTiles() {
    BG_PALETTE[0] = RGB5(0,0,0);
    BG_PALETTE[1] = RGB5(12,22,9);
    BG_PALETTE[2] = RGB5(22,18,10);
    BG_PALETTE[3] = RGB5(24,6,6);
    BG_PALETTE[4] = RGB5(27,27,25);
    BG_PALETTE[5] = RGB5(6,16,6);
    BG_PALETTE[6] = RGB5(6,12,28);
    BG_PALETTE[7] = RGB5(28,24,6);
    BG_PALETTE[8] = RGB5(18,12,6);
    BG_PALETTE[9] = RGB5(20,20,20); // valla gris

    fillTile(T_GRASS, 0x1111);
    fillTile(T_PATH, 0x2222);
    fillTile(T_ROOF, 0x3333);
    fillTile(T_WALL, 0x4444);
    fillTile(T_TREE, 0x5555);
    fillTile(T_WATER, 0x6666);
    fillTile(T_FLOWER, 0x1717);
    fillTile(T_WOOD, 0x8888);
    fillTile(T_DOOR, 0x2424); // puerta marron con detalle
    fillTile(T_FENCE, 0x9999);
}

void buildTown() {
    int x,y;
    for(y=0;y<32;y++) for(x=0;x<32;x++) townMap[y*32+x]=T_GRASS;
    for(x=0;x<32;x++) townMap[16*32+x]=T_PATH;
    for(y=0;y<32;y++) townMap[y*32+16]=T_PATH;
    // valla alrededor del pueblo, NO caminable
    for(x=0;x<32;x++) { townMap[0*32+x]=T_FENCE; townMap[31*32+x]=T_FENCE; }
    for(y=0;y<32;y++) { townMap[y*32+0]=T_FENCE; townMap[y*32+31]=T_FENCE; }
    // abrir entrada en la valla abajo, en el camino
    townMap[31*32+16]=T_PATH;
    // casa
    for(y=8;y<=9;y++) for(x=10;x<=13;x++) townMap[y*32+x]=T_ROOF;
    for(x=10;x<=13;x++) townMap[10*32+x]=T_WALL;
    for(x=10;x<=13;x++) {
        if(x==11||x==12) townMap[11*32+x]=T_DOOR;
        else townMap[11*32+x]=T_WALL;
    }
    townMap[4*32+4]=T_TREE;
    townMap[4*32+27]=T_TREE;
    townMap[27*32+4]=T_TREE;
    townMap[27*32+27]=T_TREE;
    townMap[6*32+20]=T_TREE;
    townMap[20*32+6]=T_TREE;
    for(y=20;y<=24;y++) for(x=22;x<=27;x++) townMap[y*32+x]=T_WATER;
    townMap[15*32+3]=T_FLOWER;
    townMap[12*32+18]=T_FLOWER;
    townMap[10*32+24]=T_FLOWER;
}

void buildHouse() {
    int x,y;
    for(y=0;y<32;y++) for(x=0;x<32;x++) houseMap[y*32+x]=T_WOOD;
    for(x=0;x<32;x++) { houseMap[0*32+x]=T_WALL; houseMap[31*32+x]=T_WALL; }
    for(y=0;y<32;y++) { houseMap[y*32+0]=T_WALL; houseMap[y*32+31]=T_WALL; }
    houseMap[31*32+15]=T_DOOR;
    houseMap[31*32+16]=T_DOOR;
    for(y=5;y<=6;y++) for(x=5;x<=7;x++) houseMap[y*32+x]=T_ROOF;
    for(y=10;y<=11;y++) for(x=20;x<=21;x++) houseMap[y*32+x]=T_TREE;
}

void buildMap(int m) {
    u16 *mapMem = (u16*)0x600F800;
    int i;
    if(m==0) { buildTown(); for(i=0;i<1024;i++) mapMem[i]=townMap[i]; }
    else { buildHouse(); for(i=0;i<1024;i++) mapMem[i]=houseMap[i]; }
}

int tileAt(int tx, int ty) {
    if(tx<0||tx>=32||ty<0||ty>=32) return T_WALL;
    if(currentMap==0) return townMap[ty*32+tx];
    return houseMap[ty*32+tx];
}

int canWalk(int tx, int ty) {
    int t = tileAt(tx,ty);
    return walkable[t];
}

void buildPlayerSprite() {
    u16 *spr = (u16*)0x6010000;
    for(int i=0;i<64;i++) spr[i]=0x1111;
    spr[10]=0x2222; spr[11]=0x2222;
    OBJ_PALETTE[0]=RGB5(0,0,0);
    if(starter==0) OBJ_PALETTE[1]=RGB5(10,22,10);
    if(starter==1) OBJ_PALETTE[1]=RGB5(28,14,4);
    if(starter==2) OBJ_PALETTE[1]=RGB5(6,12,28);
    OBJ_PALETTE[2]=RGB5(0,0,0);
}

int hasSave(){ return SAVE_MEM[3]==0xAA; }
void saveGame(){
    SAVE_MEM[0]=(unsigned char)starter;
    SAVE_MEM[1]=(unsigned char)px;
    SAVE_MEM[2]=(unsigned char)py;
    SAVE_MEM[3]=0xAA;
    SAVE_MEM[4]=(unsigned char)currentMap;
}
void loadGame(){
    starter=SAVE_MEM[0]; px=SAVE_MEM[1]; py=SAVE_MEM[2]; currentMap=SAVE_MEM[4];
    if(starter>2) starter=0;
    if(px<0||px>240) px=120;
    if(py<0||py>240) py=100;
    if(currentMap>1) currentMap=0;
}

void selectStarter() {
    starter=0;
    buildPlayerSprite();
    buildMap(0);
    px=120; py=100;
    while(1) {
        VBlankIntrWait();
        REG_BG0HOFS=0; REG_BG0VOFS=0;
        shadowOAM[0].attr0=(py & 0xFF);
        shadowOAM[0].attr1=(px & 0x1FF) | (1<<14);
        shadowOAM[0].attr2=0;
        for(int i=1;i<128;i++) shadowOAM[i].attr0=0x0200;
        memcpy(OAM, shadowOAM, sizeof(shadowOAM));
        if(!(REG_KEYINPUT & KEY_LEFT)) { starter--; if(starter<0) starter=2; buildPlayerSprite(); for(int d=0;d<12;d++) VBlankIntrWait(); }
        if(!(REG_KEYINPUT & KEY_RIGHT)) { starter++; if(starter>2) starter=0; buildPlayerSprite(); for(int d=0;d<12;d++) VBlankIntrWait(); }
        if(!(REG_KEYINPUT & KEY_A)) break;
    }
}

int main() {
    REG_DISPCNT = MODE_0 | BG0_ENABLE | OBJ_ENABLE | OBJ_1D_MAP;
    REG_BG0CNT = BG_MAP_BASE(31) | BG_TILE_BASE(0) | BG_SIZE_0;
    buildTiles();
    for(int i=0;i<128;i++) shadowOAM[i].attr0=0x0200;

    if(hasSave()) { loadGame(); buildPlayerSprite(); buildMap(currentMap); }
    else { selectStarter(); currentMap=0; px=120; py=100; buildPlayerSprite(); buildMap(0); saveGame(); }

    int oldStart=0, oldA=0;
    while(1) {
        VBlankIntrWait();
        // Movimiento por ejes separados: primero X, luego Y
        int dx=0, dy=0;
        if(!(REG_KEYINPUT & KEY_LEFT)) dx=-1;
        if(!(REG_KEYINPUT & KEY_RIGHT)) dx=1;
        if(!(REG_KEYINPUT & KEY_UP)) dy=-1;
        if(!(REG_KEYINPUT & KEY_DOWN)) dy=1;

        int tryX = px + dx;
        int tx1=(tryX+2)/8, ty1=(py+15)/8;
        int tx2=(tryX+13)/8, ty2=(py+15)/8;
        if(canWalk(tx1,ty1) && canWalk(tx2,ty2)) px=tryX;

        int tryY = py + dy;
        int tx3=(px+2)/8, ty3=(tryY+15)/8;
        int tx4=(px+13)/8, ty4=(tryY+15)/8;
        if(canWalk(tx3,ty3) && canWalk(tx4,ty4)) py=tryY;

        if(px<0) px=0; if(px>240) px=240;
        if(py<0) py=0; if(py>240) py=240;

        // Puerta solo si el tile es puerta, no por px>=224
        int footTx=(px+8)/8, footTy=(py+15)/8;
        int pressedA = !(REG_KEYINPUT & KEY_A);
        if(pressedA && !oldA && isDoorTile[tileAt(footTx,footTy)]) {
            if(currentMap==0) { currentMap=1; px=15*8; py=28*8; buildMap(1); }
            else { currentMap=0; px=11*8; py=12*8; buildMap(0); }
        }
        oldA=pressedA;

        int pressedStart = !(REG_KEYINPUT & KEY_START);
        if(pressedStart && !oldStart) {
            saveGame();
            BG_PALETTE[0]=RGB5(31,31,31);
            for(int d=0;d<10;d++) VBlankIntrWait();
            BG_PALETTE[0]=RGB5(0,0,0);
        }
        oldStart=pressedStart;

        camX=px-112; if(camX<0) camX=0; if(camX>16) camX=16;
        camY=py-72; if(camY<0) camY=0; if(camY>96) camY=96;
        REG_BG0HOFS=camX; REG_BG0VOFS=camY;

        int sx=px-camX, sy=py-camY;
        shadowOAM[0].attr0=(sy & 0xFF);
        shadowOAM[0].attr1=(sx & 0x1FF) | (1<<14);
        shadowOAM[0].attr2=0;
        for(int i=1;i<128;i++) shadowOAM[i].attr0=0x0200;
        // Copiar sombra a OAM en VBlank, sin parpadeo
        memcpy(OAM, shadowOAM, sizeof(shadowOAM));
    }
    return 0;
}
