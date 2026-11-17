<h1 align="center"> BLDC Board </h1>
<p align="center">
<img width="695" height="153" alt="image" src="https://github.com/user-attachments/assets/4dc5cb30-ad0f-4526-b145-1987ea8545cc" />
</p>

## BLDC Motor Overview
A brushless DC (BLDC) motor consists of a permanent magnet in the center that rotates and coils that surround the permanent magnet. In order
to rotate the motor, current is passed through the coils, which generates a magenetic field. Changing the direction of these magnetic fields
cause the permanent magnet to rotate. The motor we are using is a 3 phase motor, which means there are 3 sets of coils. The motor also has 
hall sensors which tell us the orientation of the permanent magent. In order to drive the motor, we need to continuously take readings from 
the hall sensors, then decide which phases to sent current through and the direction of magnetic field to generate. There are 6 different 
phase configurations you need to cycle through. For more detailed information, check out our presentation on bldc motors! 

### Additional Resources:
Research: https://docs.google.com/document/d/1kpRwuTik46sPaxE6ltFqlqkKr64m_XjKgY7ZmlLvnd8/edit?usp=sharing \
Presentation: https://docs.google.com/presentation/d/1GThbB09xTLLST71g931fdWaHDSGAaZzSrz8cfOe4D8c/edit?usp=sharing

## Driving the BLDC Motor

The board consists of a integrated gate driver and 3 half-bridges, which each contain 2 MOSFETS. Each phase is connected to two MOSFETs 
(one high and one low) and to set a certain phase configuration we will open or close specific MOSFETs. Each half-bridge has a constant
voltage and the PWM signal we send in to the gate driver will control how quickly the MOSFET opens and closes, which essentially sends a 
new matching PWM signal to the motor. For each PWM signal we send to a high MOSFET, we send an inverse PWM signal to the corresponding low
MOSFET and delay it slightly (deadtime) so they aren't open at the same time. This prevents shootthrough, which is when current goes 
straight through MOSFETs instead of through motor. We are using 6x mode which means we are individually driving each MOSFET since we think 
its cool, but the driver supports other modes such as 1x that just takes in hall sensor readings and single PWM signal and will figure it 
all out for you!

## Hardware

Hall sensor: https://www.mouser.com/datasheet/2/588/AS5048_DS000298_4-00-1100510.pdf \
Half-Bridge MOSFETs: https://www.ti.com/lit/ds/symlink/csd88599q5dc.pdf \
DRV9323S Gate Driver: https://www.ti.com/lit/ds/symlink/drv8323.pdf \
odrive spec: https://www.notion.so/Projects-284633f5896d80e69232da7a280690be?p=284633f5896d80149b6ffc7ecf2cd94d&pm=s
  - previous motor controller used

## Repository Layout

main: 
phases: Generates PWM signal using hall sensor readings \
hall sensor: Takes hall sensor readings and converts it to an `uint8_t`. Also calculates motor speed and direction. \
SPI driver: \
PID: Calculates PID. Uses speed as input and PWM as output. \
CAN:


## Pins

<div>
<table>
<tr>
<td style="border: none; text-align: left;">

**------- To Driver ------------**

INHA - PA8  - TIM1_CH1 \
INLA - PC13 - TIM1_CH1N \
INHB - PA9  - TIM1_CH2 \
INLB - PB14 - TIM1_CH2N \
INHC - PC2  - TIM1_CH3 \
INLC - PB9  - TIM1_CH3N

SOA - PB0 - ADC1_IN15 \
SOB - PC0 - ADC1_IN6 \
SOC - PC1 - ADC1_IN7 

CAL    - PA10 - GPIO_Output \
ENABLE - PC7  - GPIO_Output \
nFAULT - PC6  - GPIO_Input 

nSCS    - PC4 - GPIO_Output \
SPI_SCK - PA5 - SPI1_SCK \
SPI_SDO - PA6 - SPI1_MISO \
SPI_SDI - PA7 - SPI1_MOSI 

</td>
</tr>
</table>
</div>

<div>
<table>
<tr>
<td style="border: none; text-align: left;">

**---------- Hall -----------**

HALL_A   - PA2 - TIM5_CH1 \
HALL_B   - PA1 - TIM5_CH2 \
HALL_C   - PA0 - TIM5_CH3 \
TEMP_pin - PC3 - ADC2_IN9 

</td>
</tr>
</table>
</div>

<div>
<table>
<tr>
<td style="border: none; text-align: left;">

**-------  Encoder --------**

Encoder_COPI - PC12 - SPI3_MOSI \
Encoder_CIPO - PC11 - SPI3_MISO \
Encoder_CS   - PD2  - GPIO_Output \
Encoder_CLK  - PC10 - SPI3_SCK 

</td>
</tr>
</table>
</div>

<div>
<table>
<tr>
<td style="border: none; text-align: left;">

**------- STM/Misc. ---------**

RCC_OSC_IN     - PF0  - RCC_OSC_IN \
SYS_JTCK-SWCLK - PA14 - SYS_JTCK-SWCLK \
SYS_JTMS-SWDIO - PA13 - SYS_JTMS-SWDIO 

FDCAN1_TX - PA12 - FDCAN1_TX \
FDCAN1_RX - PA11 - FDCAN1_RX 

USART1_RX - PB7  - USART1_RX \
USART1_TX - PB6  - USART1_TX 

USART2_RX - PA3  - USART2_RX \
USART2_TX - PB3  - USART2_TX 

CAN_LED     - PB11 - GPIO_Output \
ERROR_LED   - PB5  - GPIO_Output \
DEBUG_LED   - PB4  - GPIO_Output 

</td>
</tr>
</table>
</div>

