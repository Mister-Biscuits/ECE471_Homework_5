/*
 * File:   main.c
 * Author: skyler
 *
 * Created on February 14, 2026, 7:41 PM
 */


#include <xc.h>
#pragma config OSC = IRCIO
#pragma config MCLRE = ON
#pragma config LVP = OFF
#pragma config WDTEN = OFF

#define _XTAL_FREQ 4000000

void main(void) {
    //5 LED PINS set to output and turned off
    TRISDbits.RD0 = 0;
    TRISDbits.RD1 = 0;
    TRISDbits.RD2 = 0;
    TRISDbits.RD3 = 0;
    TRISCbits.RC4 = 0;
    
    PORTDbits.RD0 = 0;
    PORTDbits.RD1 = 0;
    PORTDbits.RD2 = 0;
    PORTDbits.RD3 = 0;
    PORTCbits.RC4 = 0;
    
    /*//Debug
    PORTDbits.RD0 = 1;
    PORTDbits.RD1 = 1;
    PORTDbits.RD2 = 1;
     */
    
    //Configure ADC
    TRISAbits.RA1 = 1; //Make input
    ANSEL0 = 0x02; //Set ANalog 1 to ADC input
    
    //Prep everything except turning on ADC   
    ADCON0 = 0x24; //Single channel Group B for ADC on AN1
    ADCON1 = 0x11; // 01 for bits 1 and bits 0 for buffer addr 1 and bit 4 for FIFO on
    ADCON2 |= 0x80; //Turn on bit 7 for right justified
    ADCON3 = 0xC0; // disable result interrupt for single shot
    
    //Turn on ADC and stabilize
    ADCON0 |= 1;
    __delay_ms(5);
    
    //Prevent ending the program
    while(1){
        //Start ADC reading
        ADCON0bits.GO_DONE = 1;
        
        int adc_read = (ADRESH << 8)| ADRESL;
        
        //This is gonna be a Naive implementation with just hard setting 5 bits so
        //1V only turns on 1 up to 5V turning on all 5 LEDS
        //RD3 and 4 will be added on Monday to fill out full req
        if(adc_read >= 0x3F0){          // >= 4V (approximately 204 in ADRESH)
            PORTDbits.RD0 = 1;
            PORTDbits.RD1 = 1;
            PORTDbits.RD2 = 1;
            PORTDbits.RD3 = 1;
            PORTCbits.RC4 = 1;
        }
        else if(adc_read >= 0x0350){     // >= 3V (approximately 153 in ADRESH)
            PORTDbits.RD0 = 1;
            PORTDbits.RD1 = 1;
            PORTDbits.RD2 = 1;
            PORTDbits.RD3 = 1;
            PORTCbits.RC4 = 0;
        }
        else if(adc_read >= 0x0288){     // >= 2V (approximately 102 in ADRESH)
            PORTDbits.RD0 = 1;
            PORTDbits.RD1 = 1;
            PORTDbits.RD2 = 1;
            PORTDbits.RD3 = 0;
            PORTCbits.RC4 = 0;
        }
        else if(adc_read >= 0x01b3){      // >= 1V (approximately 51 in ADRESH)
            PORTDbits.RD0 = 1;
            PORTDbits.RD1 = 1;
            PORTDbits.RD2 = 0;
            PORTDbits.RD3 = 0;
            PORTCbits.RC4 = 0;
        }
        else if(adc_read >= 0xd9){      // >= 0.5V (approximately 26 in ADRESH) 
            PORTDbits.RD0 = 1;
            PORTDbits.RD1 = 0;
            PORTDbits.RD2 = 0;
            PORTDbits.RD3 = 0;
            PORTCbits.RC4 = 0;
        }
        else{                        // < 0.5V
            PORTDbits.RD0 = 0;
            PORTDbits.RD1 = 0;
            PORTDbits.RD2 = 0;
            PORTDbits.RD3 = 0;
            PORTCbits.RC4 = 0;
        }
    }
}