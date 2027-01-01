#include<lpc21xx.h>
#include"pro_header.h"
volatile unsigned int b=0,f=0,c=0,C=0,j=0,i=0,MODE=0;
volatile unsigned char op=0;
#define mode ((IOPIN0>>13)&1)
#define bulb ((IOPIN0>>14)&1)
#define fan ((IOPIN0>>15)&1)
#define sw4 ((IOPIN0>>16)&1)
int main()
{
 IODIR0|=1<<17|1<<18;
 IODIR0|=1<<12;
 uart0_init(9600);
 lcd_init();
 while(1)
 {
 uart0_tx_string("Default mode is bluethooth mode:\r\n");
 uart0_tx_string("Enter a sw13 in 1 min to enter into the manual mode:\r\n");
 for(i=0;i<10000000;i++)
 {
 if(mode==0)
 {
 while(mode==0);
 MODE++;
 uart0_tx_string("Manual mode is ON:\r\n");
 uart0_tx_string(" 1]press & release sw14 to turn ON/OFF Bulb \r\n
2]press & release sw15 to turn ON/OFF Fan\r\n");
 break;
 }
 }
 while((MODE%2)==1)
 {
 IOCLR0=1<<12;
 if(bulb==0)
 {
 while(bulb==0);
 b++;
 }
 if(fan==0)
 {
 while(fan==0);
 f++;
 }
 if(b==1)
 {
 IOCLR0=1<<17;
 if(c==0)
 {
 uart0_tx_string("Bulb is ON\r\n");
 lcd_cmd(0x01);
 lcd_string("Manual mode:");
 lcd_cmd(0xc0);
 lcd_string("Bulb is ON:");
 c=1;
 }
 }
 if(b==2)
 {
 IOSET0=1<<17;
 uart0_tx_string("Bulb is OFF\r\n");
 lcd_cmd(0x01);
 lcd_string("Manual mode:");
 lcd_cmd(0xc0);
 lcd_string("Bulb is OFF:");
 b=0;
 c=0;
 }
 if(f==1)
 {
 IOCLR0=1<<18;
 if(C==0)
 {
 uart0_tx_string("Fan is ON\r\n");
 lcd_cmd(0x01);
 lcd_string("Manual mode:");
 lcd_cmd(0xc0);
 lcd_string("Fan is ON:");
 C=1;
 }
 }
 if(f==2)
 {
 IOSET0=1<<18;
 uart0_tx_string("Fan is OFF\r\n");
 lcd_cmd(0x01);
 lcd_string("Manual mode:");
 lcd_cmd(0xc0);
 lcd_string("Fan is OFF:");
 f=0;
 C=0;
 }
 if(mode==0)
 {
 while(mode==0);
 MODE++;
 lcd_cmd(0x01);
 lcd_string("Mode changed:");
 break;
 }
 }
 while((MODE%2)==0)
 {
 while(1)
 {
 IOSET0=1<<12;
 uart0_tx_string("In Bluethooth Mode On:\r\n");
 uart0_tx_string(" a]Bulb On:\r\n b]Bulb Off:\r\n c]Fan On:\r\n d]Fan
Off:\r\n x]To change mode option \r\n");
 op=uart0_rx();
 uart0_tx(op);
 uart0_tx_string("\r\n");
 switch(op)
 {
 case 'a':
 IOCLR0=1<<17;
lcd_cmd(0x01);
lcd_string("Blue mode:");
lcd_cmd(0xc0);
lcd_string("Bulb is ON:");
break;
 case 'b':IOSET0=1<<17;
 lcd_cmd(0x01);
lcd_string("Blue mode:");
lcd_cmd(0xc0);
lcd_string("Bulb is OFF:");
break;
 case 'c':IOCLR0=1<<18;
 lcd_cmd(0x01);
lcd_string("Blue mode:");
 lcd_cmd(0xc0);
lcd_string("Fan is ON:");
break;
 case 'd':IOSET0=1<<18;
 lcd_cmd(0x01);
lcd_string("Blue mode:");
lcd_cmd(0xc0);
lcd_string("Fan is OFF:");
break;
 case 'x':MODE++;
 lcd_cmd(0x01);
lcd_string("Mode changed:");
break;
 default :uart0_tx_string("Invalid option:\r\n");
 lcd_cmd(0x01);
lcd_string("Invalid op:");
 break;
 }
 if((MODE%2)==1)
 {
 break;
 }
 }
 if((MODE%2)==1)
 {
 break;
 }
 }
 }
}
