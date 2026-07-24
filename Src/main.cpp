/**
 ******************************************************************************
 * @file           : main.c
 * @author         : Mog Rouhi
 * @brief          : Main program body
 ******************************************************************************
 */

#include "GpioPin.hpp"

// Define the base address for GPIOA peripheral on STM32F4
constexpr uint32_t GPIOA_BASE = 0x40020000;

// Instantiate the Zero-Overhead LED Pin (GPIOA Pin 5)
using UserLED =GpioPin<GPIOA_BASE, 5>;

int main()
{
	// 1. Turn on clock gating for GPIOA peripheral
	enable_gpioa_clock();

	// 2. Configure GPIOA Pin 5 as General Purpose Output
	UserLED led;
	led.set_mode(PinMode::Output);

	// 3. Infinite blink loop
	while (true) {
		led.write_high();
	    for (int i = 0; i < 100000; ++i) {
	    	asm volatile ("nop"); // Prevents the compiler from optimizing out the loop!
	    }

	    led.write_low();
	    for (int i = 0; i < 100000; ++i) {
	    	asm volatile ("nop");
	    }
	}
	return 0;
}
