#include <gba.h>
u16* vid=(u16*)VRAM;
void rect(int x,int y,int w,int h,u16 c){for(int j=0;j<h;j++)for(int i=0;i<w;i++)if(x+i<240&&y+j<160)vid[(y+j)*240+x+i]=c;}
int main(){
irqInit(); irqEnable(IRQ_VBLANK);
REG_DISPCNT=MODE_3|BG2_ENABLE;
int estado=0, sel=0, px=5, py=8, vida=30, evida=20;
u16 old=0;
while(1){
while(REG_DISPSTAT&DISPSTAT_VBLANK);
u16 k=~REG_KEYINPUT&0x3FF; u16 p=k&~old; old=k;
if(estado==0){rect(0,0,240,160,RGB15(18,26,16));
rect(30,30,60,40,RGB15(10,26,12)); rect(105,30,60,40,RGB15(31,15,5)); rect(180,30,40,40,RGB15(10,20,31));
if(p&KEY_A) estado=1;
}else if(estado==1){rect(0,0,240,160,RGB15(22,28,16));
if(p&KEY_LEFT) sel=(sel+2)%3; if(p&KEY_RIGHT) sel=(sel+1)%3;
int xs[3]={30,105,180}; u16 cs[3]={RGB15(10,26,12),RGB15(31,15,5),RGB15(10,20,31)};
for(int i=0;i<3;i++){if(i==sel)rect(xs[i]-4,26,48,48,RGB15(31,28,10)); rect(xs[i],30,40,40,cs[i]);}
if(p&KEY_A) estado=2;
}else if(estado==2){rect(0,0,240,160,RGB15(10,24,10));
int nx=px, ny=py;
if(p&KEY_UP) ny--; if(p&KEY_DOWN) ny++; if(p&KEY_LEFT) nx--; if(p&KEY_RIGHT) nx++;
if(nx>=0&&nx<12&&ny>=0&&ny<10){px=nx; py=ny; if((px+py)%7==0) estado=3;}
rect(px*20,py*16,16,14,RGB15(31,22,16));
}else if(estado==3){rect(0,0,240,160,RGB15(18,26,24));
rect(160,30,36,36,RGB15(14,28,10)); rect(20,100,36,36,RGB15(10,26,12));
rect(10,140,100,10,RGB15(8,8,8)); rect(11,141,vida,8,RGB15(10,28,10));
if(p&KEY_A){evida-=9; if(evida<=0){evida=20; vida=30; estado=2;} else vida-=3; if(vida<=0){vida=30; estado=2;}}
if(p&KEY_B) estado=2;
}
}
return 0;
}
