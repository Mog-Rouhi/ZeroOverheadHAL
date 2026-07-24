# ⚡ Zero-Overhead C++ HAL for STM32 Microcontrollers

A header-only, zero-cost Hardware Abstraction Layer (HAL) for ARM Cortex-M microcontrollers implemented in C++20. Designed to achieve full compile-time type safety and hardware abstraction without sacrificing clock cycles or introducing runtime memory bloat.

---

## 📌 Project Overview

Traditional C HALs (such as standard vendor drivers) often introduce runtime performance bottlenecks through function pointer indirections, heavy stack pushing/popping, and dynamic check overhead. 

This driver leverages **C++ templates**, `constexpr`, `volatile` memory mapping, and compile-time evaluation (`static_assert`) to eliminate these costs entirely at the compilation stage.

### Key Performance Highlights
* **Zero RAM Footprint**: Peripheral address mappings and pin configurations are resolved at compile time. Instantiating pin objects consumes **0 bytes of stack or static memory**.
* **Zero Call Overhead**: Member functions are fully inlined directly into raw register bit manipulation instructions—eliminating function branch operations (`bl`/`blx`).
* **Compile-Time Safety**: Hardware bounds checking (e.g., ensuring pin numbers stay within $0 \le \text{Pin} \le 15$) is enforced prior to generation, catching hardware bugs at compile time.

---

## 🔬 Compiler Verification & Assembly Breakdown

To verify that the high-level C++ abstraction introduces **zero runtime penalty**, the source code was verified on Compiler Explorer using `arm-none-eabi-gcc 12.2` with release optimization flags (`-O2 -mcpu=cortex-m4 -mthumb`).

### Source-to-Assembly Verification

![Compiler Explorer Verification View](docs/screenshots/assembly-hardware-driver.png)
<br>
![Compiler Explorer Verification View](docs/screenshots/assembly-main-application.png)

### Side-by-Side Instruction Analysis

| High-Level C++ Abstraction | Generated ARM Assembly | Technical Hardware Explanation |
| :--- | :--- | :--- |
| `led.write_high();` | `ldr r1, [r2, #20]`<br>`orr r1, r1, #32`<br>`str r1, [r2, #20]` | Reads Output Data Register (`ODR` at offset `0x14` / decimal `20`), sets bit 5 (`1 << 5`), and writes back directly to physical address `0x40020014`. |
| `led.write_low();` | `ldr r1, [r2, #20]`<br>`bic r1, r1, #32`<br>`str r1, [r2, #20]` | Reads `ODR`, clears bit 5 using the ARM `bic` (Bit Clear) instruction, and writes back directly. |
| `UserLED led;` | *(None)* | Completely optimized away by the compiler. Zero memory overhead allocated on the stack. |

---

## 🌐 Live Interactive Analysis

Explore and test the live C++ template compilation and assembly output directly on Compiler Explorer:

👉 **[Launch Interactive Compiler Explorer Session](https://godbolt.org/z/nWzPnf8jM)**

> 📄 **Raw Disassembly Dump**: You can inspect the complete generated assembly output file directly in [`generated assembly`](docs/assembly/generated-main-assembly.s).

---

## 💻 Quickstart & Example Code

Because this driver is header-only, setup requires no external static libraries—simply include `GpioPin.hpp` into your build system.

```cpp
#include "GpioPin.hpp"

// Define hardware pin configurations statically at compile time
// Target: GPIOA (Base: 0x40020000), Pin 5
using UserLED = GpioPin<0x40020000, 5>;

int main() {
    // Enable peripheral clock
    enable_gpioa_clock();
    
    // Configure pin mode
    UserLED::set_mode(PinMode::Output);

    // Main execution loop
    while (true) {
        UserLED::write_high();
        
        // C++20 non-optimizable hardware delay loop
        for (volatile int i = 0; i < 100000; ++i) {
            asm volatile ("nop");
        }

        UserLED::write_low();

        for (volatile int i = 0; i < 100000; ++i) {
            asm volatile ("nop");
        }
    }
}