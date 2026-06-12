#include "ecu2_sensor.h"
#include "adc.h"
#include "digital_keypad.h"
#include "can.h"
//#include "msg_id.h"
//#include "uart.h"

uint16_t get_rpm()
{
    //Implement the rpm function
    return read_adc(CHANNEL4) * 5.86510264;
}

uint16_t get_engine_temp()
{
    //Implement the engine temperature function
}

IndicatorStatus process_indicator()
{
    //Implement the indicator function
    int key;
    key = read_digital_keypad(STATE_CHANGE);
    if(key == 0x0E)
        return e_ind_left;
    else if(key == 0x0B)
        return e_ind_right;
    else if(key == 0x0D)
        return e_ind_off;
}