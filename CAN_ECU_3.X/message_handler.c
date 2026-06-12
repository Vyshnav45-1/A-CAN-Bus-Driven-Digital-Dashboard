/*
 * File:   message_handler.c
 * Author: vyshn
 *
 * Created on 11 April, 2026, 4:44 PM
 */


#include <xc.h>
#include <string.h>
#include "message_handler.h"
#include "msg1_id.h"
#include "can.h"
#include "clcd.h"


volatile unsigned char led_state = LED_OFF, status = e_ind_off;
unsigned int count=0;

void handle_speed_data(uint8_t *data, uint8_t len)
{
    //Implement the speed function
    //data[len] = '\0';
    clcd_print("SP",LINE1(0));
    clcd_putch(data[0], LINE2(0));
    clcd_putch(data[1], LINE2(1));
}

void handle_gear_data(uint8_t *data, uint8_t len) 
{
    //Implement the gear function
    //data[len] = '\0';
    clcd_print("GR",LINE1(4));
    clcd_putch(data[0], LINE2(4));
    clcd_putch(data[1], LINE2(5));
    
}

void handle_rpm_data(uint8_t *data, uint8_t len) 
{
    //Implement the rpm function
    //data[len] = '\0';
    clcd_print("RPM",LINE1(8));
    clcd_putch(data[0], LINE2(8));
    clcd_putch(data[1], LINE2(9));
    clcd_putch(data[2], LINE2(10));
    clcd_putch(data[3], LINE2(11));
}


void handle_indicator_data(uint8_t *data, uint8_t len) 
{
    //Implement the indicator function
    //data[len] = '\0';
    clcd_print("IND",LINE1(13));
    
    if (data[0] == e_ind_left)
    {
        status = e_ind_left;
        clcd_print("<--", LINE2(13));
    }
    else if (data[0] == e_ind_right)
    {
        status = e_ind_right;
        clcd_print("-->", LINE2(13));
    }
    else if (data[0] == e_ind_off)
    {
        status = e_ind_off;
        clcd_print("---", LINE2(13));
    }
    
}

void process_canbus_data() 
{   
    //process the CAN bus data
    uint8_t data[8];
    uint8_t len;
    uint16_t id;
    can_receive(&id, data, &len);
    if (id == SPEED_MSG_ID)
    {
        handle_speed_data(data,len);
    }
    else if(id == GEAR_MSG_ID)
    {
        handle_gear_data(data,len);
    }
    else if(id == RPM_MSG_ID)
    {
        handle_rpm_data(data,len);
    }
    else if (id == INDICATOR_MSG_ID)
    {
        handle_indicator_data(data,len);
    }
}

void __interrupt() isr()
{
	
     
	if (TMR0IF)
	{
		TMR0 = TMR0 + 8;
        
        if (count++ == 20000)
        {
            count = 0;
            if (status == e_ind_left)
            {
                PORTBbits.RB6 =0;
                PORTBbits.RB7 =0;
                PORTBbits.RB0 = !(PORTBbits.RB0);
                PORTBbits.RB1 =!(PORTBbits.RB1);
            }
            else if (status == e_ind_right)
            {
                PORTBbits.RB0 = 0;
                PORTBbits.RB1 =0;
                PORTBbits.RB6 =!(PORTBbits.RB6);
                PORTBbits.RB7 =!(PORTBbits.RB7);
            }
            else if(status == e_ind_off)
            {
                PORTBbits.RB0 = 0;
                PORTBbits.RB1 =0;
                PORTBbits.RB6 =0;
                PORTBbits.RB7 =0;
            }
        }
		
		TMR0IF = 0;
	}
}