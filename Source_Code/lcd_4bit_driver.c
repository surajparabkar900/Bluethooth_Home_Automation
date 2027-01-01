//lcd_4bit_driver.c//
#include<lpc21xx.h>
#include"pro_header.h"
void lcd_data(unsigned char data)
{
 //HIGHER NIBBLE//
 unsigned int temp;
 IOCLR1=0XFE<<16;
 temp=(data&0xf0)<<16;
 IOSET1=temp;
 IOSET1=1<<17; //RS=1
 IOCLR1=1<<18; //RW0
 IOSET1=1<<19; //EN=1
 delay_ms(2);
 IOCLR1=1<<19; //EN=0
 //LOWER NIBBLE//
 IOCLR1=0XFE<<16;
 temp=(data&0x0F)<<20;
 IOSET1=temp;
 IOSET1=1<<17; //RS=1
 IOCLR1=1<<18; //RW=0
 IOSET1=1<<19; //EN=1
 delay_ms(2);
 IOCLR1=1<<19; //EN=0
}
void lcd_cmd(unsigned char cmd)
{
 //HIGHER NIBBLE//
 unsigned int temp;
 IOCLR1=0XFE<<16;
 temp=(cmd&0xf0)<<16;
 IOSET1=temp;
 IOCLR1=1<<17; //RS=0
 IOCLR1=1<<18; //RW=0
 IOSET1=1<<19; //EN=1
 delay_ms(2);
 IOCLR1=1<<19; //EN=0
 //LOWER NIBBLE//
 IOCLR1=0XFE<<16;
 temp=(cmd&0x0F)<<20;
 IOSET1=temp;
 IOCLR1=1<<17; //RS=0
 IOCLR1=1<<18; //RW=0
 IOSET1=1<<19; //EN=1
 delay_ms(2);
 IOCLR1=1<<19; //EN=0
}
void lcd_init()
{
 IODIR1=0XFE<<16;
 IOCLR1=1<<19;
 lcd_cmd(0x02);
 delay_ms(2);
 lcd_cmd(0X28);
 lcd_cmd(0X0c);
 lcd_cmd(0X01);
 lcd_cmd(0x0e);
 delay_ms(2);
}
void lcd_string(char *s)
{
 while(*s)
 {
 lcd_data(*s);
 s++;
 }
}
 unsigned char a[8]={0x00,0x0A,0x15,0x11,0x11,0x0A,0x04,0x00};
void lcd_cgram(void)
{
 int i;
 lcd_cmd(0x40);
 for(i=0;i<8;i++)
 {
 lcd_data(a[i]);
 }
}
void lcd_integer(int num)
{
 int a[10],i;
 if(num==0)
 {
 lcd_data('0');
 }
 if(num<0)
 {
 num=-num;
 lcd_data('-');
 }
 i=0;
 while(num>0)
 {
 a[i]=num%10+48;
 num=num/10;
 i++;
 }
 for(i=i-1;i>=0;i--)
 {
 lcd_data(a[i]);
 }
}
