//maincode.c

#include <LPC21xx.H>
#include <stdio.h>
#include "header.h"

#define LED (1<<17)
#define BUZZER (1<<18)

typedef struct
{
    u32 red;
    u32 ir;
}max;

max sensor;

u8 spo2 = 0;

unsigned int hh,mm,ss;
unsigned int day,month,year;
unsigned int hh12;

char a[100];
char *ampm;
char line[40];

float avg1;

// LCD function declarations
void lcd_display(int spo2, float temp,
                 unsigned int hh, unsigned int mm,
                 unsigned int day, unsigned int month,
                 unsigned int year);

void lcd_warning(int spo2);


int main(void)
{
    char data[100];

    u16 sensor_count = 0;

    // Configure LED and buzzer pins
    IODIR0 = LED | BUZZER;

    IOSET0 = LED;
    IOCLR0 = BUZZER;

    // Initialize peripherals
    uart0_init(9600);

    i2c_init();

    max_init();

    SpO2_Init();
    heart_init();

    rtc_init();

    adc_init();

    lcd_init();

    while(1)
    {
        // Read MAX30102 sensor
        max_readfifo(&sensor);

        // Calculate SpO2
        SpO2_Process(sensor.red,sensor.ir);

        spo2 = Get_SpO2();

        // Calculate heart rate
        heart_process(sensor.ir);

        sensor_count++;

        if(sensor_count >= 100)
        {
            sensor_count = 0;

            // Read RTC time and date
            rtc_get_time(&hh,&mm,&ss);
            rtc_get_date(&day,&month,&year);

            // Read temperature
            avg1 = read_temp();

            // UART: Oxygen level
            sprintf(data,"\r\nOxygen level:%d\r\n",spo2);
            uart0_tx_string(data);

            // UART: Heart rate
            sprintf(data,"Heart Rate:%d BPM\r\n",
                    heart_get_bpm());

            uart0_tx_string(data);

            // UART: Time and date
            ampm = (hh>=12) ? "PM" : "AM";

            hh12 = hh%12;

            if(hh12==0)
                hh12=12;

            sprintf(line,"%02u:%02u:%02u %s %02u-%02u-%02u",
                    hh12,mm,ss,ampm,
                    day,month,year%100);

            uart0_tx_string((unsigned char*)line);
            uart0_tx_string("\r\n");

            // UART: Temperature
            sprintf(a,"Temperature:%.2f\r\n",avg1);

            uart0_tx_string((unsigned char*)a);


            // Check oxygen conditions
            if(spo2 == 0)
            {
                // Invalid reading
                uart0_tx_string(
                    "\r\nFinger not detected or invalid reading\r\n");

                IOSET0 = LED;
                IOCLR0 = BUZZER;

                lcd_cmd(0x01);
                lcd_cmd(0x80);
                lcd_string("NO FINGER FOUND");

                lcd_cmd(0xC0);
                lcd_string("PLACE FINGER");
            }

            else
            {
                // Display normal sensor values
                lcd_display(spo2,avg1,hh,mm,
                            day,month,year);


                // CRITICAL OXYGEN LEVEL
                if(spo2 < 90)
                {
                    uart0_tx_string(
                        "\r\nStatus: CRITICAL ALERT!!!\r\n");

                    // Turn ON active-low LED
                    IOCLR0 = LED;

                    // Turn ON buzzer
                    IOSET0 = BUZZER;

                    // Briefly blank LCD and show warning
                    delay_ms(1000);

                    lcd_warning(spo2);

                    delay_ms(1500);

                    // Turn OFF LED and buzzer
                    IOSET0 = LED;
                    IOCLR0 = BUZZER;
                }


                // LOW OXYGEN LEVEL
                else if(spo2 <= 94)
                {
                    uart0_tx_string(
                        "\r\nStatus: LOW OXYGEN!!!\r\n");

                    delay_ms(1000);

                    lcd_warning(spo2);

                    delay_ms(1500);
                }


                // NORMAL OXYGEN LEVEL
                else
                {
                    uart0_tx_string(
                        "\r\nStatus: NORMAL\r\n");
                }


                // Return to normal LCD display
                lcd_display(spo2,avg1,hh,mm,
                            day,month,year);
            }
        }

        delay_ms(10);
    }
}


// NORMAL LCD DISPLAY
void lcd_display(int spo2, float temp,
                 unsigned int hh, unsigned int mm,
                 unsigned int day, unsigned int month,
                 unsigned int year)
{
    char row1[17];
    char row2[17];

    unsigned int h;
    char period;

    period = (hh >= 12) ? 'P' : 'A';

    h = hh % 12;

    if(h == 0)
        h = 12;


    // First row: SpO2 and temperature
    sprintf(row1,"S:%d%% T:%.1fC",spo2,temp);

    lcd_cmd(0x80);
    lcd_string("                ");

    lcd_cmd(0x80);
    lcd_string(row1);


    // Second row: Time and date
    if(h < 10)
    {
        sprintf(row2,"%u:%02u%c %02u-%02u-%02u",
                h,mm,period,day,month,year%100);
    }
    else
    {
        sprintf(row2,"%u:%02u%c%02u-%02u-%02u",
                h,mm,period,day,month,year%100);
    }

    lcd_cmd(0xC0);
    lcd_string("                ");

    lcd_cmd(0xC0);
    lcd_string(row2);
}


// LCD WARNING DISPLAY
void lcd_warning(int spo2)
{
    lcd_cmd(0x01);

    delay_ms(300);

    if(spo2 < 90)
    {
        lcd_cmd(0x80);
        lcd_string("CRITICAL ALERT!");

        lcd_cmd(0xC0);
        lcd_string("OXYGEN BELOW 90%");
    }
    else
    {
        lcd_cmd(0x80);
        lcd_string("LOW OXYGEN ALERT");

        lcd_cmd(0xC0);
        lcd_string("CHECK THE PATIENT");
    }
}