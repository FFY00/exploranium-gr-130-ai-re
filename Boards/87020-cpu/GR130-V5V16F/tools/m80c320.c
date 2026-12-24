/* DS80C320 (8051 type) core with the GR-130 CPU board around it.
   Built and driven by board.py. Cycle counts follow the DS80C320 table (4 clocks per cycle). */
#include <stdint.h>
#include <string.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64;
typedef struct {
  u8 rom[0x20000], nv[0x20000], ram[256], sfr[256], lcd[0x10000], lregs[64];
  u64 cyc; u32 pc; int bank;
  u8 latch0, latch1;                 /* 0: P1.4=P1.5=0, 1: P1.4=0 P1.5=1 */
  u8 lcdcmd; int lcdn; u16 lcdcur; int lcddir, lcdon;
  u8 keyint, keycode, p34, p32; u32 batt_half; /* battery VFC half period in cycles */
  u8 rx0[65536]; u32 rx0h, rx0t; u8 tx0[1<<20]; u32 tx0n; u64 rx0next, tx0done; int tx0busy;
  u8 rx1[65536]; u32 rx1h, rx1t; u8 tx1[1<<16]; u32 tx1n; u64 rx1next, tx1done; int tx1busy;
  int stop_tx1, inisr[3], idepth; u8 prio[8]; u64 wdnext; u64 t0acc;
  u32 bp[64]; int nbp; u32 exe[0x20000]; u32 stopaddr; u32 err; u32 trap_x; int trapped; u32 trap_pc;
  u32 beeps; u16 pcring[256]; u32 pcr; u64 clock_s;
} M;
#define R(m,n) m->ram[(m->sfr[0xD0]&0x18)|(n)]
#define ACC m->sfr[0xE0]
#define BR m->sfr[0xF0]
#define PSW m->sfr[0xD0]
#define SP m->sfr[0x81]
#define CY (PSW>>7)
static void setc(M*m,int c){PSW=(PSW&0x7F)|(c?0x80:0);}
static u8 par(u8 a){a^=a>>4;a^=a>>2;a^=a>>1;return a&1;}
static int sel(M*m){return (m->sfr[0x90]>>4)&3;}   /* bit0=P1.4 bit1=P1.5 */
static u32 dptr(M*m){return m->sfr[0x86]&1?(m->sfr[0x85]<<8|m->sfr[0x84]):(m->sfr[0x83]<<8|m->sfr[0x82]);}
static void sdptr(M*m,u16 v){int h=0x83,l=0x82;if(m->sfr[0x86]&1){h=0x85;l=0x84;}m->sfr[h]=v>>8;m->sfr[l]=v;}
static u32 nva(M*m,u16 a){return (m->latch0&4?0x10000:0)|a;}
static void lcdinc(M*m){int ap=m->lregs[6]|m->lregs[7]<<8;if(!ap)ap=16;
  switch(m->lcddir){case 0:m->lcdcur++;break;case 1:m->lcdcur--;break;case 2:m->lcdcur-=ap;break;default:m->lcdcur+=ap;}}
static void lcdw(M*m,int cmd,u8 v){
  if(cmd){m->lcdcmd=v;m->lcdn=0;if((v&0xFC)==0x4C)m->lcddir=v&3;if((v&0xFE)==0x58)m->lcdon=v&1;return;}
  switch(m->lcdcmd){
   case 0x40:if(m->lcdn<8)m->lregs[m->lcdn]=v;break;
   case 0x44:if(m->lcdn<10)m->lregs[8+m->lcdn]=v;break;
   case 0x46:if(m->lcdn==0)m->lcdcur=(m->lcdcur&0xFF00)|v;else if(m->lcdn==1)m->lcdcur=(m->lcdcur&0xFF)|v<<8;break;
   case 0x42:m->lcd[m->lcdcur]=v;lcdinc(m);break;
   case 0x5A:m->lregs[20]=v;break; case 0x5B:m->lregs[21]=v;break;
   case 0x58:case 0x59:m->lregs[22]=v;break; case 0x5D:if(m->lcdn<2)m->lregs[23+m->lcdn]=v;break;}
  m->lcdn++;}
static u8 lcdr(M*m,int cmd){u8 v=0;
  if(cmd){if(m->lcdcmd==0x47){v=m->lcdn==0?m->lcdcur:m->lcdcur>>8;m->lcdn++;}
          else if(m->lcdcmd==0x43){v=m->lcd[m->lcdcur];lcdinc(m);}}
  return v;}
static void xw(M*m,u16 a,u8 v){
  switch(sel(m)){case 3:if(m->trap_x&&a==(u16)m->trap_x){m->trapped=1;m->trap_pc=m->pc;}m->nv[nva(m,a)]=v;break;
   case 1:lcdw(m,a&1,v);break;case 0:m->latch0=v;m->bank=(v&2)?0x10000:0;break;default:m->latch1=v;}}
static u8 xr(M*m,u16 a){switch(sel(m)){case 3:return m->nv[nva(m,a)];case 1:return lcdr(m,a&1);}return 0xFF;}
static u8 dr(M*m,u8 a){if(a<0x80)return m->ram[a];
  switch(a){case 0xD0:return (PSW&0xFE)|par(ACC);
   case 0x90:return (m->sfr[0x90]&0x3F)|(m->sfr[0x90]&m->keycode&0xC0);
   case 0xB0:{u8 v=m->sfr[0xB0];if(!m->keyint)v&=~8;if(!m->p34)v&=~0x10;if(!m->p32)v&=~4;
      if(m->batt_half&&((m->cyc/m->batt_half)&1))v&=~0x20;return v;}
   case 0x99:return m->sfr[0x99];}
  return m->sfr[a];}
static void dw(M*m,u8 a,u8 v){if(a<0x80){m->ram[a]=v;return;}
  if(a==0x99){m->tx0[m->tx0n++&0xFFFFF]=v;m->tx0busy=1;m->tx0done=m->cyc+3125;return;}
  if(a==0xC1){m->tx1[m->tx1n++&0xFFFF]=v;m->tx1busy=1;m->tx1done=m->cyc+88;return;}
  if(a==0xD8&&(v&1)){static const u32 q[4]={1<<17,1<<20,1<<23,1<<26};m->wdnext=m->cyc+q[m->sfr[0x8E]>>6]/4;v&=~1;}  /* RWT restarts the watchdog timer */
  if(a==0x90&&((m->sfr[0x90]^v)&1))m->beeps++;
  m->sfr[a]=v;}
static int br(M*m,u8 b){u8 a=b<0x80?0x20+(b>>3):b&0xF8;return (dr(m,a)>>(b&7))&1;}
static u8 lat(M*m,u8 a){return a<0x80?m->ram[a]:a==0xD0?dr(m,a):m->sfr[a];}
static void bw(M*m,u8 b,int v){u8 a=b<0x80?0x20+(b>>3):b&0xF8;u8 o=lat(m,a);o=v?o|1<<(b&7):o&~(1<<(b&7));dw(m,a,o);}
static void push(M*m,u8 v){m->ram[++SP]=v;}
static u8 pop(M*m){return m->ram[SP--];}
static void add(M*m,u8 b,int c){int a=ACC,r=a+b+c;int ac=((a&15)+(b&15)+c)>15;int ov=((a&127)+(b&127)+c)>>7;
  setc(m,r>255);PSW=(PSW&~0x44)|(ac?0x40:0)|((ov^(r>>8))&1?4:0);ACC=r;}
static void sub(M*m,u8 b){int c=CY,a=ACC,r=a-b-c;int ac=((a&15)-(b&15)-c)<0;int sr=(int8_t)a-(int8_t)b-c;
  setc(m,r<0);PSW=(PSW&~0x44)|(ac?0x40:0)|((sr<-128||sr>127)?4:0);ACC=r;}
static u8 src(M*m,int op,u32*pc,int*cy){int k=op&15;
  if(k>=8)return R(m,k&7);if(k>=6)return m->ram[R(m,k&1)];
  u8 d=m->rom[(*pc)++|m->bank];(*cy)++;return k==5?dr(m,d):d;}
static void irq(M*m,u16 v,int hi){m->sfr[0x87]&=~3;push(m,m->pc);push(m,m->pc>>8);m->pc=v;m->prio[m->idepth++&7]=hi;m->cyc+=5;}
static void ticks(M*m,int c){
  /* timer 0, mode 1, clock/12 unless CKCON.3 */
  if((m->sfr[0x88]&0x10)&&(!(m->sfr[0x89]&8)||m->p32)){ m->t0acc+=c*((m->sfr[0x8E]&8)?3:1);
    u32 n=m->t0acc/3;m->t0acc%=3;u32 t=(m->sfr[0x8C]<<8|m->sfr[0x8A])+n;if(t>0xFFFF)m->sfr[0x88]|=0x20;m->sfr[0x8C]=t>>8;m->sfr[0x8A]=t;}
  if(m->tx0busy&&m->cyc>=m->tx0done){m->tx0busy=0;m->sfr[0x98]|=2;}
  if(m->tx1busy&&m->cyc>=m->tx1done){m->tx1busy=0;m->sfr[0xC0]|=2;}
  if(m->rx0h!=m->rx0t&&m->cyc>=m->rx0next&&!(m->sfr[0x98]&1)&&(m->sfr[0x98]&0x10)){m->sfr[0x99]=m->rx0[m->rx0h++&0xFFFF];m->sfr[0x98]|=1;m->rx0next=m->cyc+3125;}
  if(m->rx1h!=m->rx1t&&m->cyc>=m->rx1next&&!(m->sfr[0xC0]&1)){m->sfr[0xC1]=m->rx1[m->rx1h++&0xFFFF];m->sfr[0xC0]|=1;m->rx1next=m->cyc+88;}
  if(m->cyc>=m->wdnext){static const u32 p[4]={1<<17,1<<20,1<<23,1<<26};m->wdnext=m->cyc+p[m->sfr[0x8E]>>6]/4;m->sfr[0xD8]|=8;}
  if(!m->keyint){if(!(m->sfr[0x88]&4)||!m->inisr[0]){if(!m->inisr[0])m->sfr[0x88]|=8;m->inisr[0]=1;}}else m->inisr[0]=0;
}
static void ints(M*m){u8 ie=m->sfr[0xA8];if(!(ie&0x80))return;int cur=m->idepth?m->prio[(m->idepth-1)&7]:-1;
  for(int hi=1;hi>=0;hi--){ if(cur>=hi)return;u8 ip=m->sfr[0xB8];
#define P(b) (((ip>>(b))&1)==hi)
   if((ie&1)&&(m->sfr[0x88]&2)&&P(0)){m->sfr[0x88]&=~2;irq(m,3,hi);return;}
   if((ie&2)&&(m->sfr[0x88]&0x20)&&P(1)){m->sfr[0x88]&=~0x20;irq(m,0xB,hi);return;}
   if((ie&4)&&(m->sfr[0x88]&8)&&P(2)){m->sfr[0x88]&=~8;irq(m,0x13,hi);return;}
   if((ie&0x10)&&(m->sfr[0x98]&3)&&P(4)){irq(m,0x23,hi);return;}
   if((ie&0x40)&&(m->sfr[0xC0]&3)&&P(6)){irq(m,0x3B,hi);return;}
   if((m->sfr[0xE8]&0x10)&&(m->sfr[0xD8]&8)&&(((m->sfr[0xF8]>>4)&1)==hi)){irq(m,0x63,hi);return;}}}
static int step(M*m){
  u32 pc=m->pc,p0=pc|m->bank;int cy=1;
#define F() (m->rom[((pc++)&0xFFFF)|m->bank])
#define REL() {int8_t d=F();pc=(pc+d)&0xFFFF;}
#define JR(c) {int8_t d=F();if(c)pc=(pc+d)&0xFFFF;}
  if(m->sfr[0x87]&3){                       /* idle: only the peripherals run; stop: only the button interrupt */
    m->cyc+=4; if(m->sfr[0x87]&2){if(!m->keyint){m->sfr[0x88]|=8;m->inisr[0]=1;}else m->inisr[0]=0;} else ticks(m,4);
    ints(m);return 0;}
  m->exe[p0]++;m->pcring[m->pcr++&255]=pc;
  u8 op=F();int k=op&15,h=op>>4;u8 a,b;u16 t;
  if((op&0x1F)==1){a=F();pc=(pc&0xF800)|(op>>5)<<8|a;cy=3;}
  else if((op&0x1F)==0x11){a=F();push(m,pc);push(m,pc>>8);pc=(pc&0xF800)|(op>>5)<<8|a;cy=3;}
  else if(k>=4&&(h>=2&&h<=6||h==9)&&!((k==4)&&0)){a=src(m,op,&pc,&cy);
    switch(h){case 2:add(m,a,0);break;case 3:add(m,a,CY);break;case 4:ACC|=a;break;case 5:ACC&=a;break;case 6:ACC^=a;break;case 9:sub(m,a);}}
  else if(k>=8){u8*r=&R(m,k&7);switch(h){case 0:(*r)++;break;case 1:(*r)--;break;case 7:*r=F();cy=2;break;case 8:a=F();dw(m,a,*r);cy=2;break;
     case 0xA:a=F();*r=dr(m,a);cy=2;break;case 0xB:a=F();setc(m,*r<a);JR(*r!=a);cy=4;break;case 0xC:a=*r;*r=ACC;ACC=a;break;
     case 0xD:(*r)--;JR(*r);cy=3;break;case 0xE:ACC=*r;break;case 0xF:*r=ACC;}}
  else if(k>=6){u8*r=&m->ram[R(m,k&1)];switch(h){case 0:(*r)++;break;case 1:(*r)--;break;case 7:*r=F();cy=2;break;case 8:a=F();dw(m,a,*r);cy=2;break;
     case 0xA:a=F();*r=dr(m,a);cy=2;break;case 0xB:a=F();setc(m,*r<a);JR(*r!=a);cy=4;break;case 0xC:a=*r;*r=ACC;ACC=a;break;
     case 0xD:a=*r;*r=(a&0xF0)|(ACC&15);ACC=(ACC&0xF0)|(a&15);break;case 0xE:ACC=*r;break;case 0xF:*r=ACC;}}
  else switch(op){
   case 0x00:break;case 0x02:t=F()<<8;t|=F();pc=t;cy=4;break;case 0x03:ACC=ACC>>1|ACC<<7;break;case 0x04:ACC++;break;
   case 0x05:a=F();dw(m,a,lat(m,a)+1);cy=2;break;case 0x10:a=F();b=br(m,a);if(b)bw(m,a,0);JR(b);cy=4;break;
   case 0x12:t=F()<<8;t|=F();push(m,pc);push(m,pc>>8);pc=t;cy=4;break;case 0x13:a=ACC&1;ACC=ACC>>1|CY<<7;setc(m,a);break;
   case 0x14:ACC--;break;case 0x15:a=F();dw(m,a,lat(m,a)-1);cy=2;break;case 0x20:a=F();JR(br(m,a));cy=4;break;
   case 0x22:case 0x32:pc=pop(m)<<8;pc|=pop(m);cy=4;if(op==0x32&&m->idepth)m->idepth--;break;
   case 0x23:ACC=ACC<<1|ACC>>7;break;case 0x30:a=F();JR(!br(m,a));cy=4;break;case 0x33:a=ACC>>7;ACC=ACC<<1|CY;setc(m,a);break;
   case 0x40:JR(CY);cy=3;break;case 0x50:JR(!CY);cy=3;break;case 0x60:JR(!ACC);cy=3;break;case 0x70:JR(ACC);cy=3;break;
   case 0x42:a=F();dw(m,a,lat(m,a)|ACC);cy=2;break;case 0x43:a=F();b=F();dw(m,a,lat(m,a)|b);cy=3;break;
   case 0x52:a=F();dw(m,a,lat(m,a)&ACC);cy=2;break;case 0x53:a=F();b=F();dw(m,a,lat(m,a)&b);cy=3;break;
   case 0x62:a=F();dw(m,a,lat(m,a)^ACC);cy=2;break;case 0x63:a=F();b=F();dw(m,a,lat(m,a)^b);cy=3;break;
   case 0x72:a=F();setc(m,CY|br(m,a));cy=2;break;case 0x82:a=F();setc(m,CY&br(m,a));cy=2;break;
   case 0xA0:a=F();setc(m,CY|!br(m,a));cy=2;break;case 0xB0:a=F();setc(m,CY&!br(m,a));cy=2;break;
   case 0x73:pc=(dptr(m)+ACC)&0xFFFF;cy=3;break;case 0x74:ACC=F();cy=2;break;case 0x75:a=F();b=F();dw(m,a,b);cy=3;break;
   case 0x80:REL();cy=3;break;case 0x83:ACC=m->rom[((pc+ACC)&0xFFFF)|m->bank];cy=3;break;
   case 0x84:cy=5;setc(m,0);PSW&=~4;if(BR){a=ACC/BR;b=ACC%BR;ACC=a;BR=b;}else PSW|=4;break;
   case 0x85:a=F();b=F();dw(m,b,dr(m,a));cy=3;break;case 0x90:{u8 x=F();u8 y=F();sdptr(m,x<<8|y);cy=3;break;}
   case 0x92:a=F();bw(m,a,CY);cy=2;break;case 0x93:ACC=m->rom[((dptr(m)+ACC)&0xFFFF)|m->bank];cy=3;break;
   case 0xA2:a=F();setc(m,br(m,a));cy=2;break;case 0xA3:sdptr(m,dptr(m)+1);cy=3;break;
   case 0xA4:t=ACC*BR;ACC=t;BR=t>>8;setc(m,0);PSW=(PSW&~4)|(BR?4:0);cy=5;break;
   case 0xB2:a=F();{u8 ad=a<0x80?0x20+(a>>3):a&0xF8;bw(m,a,!((lat(m,ad)>>(a&7))&1));}cy=2;break;case 0xB3:setc(m,!CY);break;
   case 0xB4:a=F();setc(m,ACC<a);JR(ACC!=a);cy=4;break;case 0xB5:a=dr(m,F());setc(m,ACC<a);JR(ACC!=a);cy=4;break;
   case 0xC0:a=F();push(m,dr(m,a));cy=2;break;case 0xC2:a=F();bw(m,a,0);cy=2;break;case 0xC3:setc(m,0);break;
   case 0xC4:ACC=ACC>>4|ACC<<4;break;case 0xC5:a=F();b=dr(m,a);dw(m,a,ACC);ACC=b;cy=2;break;
   case 0xD0:a=F();b=pop(m);dw(m,a,b);cy=2;break;case 0xD2:a=F();bw(m,a,1);cy=2;break;case 0xD3:setc(m,1);break;
   case 0xD4:{int x=ACC;if((x&15)>9||PSW&0x40)x+=6;if(x>255)setc(m,1);if(((x>>4)&31)>9||CY){x+=0x60;}if(x>255)setc(m,1);ACC=x;break;}
   case 0xD5:a=F();b=lat(m,a)-1;dw(m,a,b);JR(b);cy=4;break;
   case 0xE0:ACC=xr(m,dptr(m));cy=3;break;case 0xE2:case 0xE3:ACC=xr(m,m->sfr[0xA0]<<8|R(m,op&1));cy=3;break;
   case 0xE4:ACC=0;break;case 0xE5:a=F();ACC=dr(m,a);cy=2;break;
   case 0xF0:xw(m,dptr(m),ACC);cy=3;break;case 0xF2:case 0xF3:xw(m,m->sfr[0xA0]<<8|R(m,op&1),ACC);cy=3;break;
   case 0xF4:ACC=~ACC;break;case 0xF5:a=F();dw(m,a,ACC);cy=2;break;
   default:m->err=p0+1;return 1;}
  m->pc=pc&0xFFFF;m->cyc+=cy;ticks(m,cy);if(op!=0x32)ints(m);return 0;}
int size(void){return sizeof(M);}
#define OFF(n) case __COUNTER__-1: return __builtin_offsetof(M,n)
int run(M*m,u64 cycles){u64 e=m->cyc+cycles;u32 tx=m->tx1n;
  while(m->cyc<e){if(step(m))return 3;u32 p=m->pc|m->bank;
    for(int i=0;i<m->nbp;i++)if(m->bp[i]==p)return 1;
    if(m->stop_tx1&&m->tx1n!=tx)return 2;if(m->trapped){m->trapped=0;return 4;}}
  return 0;}
