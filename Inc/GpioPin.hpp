/**
 ******************************************************************************
 * @file    GpioPin.hpp
 * @author  Mog Rouhi
 * @brief   Zero-Overhead C++ Template Driver for STM32 GPIO Peripherals.
 * @details Leverages compile-time templates and static assertions to eliminate
 *          runtime memory overhead and enforce hardware safety at compile time.
 ******************************************************************************
 */

#pragma once
#include <cstdint>

enum class PinMode : uint32_t {
	Input		= 0x00,
	Output		= 0x01,
	Alternate	= 0x02,
	Analog		= 0x03
};

// RCC AHB1 Enable Register for enabling GPIO clocks
constexpr uint32_t RCC_BASE = 0x40023800;
constexpr uint32_t RCC_AHB1ENR_OFFSET = 0x30;

inline void enable_gpioa_clock() {
	auto& AHB1ENR = *reinterpret_cast<volatile uint32_t*>(RCC_BASE + RCC_AHB1ENR_OFFSET);
	AHB1ENR |= (1<<0); // Set Bit 0 to enable GPIOA clock
}

template <uint32_t BaseAddress, uint32_t PinNumber>
class GpioPin {
	static_assert(PinNumber <= 15, "STM32 GPIO ports only have pins 0 to 15!");

private:
	static inline auto& MODER = *reinterpret_cast<volatile uint32_t*>(BaseAddress + 0x00);
	static inline auto& ODR = *reinterpret_cast<volatile uint32_t*>(BaseAddress + 0x14);

public:
	constexpr GpioPin() = default;

	void set_mode(PinMode mode) {
		uint32_t mask = ~(0x03 << (PinNumber * 2));
		MODER = (MODER & mask) | (static_cast<uint32_t>(mode) << (PinNumber * 2));
	}

	void write_high() {
		ODR |= (1 << PinNumber); // Set Bit to 1
	}

	void write_low() {
		ODR &= ~(1 << PinNumber); // Clear Bit to 0
	}
};

