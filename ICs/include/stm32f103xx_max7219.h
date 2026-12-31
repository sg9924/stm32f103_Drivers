#ifndef __STM32F103XX_MAX7219_H__
#define __STM32F103XX_MAX7219_H__

#include<stdint.h>
#include"stm32f103xx_spi.h"



//MAX7219 Register Addresses
#define MAX7219_REG_NO_OP                  0x00
#define MAX7219_REG_D0                     0x01
#define MAX7219_REG_D1                     0x02
#define MAX7219_REG_D2                     0x03
#define MAX7219_REG_D3                     0x04
#define MAX7219_REG_D4                     0x05
#define MAX7219_REG_D5                     0x06
#define MAX7219_REG_D6                     0x07
#define MAX7219_REG_D7                     0x08
#define MAX7219_REG_DECODE_MODE            0x09
#define MAX7219_REG_INTENSITY              0x0A
#define MAX7219_REG_SCANLIMIT              0x0B
#define MAX7219_REG_SHUTDOWN               0x0C
#define MAX7219_REG_DISPLAY_TEST           0x0F

//Brightness Intensity Levels
#define MAX7219_INTENSITY0                 0x00
#define MAX7219_INTENSITY1                 0x01
#define MAX7219_INTENSITY2                 0x02
#define MAX7219_INTENSITY3                 0x03
#define MAX7219_INTENSITY4                 0x04
#define MAX7219_INTENSITY5                 0x05
#define MAX7219_INTENSITY6                 0x06
#define MAX7219_INTENSITY7                 0x07
#define MAX7219_INTENSITY8                 0x08
#define MAX7219_INTENSITY9                 0x09
#define MAX7219_INTENSITY10                0x0A
#define MAX7219_INTENSITY11                0x0B
#define MAX7219_INTENSITY12                0x0C
#define MAX7219_INTENSITY13                0x0D
#define MAX7219_INTENSITY14                0x0E
#define MAX7219_INTENSITY15                0x0F
#define MAX7219_INTENSITY_MIN              MAX7219_INTENSITY0
#define MAX7219_INTENSITY_MAX              MAX7219_INTENSITY15

//Decode Mode
#define MAX7219_DECODE_MODE_DISABLE        0x00
#define MAX7219_DECODE_MODE_ENABLE         0x01

#define MAX7219_DECODE_D0                  0x00
#define MAX7219_DECODE_D1                  0x03
#define MAX7219_DECODE_D2                  0x07
#define MAX7219_DECODE_D3                  0x0F
#define MAX7219_DECODE_D4                  0x1F
#define MAX7219_DECODE_D5                  0x3F
#define MAX7219_DECODE_D6                  0x7F
#define MAX7219_DECODE_D7                  0xFF

//Scan Limit
#define MAX7219_SCAN_LIMIT_D0              0x00
#define MAX7219_SCAN_LIMIT_D1              0x01
#define MAX7219_SCAN_LIMIT_D2              0x02
#define MAX7219_SCAN_LIMIT_D3              0x03
#define MAX7219_SCAN_LIMIT_D4              0x04
#define MAX7219_SCAN_LIMIT_D5              0x05
#define MAX7219_SCAN_LIMIT_D6              0x06
#define MAX7219_SCAN_LIMIT_D7              0x07

//Operation
#define MAX7219_SHUTDOWN_OPERATION         0x00
#define MAX7219_NORMAL_OPERATION           0x01

//Test
#define MAX7219_DISPLAY_TEST_OFF           0x00
#define MAX7219_DISPLAY_TEST_ON            0x01


//Handle
typedef struct
{
    SPI_RegDef* SPI;
    uint8_t     data_pin;
    uint8_t     load_pin;
    uint8_t     clock_pin;
    uint8_t     daisy_chain_count;
}MAX7219_Handle;


void MAX7219_init(MAX7219_Handle* pMH, SPI_RegDef* SPI, uint8_t data_pin, uint8_t load_pin, uint8_t clock_pin, uint8_t daisy_chain_count);
void MAX7219_Load(void);
void MAX7219_Write(uint8_t reg_add, uint8_t reg_data);
void MAX7219_WriteAll(uint8_t reg_add, uint8_t reg_data);
void MAX7219_Clear(void);
void MAX7219_ClearAll();
void MAX7219_Set_Intensity(uint8_t level);
void MAX7219_Set_IntensityAll(uint8_t level);



#endif