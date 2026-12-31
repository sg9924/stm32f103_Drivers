#include"stm32f103xx_max7219.h"
#include"stm32f103xx_gpio.h"
#include"stm32f103xx_spi.h"
#include"stm32f103xx_systick.h"


static void SPI1_init();
static uint8_t l_pin;       //GPIO Pin connected to load pin of MAX7219
static uint8_t dc_count;    //daisy chain count

//Load Signals to the IC
#define MAX7219_LOAD_HIGH()           GPIO_BIT_SET(GPIOA, l_pin);
#define MAX7219_LOAD_LOW()            GPIO_BIT_RESET(GPIOA, l_pin);



//Initialize SPI
static void SPI1_init()
{
    //enable GPIOA clock
    GPIOA_PCLK_EN();

    //enable SPI1 clock
    SPI1_PCLK_EN();

    //configure PA4(CS), PA5(SCK), PA7(MOSI) for SPI1
    //clear configs
    GPIO_CONFIG_CLEAR(GPIOA, GPIO_PIN4);
    GPIO_CONFIG_CLEAR(GPIOA, GPIO_PIN5);
    GPIO_CONFIG_CLEAR(GPIOA, GPIO_PIN7);
    //clear modes
    GPIO_MODE_CLEAR(GPIOA, GPIO_PIN4);
    GPIO_MODE_CLEAR(GPIOA, GPIO_PIN5);
    GPIO_MODE_CLEAR(GPIOA, GPIO_PIN7);
    //PA4 - output push pull
    GPIO_MODE_SET(GPIOA, GPIO_PIN4, GPIO_MODE_VAL_OP50);
    //PA5 - AF push pull
    GPIO_MODE_SET(GPIOA, GPIO_PIN5, GPIO_MODE_VAL_OP50);
    GPIO_CONFIG_SET(GPIOA, GPIO_PIN5, GPIO_CONF_VAL_AFOPPP);
    //PA7 - AF push pull
    GPIO_MODE_SET(GPIOA, GPIO_PIN7, GPIO_MODE_VAL_OP50);
    GPIO_CONFIG_SET(GPIOA, GPIO_PIN7, GPIO_CONF_VAL_AFOPPP);

    //configure SPI1 CR1
    SPI1->CR1 = (1<<SPI_CR1_DFF) | (1<<SPI_CR1_SSM) | (1<<SPI_CR1_SSI) | (1<<SPI_CR1_MSTR) | (1<<SPI_CR1_BR1) | (1<<SPI_CR1_BR0);
    SPI1->CR1 &= ~((1 << SPI_CR1_CPHA) | (1 << SPI_CR1_CPOL));

    //enable SPI
    SPI1_ENABLE();
}



//Initialize MAX7219 IC
void MAX7219_init(MAX7219_Handle* pMH, SPI_RegDef* SPI, uint8_t data_pin, uint8_t load_pin, uint8_t clock_pin, uint8_t daisy_chain_count)
{
    pMH->SPI               = SPI1;
    pMH->data_pin          = data_pin;
    pMH->load_pin          = load_pin;
    pMH->clock_pin         = clock_pin;
    pMH->daisy_chain_count = daisy_chain_count;

    l_pin    = load_pin;
    dc_count = daisy_chain_count;

    //Initializing SPI
    SPI1_init();

    MAX7219_LOAD_HIGH();
    
    if(dc_count > 1)
    {
        MAX7219_WriteAll(MAX7219_REG_DECODE_MODE, MAX7219_DECODE_MODE_DISABLE);
        MAX7219_WriteAll(MAX7219_REG_SCANLIMIT, MAX7219_SCAN_LIMIT_D7);
        MAX7219_WriteAll(MAX7219_REG_SHUTDOWN, MAX7219_NORMAL_OPERATION);
        MAX7219_WriteAll(MAX7219_REG_DISPLAY_TEST, MAX7219_DISPLAY_TEST_OFF);
        MAX7219_Set_IntensityAll(MAX7219_INTENSITY_MIN);

        //Clear all display modules
        MAX7219_ClearAll();
    }
    else
    {
        MAX7219_Write(MAX7219_REG_DECODE_MODE, MAX7219_DECODE_MODE_DISABLE);
        MAX7219_Load();
        MAX7219_Write(MAX7219_REG_SCANLIMIT, MAX7219_SCAN_LIMIT_D7);
        MAX7219_Load();
        MAX7219_Write(MAX7219_REG_SHUTDOWN, MAX7219_NORMAL_OPERATION);
        MAX7219_Load();
        MAX7219_Write(MAX7219_REG_DISPLAY_TEST, MAX7219_DISPLAY_TEST_OFF);
        MAX7219_Load();
        MAX7219_Set_Intensity(MAX7219_INTENSITY_MIN);

        //Clear all 8 rows in the LED Matrix
        MAX7219_Clear();
    }
}



//Load the Data into the IC Registers
void MAX7219_Load(void)
{
    MAX7219_LOAD_LOW();
    MAX7219_LOAD_HIGH();
}



//Write Register Data to the IC
void MAX7219_Write(uint8_t reg_add, uint8_t reg_data)
{
    //serial data format
    //D0-D15: SPI Data Bytes
    // _______________________________________________________________________________________________
    //| D15 | D14 | D13 | D12 | D11 | D10 | D9  | D8  | D7  | D6  | D5  | D4  | D3  | D2  | D1  | D0  |
    //|-----------------------------------------------------------------------------------------------|
    //|  X  |  X  |  X  |  X  |<------ ADDRESS ------>|MSB<----------------- DATA ---------------->LSB|
    //|-----------------------------------------------------------------------------------------------|

    uint16_t serial_packet = (reg_add << 8) | reg_data;
    
    //wait for TXE flag to be 1
    while (!(SPI1->SR & (1 << SPI_SR_TXE)));

    //fill DR
    SPI1->DR = serial_packet;
    
    //wait for BSY flag to be 0
    while (SPI1->SR & (1 << SPI_SR_BSY));
}



//same as Write but for all modules in case of daisy chaining
//used mainly for init
//load is done at last
void MAX7219_WriteAll(uint8_t reg_add, uint8_t reg_data)
{
    uint16_t serial_packet = (reg_add << 8) | reg_data;

    //for all modules
    for (uint8_t i = 0; i < dc_count; i++)
    {
        //wait for TXE flag to be 1
        while (!(SPI1->SR & (1 << SPI_SR_TXE)));
        //Load data
        SPI1->DR = serial_packet;
    }
    
    //wait for BSY flag to be 0
    while (SPI1->SR & (1 << SPI_SR_BSY));

    MAX7219_LOAD_LOW();
    MAX7219_LOAD_HIGH();
}



//Clear Reg D0 to D7 in the IC
void MAX7219_Clear(void)
{
    for (uint8_t i = 1; i <= 8; i++) MAX7219_Write(i, 0x00);
    MAX7219_Load();
}


//Daisy Chained Modules
void MAX7219_ClearAll()
{
    for (uint8_t i = 1; i <= 8; i++) MAX7219_WriteAll(i, 0x00);
    MAX7219_Load();
}



//Set Intensity
void MAX7219_Set_Intensity(uint8_t level)
{
    if (level > MAX7219_INTENSITY_MAX) level = MAX7219_INTENSITY_MAX;
    MAX7219_Write(MAX7219_REG_INTENSITY, level);
    MAX7219_Load();
}


//Set Inensity - Daisy Chained Modules
void MAX7219_Set_IntensityAll(uint8_t level)
{
    if (level > MAX7219_INTENSITY_MAX) level = MAX7219_INTENSITY_MAX;
    MAX7219_WriteAll(MAX7219_REG_INTENSITY, level);
    MAX7219_Load();
}