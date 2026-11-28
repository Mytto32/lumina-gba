#include <gba.h>
int px=100; int py=80; int starter=0; int selectCursor=0; int pauseSel=0; int frameAnim=0; int currentMap=0;
#define SRAM ((volatile unsigned char*)0x0E000000)
int mapTiles[20][32];

// --- MODO 3: titulo, seleccion, dialogo, pausa ---
void rect(int x,int y,int w,int h,u16 color){ u16 *video=(u16*)VRAM; for(int yy=0;yy<h;yy++){ for(int xx=0;xx<w;xx++){ int pxx=x+xx; int pyy=y+yy; if(pxx>=0&&pxx<240&&pyy>=0&&pyy<160) video[pyy*240+pxx]=color; } } }
const u8 font[26][5]={{2,5,7,5,5},{6,5,6,5,6},{3,4,4,4,3},{6,5,5,5,6},{7,4,6,4,7},{7,4,6,4,4},{3,4,5,5,3},{5,5,7,5,5},{7,2,2,2,7},{7,1,1,1,6},{5,5,6,5,5},{4,4,4,4,7},{5,7,7,5,5},{5,7,6,5,5},{2,5,5,5,2},{6,5,6,4,4},{2,5,5,6,3},{6,5,6,5,5},{3,4,2,1,6},{7,2,2,2,2},{5,5,5,5,7},{5,5,5,5,2},{5,5,7,7,5},{5,5,2,5,5},{5,5,2,2,2},{7,1,2,4,7}};
void drawChar(int x,int y,char c,u16 color,int scale){ if(c>='a'&&c<='z') c-=32; if(c<'A'||c>'Z') return; int idx=c-'A'; for(int row=0;row<5;row++){ u8 bits=font[idx][row]; for(int col=0;col<3;col++){ if(bits&(1<<(2-col))) rect(x+col*scale,y+row*scale,scale,scale,color); } } }
void drawText(int x,int y,const char *s,u16 color,int scale){ int cx=x; for(int i=0;s[i]!=0;i++){ char c=s[i]; if(c==' '){ cx+=4*scale; continue; } drawChar(cx,y,c,color,scale); cx+=4*scale; } }
const char *p0[16]={".....HHHHHH.....","...HHHHHHHHHH...","...HSSSSSSSS H..","...HSESSSSESH...","....SSSSSSSS....",".....SSSSSS.....","...TTTTTTTTTT...","..TTTTTTTTTTTT..","..TTSTTTTTSTT...","...TTTTTTTTTT...","...PPPPPPPPPP...","...PPPPPPPPPP...","....PPPPPP......","....PP..PP......","...FFF....FFF...","...FFF....FFF..."};
const char *p1[16]={".....HHHHHH.....","...HHHHHHHHHH...","...HSSSSSSSS H..","...HSESSSSESH...","....SSSSSSSS....",".....SSSSSS.....","...TTTTTTTTTT...","..TTTTTTTTTTTT..","..TTSTTTTTSTT...","...TTTTTTTTTT...","...PPPPPPPPPP...","...PPPPPPPPPP...","...PP....PP.....","...PP....PP.....","..FFF......FFF..","..FFF......FFF.."};
const char *brot[16]={".....GGGGG......","....GGGGGGG.....","...GGGGGGGGG....","....GGGGGGG.....","....BBBBBBB.....","...BBBBBBBBB....","..BBEBBBBBEBB...","..BBBBBBBBBBB...","...BBBBBBBBB....","....BBBBBBB.....",".....BBBBB......","....BB...BB.....","....BB...BB.....","...GGG...GGG....","................","................"};
const char *flam[16]={".....RRRR.......","...RRYYYYRR.....","..RYYYYYYYR.....","..RYYRRRYYR.....","...OOOOOOO......","..OOOOOOOOO.....",".OOEOOOOOEOO....",".OOOOOOOOOOO....","..OOOOOOOOO.....","...OOOOOOO......","....OOOOO.......","...OO...OO......","...OO...OO......","..RRR...RRR.....","................","................"};
const char *neb[16]={"....NNNN........","..NNNNNNNN......",".NNNNNNNNNN.....",".NNWWWWWWNN.....",".NWWNNNNWWN.....","..NNNNNNNN......","...NNNNNN.......","..NNNNNNNN......",".NNENNNNNENN....",".NNNNNNNNNN.....","..NNNNNNNN......","...NNNNNN.......","..NN....NN......","..NN....NN......",".CCC....CCC.....","................"};
void drawSpritePix(int x,int y,const char **spr){ u16 *video=(u16*)VRAM; for(int yy=0;yy<16;yy++){ for(int xx=0;xx<16;xx++){ char c=spr[yy][xx]; if(c==0||c=='.'||c==' ') continue; u16 col=RGB5(31,31,31); if(c=='H') col=RGB5(12,8,2); if(c=='S') col=RGB5(31,20,12); if(c=='E') col=RGB5(0,0,0); if(c=='T') col=RGB5(5,10,31); if(c=='P') col=RGB5(5,5,15); if(c=='F') col=RGB5(15,8,2); if(c=='G') col=RGB5(5,20,5); if(c=='L') col=RGB5(15,25,10); if(c=='B') col=RGB5(10,25,10); if(c=='R') col=RGB5(31,5,5); if(c=='Y') col=RGB5(31,25,5); if(c=='O') col=RGB5(31,12,2); if(c=='W') col=RGB5(31,31,31); if(c=='C') col=RGB5(15,25,31); if(c=='N') col=RGB5(5,15,31); int pxx=x+xx; int pyy=y+yy; if(pxx>=0&&pxx<240&&pyy>=0&&pyy<160) video[pyy*240+pxx]=col; } } }
void drawTitle(){ u16 *video=(u16*)VRAM; for(int y=0;y<160;y++) for(int x=0;x<240;x++) video[y*240+x]=RGB5(5,5,15); rect(110,30,20,35,RGB5(15,25,31)); rect(100,40,40,15,RGB5(15,25,31)); drawText(40,85,"CRONICAS DE",RGB5(31,31,31),2); drawText(60,105,"LUMINA",RGB5(31,25,5),3); drawText(65,140,"PULSA A",RGB5(31,31,31),1); drawText(35,152,"SELECT CARGAR",RGB5(15,25,31),1); }
void drawSelect(){ u16 *video=(u16*)VRAM; for(int y=0;y<160;y++) for(int x=0;x<240;x++) video[y*240+x]=RGB5(5,5,15); drawText(20,15,"ELIGE TU COMPANERO",RGB5(31,31,31),2); drawSpritePix(30,55,brot); drawSpritePix(100,55,flam); drawSpritePix(170,55,neb); drawText(30,85,"BROTIN",RGB5(15,25,10),1); drawText(100,85,"FLAMAR",RGB5(31,12,2),1); drawText(170,85,"NEBULA",RGB5(15,25,31),1); int cx=30+selectCursor*70; rect(cx+5,45,6,6,RGB5(31,25,5)); drawText(50,110,"IZQ DER PARA ELEGIR",RGB5(31,31,31),1); drawText(70,125,"A PARA CONFIRMAR",RGB5(31,31,31),1); }
void drawDialog(){ rect(10,110,220,40,RGB5(0,0,0)); rect(12,112,216,36,RGB5(31,31,31)); if(currentMap==0){ drawText(20,118,"BIENVENIDO A LUMINA",RGB5(0,0,0),1); drawText(20,130,"TU AVENTURA EMPIEZA",RGB5(0,0,0),1); } if(currentMap==1){ drawText(20,118,"MAMA: DESCANSA HIJO",RGB5(0,0,0),1); drawText(20,130,"AFUERA TE ESPERA LUMINA",RGB5(0,0,0),1); } if(currentMap==2){ drawText(20,118,"UN BROTIN SALVAJE",RGB5(0,0,0),1); drawText(20,130,"PARECE AMIGABLE",RGB5(0,0,0),1); } drawText(20,140,"PULSA A",RGB5(0,0,0),1); }
void drawPause(){ rect(40,30,160,100,RGB5(5,5,15)); rect(40,30,160,2,RGB5(31,31,31)); rect(40,128,160,2,RGB5(31,31,31)); drawText(80,40,"PAUSA",RGB5(31,31,31),2); drawText(60,70,"CONTINUAR",RGB5(31,31,31),1); drawText(60,90,"GUARDAR",RGB5(31,31,31),1); drawText(60,110,"TITULO",RGB5(31,31,31),1); int yy=70+pauseSel*20; drawText(48,yy,">",RGB5(31,25,5),1); }

// --- MODO 0: tiles ---
int bgPal(int i){ switch(i){ case 0: return RGB5(0,0,0); case 1: return RGB5(18,26,16); case 2: return RGB5(16,24,14); case 3: return RGB5(22,15,5); case 4: return RGB5(10,15,31); case 5: return RGB5(31,5,5); case 6: return RGB5(25,18,10); case 7: return RGB5(5,20,5); case 8: return RGB5(15,8,2); case 9: return RGB5(10,5,0); case 10: return RGB5(31,31,31); case 11: return RGB5(31,25,5); case 12: return RGB5(31,5,5); case 13: return RGB5(22,15,8); case 14: return RGB5(18,12,6); case 15: return RGB5(10,20,10); } return 0; }
int objPal(int i){ switch(i){ case 0: return RGB5(0,0,0); case 1: return RGB5(31,20,12); case 2: return RGB5(12,8,2); case 3: return RGB5(5,10,31); case 4: return RGB5(5,5,15); case 5: return RGB5(15,8,2); case 6: return RGB5(0,0,0); case 7: return RGB5(31,5,5); case 8: return RGB5(10,25,10); case 9: return RGB5(15,25,10); case 10: return RGB5(31,12,2); case 11: return RGB5(31,25,5); case 12: return RGB5(5,15,31); case 13: return RGB5(15,25,31); case 14: return RGB5(31,31,31); case 15: return RGB5(31,15,20); } return 0; }
int charToPal(char c,int redShirt){ if(c=='S') return 1; if(c=='H') return 2; if(c=='T') return redShirt?7:3; if(c=='P') return 4; if(c=='F') return 5; if(c=='E') return 6; if(c=='G') return 8; if(c=='L') return 9; if(c=='B') return 8; if(c=='R') return 7; if(c=='Y') return 11; if(c=='O') return 10; if(c=='W') return 14; if(c=='C') return 13; if(c=='N') return 12; return 0; }
int bgTilePix(int tile,int x,int y){
 if(tile==0) return 0;
 if(tile==1){ if((x+y*3)%7==0) return 2; return 1; }
 if(tile==2){ if((x*2+y)%7==0) return 2; return 1; }
 if(tile==3){ if((x+y)%6==0) return 8; return 3; }
 if(tile==4){ if((y==2||y==5)&&x%3==0) return 10; return 4; }
 if(tile==5){ if(y==7) return 8; return 5; }
 if(tile==6){ if(y==7) return 8; return 6; }
 if(tile==7){ if((x+y)%5==0) return 8; return 7; }
 if(tile==8){ if(x==0||x==7||y==0) return 8; return 9; }
 if(tile==9){ if(x==0||x==7||y==0||y==7) return 6; return 10; }
 if(tile==10){ if(x>=3&&x<=4&&y>=3&&y<=4) return 11; if((x+y)%7==0) return 2; return 1; }
 if(tile==11){ if(x==0||x==7) return 0; return 8; }
 if(tile==12){ if(y==7) return 14; return 13; }
 if(tile==13){ if(y<3) return 10; return 5; }
 if(tile==14){ if(y<2) return 6; return 8; }
 if(tile==15){ if((x+y)%5==0) return 7; return 15; }
 return 0;
}
void buildBGTiles(){ u32 *tm=(u32*)0x06000000; for(int t=0;t<16;t++){ for(int y=0;y<8;y++){ u32 pack=0; for(int x=0;x<8;x++){ int p=bgTilePix(t,x,y); pack|=p<<(x*4); } tm[t*8+y]=pack; } } }
void buildSpriteTiles(const char **spr,int base,int redShirt){ u32 rows[4][8]; for(int i=0;i<4;i++) for(int j=0;j<8;j++) rows[i][j]=0; for(int y=0;y<16;y++){ for(int x=0;x<16;x++){ char c=spr[y][x]; int p=0; if(c!=0&&c!='.'&&c!=' ') p=charToPal(c,redShirt); int ti=(y/8)*2+(x/8); int r=y%8; int col=x%8; rows[ti][r]|=p<<(col*4); } } u32 *om=(u32*)0x06010000; for(int ti=0;ti<4;ti++){ for(int r=0;r<8;r++){ om[(base+ti)*8+r]=rows[ti][r]; } } }
void loadPalettes(){ u16 *bp=(u16*)0x05000000; u16 *op=(u16*)0x05000200; for(int i=0;i<16;i++){ bp[i]=bgPal(i); op[i]=objPal(i); } }
void buildMap(int map){
 for(int y=0;y<20;y++){ for(int x=0;x<32;x++){ if(x<30){ if((x+y)%2==0) mapTiles[y][x]=1; else mapTiles[y][x]=2; } else mapTiles[y][x]=0; } }
 if(map==0){
  for(int x=13;x<15;x++) for(int y=0;y<20;y++) mapTiles[y][x]=3;
  for(int x=2;x<10;x++){ mapTiles[2][x]=5; }
  for(int y=3;y<6;y++) for(int x=2;x<10;x++) mapTiles[y][x]=6;
  mapTiles[4][3]=9; mapTiles[4][7]=9; mapTiles[5][5]=8;
  mapTiles[3][22]=7; mapTiles[3][23]=7; mapTiles[4][22]=7; mapTiles[4][23]=7; mapTiles[5][22]=11;
  mapTiles[12][22]=7; mapTiles[12][23]=7; mapTiles[13][22]=7; mapTiles[13][23]=7; mapTiles[14][22]=11;
  mapTiles[13][4]=7; mapTiles[13][5]=7; mapTiles[14][4]=7; mapTiles[14][5]=7; mapTiles[15][4]=11;
  for(int y=13;y<17;y++) for(int x=20;x<26;x++) mapTiles[y][x]=4;
  mapTiles[8][5]=10; mapTiles[8][18]=10; mapTiles[15][10]=10;
 }
 if(map==1){
  for(int y=0;y<20;y++) for(int x=0;x<30;x++) mapTiles[y][x]=12;
  for(int x=0;x<30;x++){ mapTiles[0][x]=6; mapTiles[1][x]=6; }
  mapTiles[1][5]=9; mapTiles[1][20]=9;
  for(int y=3;y<5;y++) for(int x=2;x<4;x++) mapTiles[y][x]=13;
  for(int y=5;y<6;y++) for(int x=20;x<22;x++) mapTiles[y][x]=14;
  for(int y=10;y<12;y++) for(int x=12;x<15;x++) mapTiles[y][x]=5;
  mapTiles[19][14]=8; mapTiles[19][15]=8;
 }
 if(map==2){
  for(int y=0;y<20;y++) for(int x=0;x<30;x++) mapTiles[y][x]=15;
  for(int x=0;x<30;x++){ mapTiles[9][x]=3; mapTiles[10][x]=3; }
  int trees[6][2]={{3,3},{8,3},{22,3},{3,12},{22,12},{15,6}};
  for(int i=0;i<6;i++){ int tx=trees[i][0]; int ty=trees[i][1]; mapTiles[ty][tx]=7; mapTiles[ty][tx+1]=7; mapTiles[ty+1][tx]=7; mapTiles[ty+1][tx+1]=7; mapTiles[ty+2][tx]=11; }
  for(int y=13;y<16;y++) for(int x=12;x<16;x++) mapTiles[y][x]=4;
  mapTiles[5][10]=10; mapTiles[15][20]=10; mapTiles[5][25]=10;
 }
 u16 *mm=(u16*)0x0600F800; for(int y=0;y<20;y++){ for(int x=0;x<32;x++){ mm[y*32+x]=mapTiles[y][x]; } }
}
void setOAM(int idx,int x,int y,int tile){ volatile u16 *oam=(volatile u16*)0x07000000; oam[idx*4+0]=y&0xFF; oam[idx*4+1]=(x&0x1FF)|(1<<14); oam[idx*4+2]=tile&0x3FF; oam[idx*4+3]=0; }
void hideOAM(){ volatile u16 *oam=(volatile u16*)0x07000000; for(int i=0;i<128;i++){ oam[i*4+0]=0x0200; oam[i*4+1]=0; oam[i*4+2]=0; oam[i*4+3]=0; } }
void initMode0(){ loadPalettes(); buildBGTiles(); buildSpriteTiles(p0,0,0); buildSpriteTiles(p1,4,0); buildSpriteTiles(p0,8,1); buildSpriteTiles(brot,12,0); buildMap(currentMap); hideOAM(); REG_BG0CNT=BG_MAP_BASE(31)|BG_TILE_BASE(0)|BG_SIZE_0|BG_4BPP; REG_DISPCNT=MODE_0|BG0_ENABLE|OBJ_ENABLE|OBJ_1D_MAP; int npcX=60; int npcY=80; int npcTile=8; if(currentMap==1){ npcX=60; npcY=50; } if(currentMap==2){ npcX=120; npcY=70; npcTile=12; } setOAM(1,npcX,npcY,npcTile); setOAM(0,px,py,0); }
int getTileAt(int pxp,int pyp){ int tx=pxp/8; int ty=pyp/8; if(tx<0) tx=0; if(tx>29) tx=29; if(ty<0) ty=0; if(ty>19) ty=19; return mapTiles[ty][tx]; }
int isWalk(int tile){ if(tile==1||tile==2||tile==3||tile==10||tile==12||tile==15) return 1; return 0; }
int hasSave(){ return SRAM[3]==0xAA; }
void saveGame(){ SRAM[0]=starter; SRAM[1]=px; SRAM[2]=py; SRAM[3]=0xAA; SRAM[4]=currentMap; }
void loadGame(){ starter=SRAM[0]; px=SRAM[1]; py=SRAM[2]; currentMap=SRAM[4]; if(px>200) px=100; if(py>140) py=100; if(currentMap>2) currentMap=0; }
int main(){
 int state=0; int needDraw=1; int prevKeys=0xFFFF; px=100; py=80; currentMap=0;
 while(1){
  while(REG_VCOUNT>=160); while(REG_VCOUNT<160);
  u16 keys=REG_KEYINPUT;
  int aPressed=((keys&KEY_A)==0)&&((prevKeys&KEY_A)!=0);
  int startPressed=((keys&KEY_START)==0)&&((prevKeys&KEY_START)!=0);
  int selectPressed=((keys&KEY_SELECT)==0)&&((prevKeys&KEY_SELECT)!=0);
  int upPressed=((keys&KEY_UP)==0)&&((prevKeys&KEY_UP)!=0);
  int downPressed=((keys&KEY_DOWN)==0)&&((prevKeys&KEY_DOWN)!=0);
  int leftPressed=((keys&KEY_LEFT)==0)&&((prevKeys&KEY_LEFT)!=0);
  int rightPressed=((keys&KEY_RIGHT)==0)&&((prevKeys&KEY_RIGHT)!=0);
  if(state==0){ if(needDraw){ REG_DISPCNT=MODE_3|BG2_ENABLE; drawTitle(); needDraw=0; } if(aPressed){ state=1; needDraw=1; selectCursor=0; } if(selectPressed&&hasSave()){ loadGame(); state=2; needDraw=1; } }
  else if(state==1){ if(needDraw){ REG_DISPCNT=MODE_3|BG2_ENABLE; drawSelect(); needDraw=0; } if(leftPressed){ selectCursor=(selectCursor+2)%3; drawSelect(); } if(rightPressed){ selectCursor=(selectCursor+1)%3; drawSelect(); } if(aPressed){ starter=selectCursor; px=100; py=80; currentMap=0; state=2; needDraw=1; } }
  else if(state==2){
   if(needDraw){ initMode0(); needDraw=0; }
   int nx=px; int ny=py;
   if(!(keys&KEY_LEFT)) nx-=2; if(!(keys&KEY_RIGHT)) nx+=2; if(!(keys&KEY_UP)) ny-=2; if(!(keys&KEY_DOWN)) ny+=2;
   if(nx<0) nx=0; if(nx>224) nx=224; if(ny<0) ny=0; if(ny>144) ny=144;
   int can=1;
   int t1=getTileAt(nx,ny); int t2=getTileAt(nx+15,ny); int t3=getTileAt(nx,ny+15); int t4=getTileAt(nx+15,ny+15);
   if(!isWalk(t1)||!isWalk(t2)||!isWalk(t3)||!isWalk(t4)){
    if(!(t1==8||t2==8||t3==8||t4==8)) can=0;
   }
   if((nx!=px||ny!=py)&&can){ px=nx; py=ny; frameAnim=1-frameAnim; setOAM(0,px,py,frameAnim?4:0); }
   int ct=getTileAt(px+8,py+8);
   if(currentMap==0&&ct==8){ currentMap=1; px=112; py=120; needDraw=1; }
   else if(currentMap==0&&px>=224){ currentMap=2; px=8; py=80; needDraw=1; }
   else if(currentMap==1&&ct==8&&py>130){ currentMap=0; px=50; py=70; needDraw=1; }
   else if(currentMap==2&&px<=0){ currentMap=0; px=220; py=80; needDraw=1; }
   if(aPressed){ int npcX=60; int npcY=80; if(currentMap==1){ npcX=60; npcY=50; } if(currentMap==2){ npcX=120; npcY=70; } int dx=px-npcX; if(dx<0) dx=-dx; int dy=py-npcY; if(dy<0) dy=-dy; if(dx<28&&dy<28){ state=3; needDraw=1; } }
   if(startPressed){ state=4; needDraw=1; pauseSel=0; }
  }
  else if(state==3){ if(needDraw){ REG_DISPCNT=MODE_3|BG2_ENABLE; drawDialog(); needDraw=0; } if(aPressed){ state=2; needDraw=1; } }
  else if(state==4){ if(needDraw){ REG_DISPCNT=MODE_3|BG2_ENABLE; drawPause(); needDraw=0; } if(upPressed){ pauseSel=(pauseSel+2)%3; drawPause(); } if(downPressed){ pauseSel=(pauseSel+1)%3; drawPause(); } if(aPressed){ if(pauseSel==0){ state=2; needDraw=1; } else if(pauseSel==1){ saveGame(); drawText(70,115,"GUARDADO",RGB5(31,25,5),1); for(int i=0;i<40;i++){ while(REG_VCOUNT>=160); while(REG_VCOUNT<160); } state=2; needDraw=1; } else if(pauseSel==2){ state=0; needDraw=1; } } if(startPressed){ state=2; needDraw=1; } }
  prevKeys=keys;
 }
 return 0;
}
