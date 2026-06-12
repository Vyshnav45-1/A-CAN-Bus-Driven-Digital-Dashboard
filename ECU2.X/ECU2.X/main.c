/*
 * File:   main.c
 * Author: SUBIN
 *
 * Created on 6 April, 2026, 10:56 PM
 */


#include <xc.h>
#include "ecu2_sensor.h"
#include "adc.h"
#include "led.h"
#include "ssd.h"
#include "can.h"
#include "msg_id.h"
#include "digital_keypad.h"

#define _XTAL_FREQ 8000000

//char digit[] = {0xE7,0x21,0xCB,0x6B,0x2D,0x6E,0xEE,0x23,0xEF,0x6F}, 
char ssd[5];
uint16_t msg_id;
uint8_t data[5];
uint8_t len;
int flag_l=0,flag_r=0;
void main(void) {
    /*configuration*/
    init_adc();
    //init_led();
    init_digital_keypad();
    //init_ssd_control();
    init_can();
    PORTBbits.RB0 = 0;
    PORTBbits.RB1 = 0;
    PORTBbits.RB6 = 0;
    PORTBbits.RB7 = 0;
    
    uint16_t RPM;
    char key = 0;
    int delay1=0,delay2=0;
    while(1)                      
    {
        RPM = get_rpm();
        ssd[0] = (RPM / 1000)+48;
        ssd[1] = ((RPM / 100) % 10)+48;
        ssd[2] = ((RPM / 10) % 10)+48;
        ssd[3] = (RPM  % 10)+48;
        can_transmit(RPM_MSG_ID,ssd,4);
        __delay_ms(80);
//        can_receive(&msg_id,data,&len);
//        if(msg_id == RPM_MSG_ID)
//        {
//            display(data);
//        }
        key = process_indicator();
        can_transmit(INDICATOR_MSG_ID,&key,1);
        __delay_ms(80);
//        can_receive(&msg_id,data,&len);
//        if(msg_id == INDICATOR_MSG_ID)
//        {
//            if(data[0] == e_ind_left && flag_r == 0)
//            {
//                flag_l = 1;
//            }
//            else if(data[0] == e_ind_right  && flag_l == 0)
//            {
//                flag_r = 1;
//            }
//            else if(data[0] == e_ind_off)
//            {
//                PORTBbits.RB0 = 0;
//                PORTBbits.RB1 = 0;
//                PORTBbits.RB6 = 0;
//                PORTBbits.RB7 = 0;
//                flag_r = 0;
//                flag_l = 0;
//            }
//            if(flag_l) 
//            {
//
//                if(delay1++ == 20)
//                {
//                    PORTBbits.RB0 = !PORTBbits.RB0;
//                    PORTBbits.RB1 = !PORTBbits.RB1;
//                    delay1 = 0;
//                }
//            }
//            if(flag_r )
//            {
//
//                if(delay2++ == 20)
//                {
//                    PORTBbits.RB6 = !PORTBbits.RB6;
//                    PORTBbits.RB7 = !PORTBbits.RB7;
//                    delay2 = 0;
//                }
//            }
//        }
    }
    return;
}
