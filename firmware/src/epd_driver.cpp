// A0 mapping and initialization adapted from solar2ain/ink-tag-nrf52811 (AGPL-3.0).
// Verified on this user's A0 panel with the independent a0-repair firmware.
#include "epd_driver.h"
#include "config.h"
static void out(uint8_t b){for(int i=0;i<8;i++){digitalWrite(PIN_EPD_MOSI,b&128);b<<=1;digitalWrite(PIN_EPD_SCK,HIGH);digitalWrite(PIN_EPD_SCK,LOW);}}
static void cmd(uint8_t b){digitalWrite(PIN_EPD_DC,LOW);digitalWrite(PIN_EPD_CS,LOW);out(b);digitalWrite(PIN_EPD_CS,HIGH);}
static void data(uint8_t b){digitalWrite(PIN_EPD_DC,HIGH);digitalWrite(PIN_EPD_CS,LOW);out(b);digitalWrite(PIN_EPD_CS,HIGH);}
static bool ready(uint32_t limit){uint32_t t=millis();while(!digitalRead(PIN_EPD_BUSY)){delay(2);if(millis()-t>limit){Serial.println("[A0] BUSY timeout");return false;}}return true;}
static void window(int y,int h){cmd(0x83);data(0);data(0);data(2);data(255);data(y>>8);data(y);data((y+h-1)>>8);data(y+h-1);data(1);}
void gpioInit(){for(int p:{PIN_EPD_MOSI,PIN_EPD_SCK,PIN_EPD_CS,PIN_EPD_DC,PIN_EPD_RST})pinMode(p,OUTPUT);pinMode(PIN_EPD_BUSY,INPUT);pinMode(PIN_CFG_BTN,INPUT_PULLUP);digitalWrite(PIN_EPD_CS,HIGH);digitalWrite(PIN_EPD_RST,HIGH);}
// Hardware initialization is deferred until an actual refresh.
void epdInit(){}
void epdInitFast(){}
static void show(const uint8_t* image,bool packed){
Serial.println("[A0] refresh start: mapped 552 rows");
digitalWrite(PIN_EPD_RST,LOW);delay(50);digitalWrite(PIN_EPD_RST,HIGH);delay(50);if(!ready(5000))return;
cmd(0);data(0x0B);cmd(0x61);data(3);data(0);data(2);data(0x28);cmd(4);delay(100);if(!ready(10000))return;
for(int y=0;y<H;y++){int cy=y<276?y*2:1103-y*2;window(cy,1);cmd(0x10);for(int x=0;x<W/4;x++){uint8_t b=0;if(packed)b=image[y*(W/4)+x];else for(int bit=0;bit<4;bit++){int px=x*4+bit;int white=(image[y*(W/8)+px/8]>>(7-px%8))&1;b|=white<<(6-2*bit);}data(b);}if(!(y%8))delay(1);}
window(0,H);cmd(0x12);data(1);delay(100);bool ok=ready(65000);cmd(2);data(0);delay(100);ready(5000);Serial.println(ok?"[A0] refresh complete":"[A0] refresh FAILED");}
void epdDisplay(const uint8_t *p){show(p,false);}
void epdDisplay2bpp(const uint8_t *p){show(p,true);}
void epdDisplayFast(const uint8_t *p){show(p,false);}
void epdDisplayDeepClear(const uint8_t *p){show(p,false);}
bool epdSupportsPartialRefresh(){return false;}
void epdPartialDisplay(uint8_t *,int,int,int,int){Serial.println("[A0] partial refresh unsupported");}
void epdPartialDisplayWithOld(uint8_t *,const uint8_t *,int,int,int,int){Serial.println("[A0] partial refresh unsupported");}
void epdSleep(){cmd(7);data(0xA5);}
