/*header.h*/
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
typedef signed char s8;


extern void config_timer1_intr(void);
extern void config_eint0(void);
extern void config_uart0_intr(void);
extern void uart0_init(unsigned int baud);
extern void uart0_tx(unsigned char data);
extern unsigned char uart0_rx(void);
extern void uart0_tx_string(char *ptr);
extern void uart0_rx_string(unsigned char *ptr, int len);
extern void uart0_integer(int num);



extern void lcd_data(unsigned char data);
extern void lcd_cmd(unsigned char cmd);
extern void lcd_init(void);
extern void lcd_string(char *ptr);
extern void lcd_integer(unsigned int );
extern void lcd_binary(unsigned char  );

extern void delay_ms(unsigned int ms);
extern void delay_sec(unsigned int sec);






