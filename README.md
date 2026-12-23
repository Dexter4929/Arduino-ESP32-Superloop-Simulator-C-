# Arduino-ESP32-Superloop-Simulator-C-
Super loop simulator of pressing the power button to make a light flash on/off. 
Starting with my template from my programming II course. 

A lightweight C++ console program that simulates how microcontrollers like the **ESP32** and **Arduino** handle multiple timed tasks simultaneously without using blocking delays (like `delay()`).

This project replicates Arduino's `millis()` function using `std::chrono::steady_clock` inside an infinite `while (true)` superloop, allowing a single thread to juggle multiple tasks on independent schedules.

## Features
* **Simulated Power-On Sequence:** Prompts the user (`Y`/`N`) to simulate pressing a power button before entering the main loop.
* **Custom `millis()` Helper:** Tracks elapsed time in milliseconds using `std::chrono::steady_clock`.
* **Non-Blocking Task Scheduling:** Uses timestamp subtraction (`now - lastRun >= interval`) instead of blocking sleeps:
  * **Task 1 (Virtual LED):** Toggles `On` / `Off` every `500 ms`.
  * **Task 2 (Telemetry Output):** Prints a mock sensor status packet (`TEMP:24.5 | STATUS:OK`) every `2000 ms`.

## Compile & Run
```bash
clang++ -std=c++17 arduino_superloop.cpp -o arduino_superloop
./arduino_superloop
