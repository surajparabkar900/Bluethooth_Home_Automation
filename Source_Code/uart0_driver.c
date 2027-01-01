#include<lpc21xx.h>
#include"pro_header"
#define THRE ((U0LSR>>5)&1)
#define RDR (U0LSR&1)
void uart0_init(unsigned int baud)
{
 unsigned int pclk,result=0;
 if(VPBDIV==0X0)
 pclk=15000000;
 else if(VPBDIV==0X01)
 pclk=60000000;
 else if(VPBDIV==0X02)
 pclk=30000000;
 else
 pclk=15000000;
 result=pclk/(16 * baud);
 PINSEL0|=0X05; //(0 1) tranmitter and (0 1)receiver is on of pinsel 0
 U0LCR=0X83; //unlock the baud rate DLAB=1
 U0DLL=result & 0xff; //0-255 lower 8 bit
 U0DLM=(result>>8)&0xff; //255> higher 8 bit
 U0LCR=0X03; //lock the baud rate DLAB=0
}
void uart0_tx(unsigned char data) //transmitter function
{
 U0THR=data; //DATA LOAD INTO THE U0THR REG AND TX TO U0TSR
 while(THRE==0); //U0THR=VALID DATA->THRE=0
 //U0THR=NOT VALID DATA->THRE=1
}
unsigned char uart0_rx() // receiver function
{
 while(RDR==0); //if UORBR==VALID DATA ->RDR==1
 //IF U0RBR==NOT VALID DATA -> RDR==0
 return U0RBR; // RETURN THE USER PROVIDED VALUE TO THE CHAR FOR
 // TRANSMITTING THE DATA INTO THE SERIAL TERMINAL
}
void uart0_tx_string(char *ptr)
{
 while(*ptr!=0)
 {
 uart0_tx(*ptr);
 ptr++;
 }
}
void uart0_binary(unsigned char N)
{
 int pos, n=N;
 if(n>=48 && n<=57)
 n=n-48;
 for(pos=7;pos>=0;pos--)
 {
 uart0_tx(((n>>pos)&1)+48);
 }
}
void uart0_integer(unsigned int n)
{
 int i=0,j=0,a[10];
 if(n==0)
 {
 uart0_tx('0');
 return ;
 }
 else if(n<0)
 {
 uart0_tx('-');
 n=-n;
 }
 while(n)
 {
 a[i++]=(n%10)+48;
 n=n/10;
 }
 i--;
 for(i;i!=-1;i--)
 {
 uart0_tx(a[i]);
 }
}
