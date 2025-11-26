#include <reg51.h>

#define LCD_PORT P2
#define ADC_PORT P1

sbit RS = P3^0;
sbit RW = P3^1;
sbit EN = P3^2;
sbit rd = P3^7;
sbit wr = P3^6;
sbit intr = P3^5;

void delay(unsigned int t){
    unsigned int i, j;
    for(i=0;i<t;i++)
        for(j=0;j<1275;j++);
}

void lcd_cmd(unsigned char cmd){
    LCD_PORT = cmd;
    RS = 0;
    RW = 0;
    EN = 1;
    delay(2);
    EN = 0;
}

void lcd_data(unsigned char dat){
    LCD_PORT = dat;
    RS = 1;
    RW = 0;
    EN = 1;
    delay(2);
    EN = 0;
}

void lcd_init(){
    lcd_cmd(0x38);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
}

void lcd_string(char *str){
    while(*str)
        lcd_data(*str++);
}

void start_conv(){
    wr = 0;
    delay(1);
    wr = 1;
    while(intr == 1);
}

// Display temperature value function
void lcd_display_temp(unsigned int temp){
    unsigned int int_part, frac_part;
    char temp_str[6];

    int_part = temp / 100;
    frac_part = temp % 100;

    temp_str[0] = (int_part / 10) + '0';
    temp_str[1] = (int_part % 10) + '0';
    temp_str[2] = '.';
    temp_str[3] = (frac_part / 10) + '0';
    temp_str[4] = (frac_part % 10) + '0';
    temp_str[5] = '\0';

    lcd_cmd(0x80);
    lcd_string("Temp: ");
    lcd_string(temp_str);
    lcd_string("C  ");
}

void lcd_display_fever(unsigned int temp){
    unsigned int celsius = temp / 100;
    lcd_cmd(0xC0);

    if(celsius < 36)
        lcd_string("STATUS: NORMAL   ");
    else if(celsius < 38)
        lcd_string("STATUS: LOW FEVER");
    else
        lcd_string("STATUS: HIGH FEV ");
}

void main(){
    unsigned int adc_value;
    unsigned int temp_scaled;

    lcd_init();
    lcd_cmd(0x80);
    lcd_string(" Temperature SYS ");
    lcd_cmd(0xC0);
    lcd_string("   Starting...   ");
    delay(800);
    lcd_cmd(0x01);

    while(1){
        start_conv();
        rd = 0;
        adc_value = ADC_PORT;
        rd = 1;

        // Correct Temperature Conversion for LM35
        temp_scaled = ((unsigned long)adc_value * 5000) / 255;

        lcd_display_temp(temp_scaled);
        delay(1000);

        lcd_display_fever(temp_scaled);
        delay(1000);
    }
}
