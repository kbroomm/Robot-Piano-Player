

https://github.com/user-attachments/assets/2c5a3046-835d-4813-b195-e4368286f246

# Piano Playing Robot

Firmware for an STM32F407-based piano robot, using the STM32 HAL. Three independent fingers move across the piano with PID control and strike keys with solenoids. Song data is stored as timed note sequences in flash. A Nextion touch display sends start, home, and stop commands over UART.

Control design and plant identification live in `MATLAB/`. See `MATLAB/README.md` for how the PID was developed.

## Operation

TIM3 runs at 10 kHz. Each interrupt triggers a sequential read of all the encoders over SPI3. Every tenth interrupt (1 kHz) sets `pid_ready` and advances song timing counters.

When playback is active, the main loop runs each 1 kHz tick:

1. `update_positions()` converts accumulated encoder counts to linear position (8 mm lead screw).
2. `pid_step()` filters position with `run_sensor_filter()`, computes error against `set_position[]`, and calls `final_PID_step()` per finger.
3. `update_motor_control()` maps PID output to H-bridge PWM on three wired motors.
4. `finger_sequencer_step()` advances each finger through its `Note_data` sequence - travel events set the next key target; strike events pulse a solenoid.

On start, fingers home first. On home, motors drive to limit switches and encoder totals are reset with per-finger calibration offsets (`FINGER2_HOME_OFFSET_M`, `FINGER3_HOME_OFFSET_M` in `app_config.h`).

## Hardware

STM32F407 at 168 MHz. Three AS5048A magnetic encoders on SPI3 (DMA reads). Three motor H-bridges are driven by TIM2, TIM4, and TIM5 PWM plus direction GPIO - mapping in `pwm.c`. Solenoids on SLND1–3 strike keys. Nextion touch display on USART1 (`start`, `home`, `stop`). Debug and display TX share a queued USART2 driver (`uart_log.c`).

Key width (23 mm) and screw lead (8 mm/rev) are in `app_config.h`. Note-to-position conversion is in `pwm.c` (`set_final_position()`).

## Folders

**Core/** - Firmware source.

- `Src/main.c` - init, timer callbacks, main loop, homing, PID orchestration
- `Src/as5048a.c` - SPI encoder driver and position accumulation
- `Src/pwm.c` - motor PWM, homing, note-to-position mapping
- `Src/song_sequencer.c` - per-finger playback state machine
- `Src/mama.c` - song note tables for "Mama Mia" (`finger_1_song`, `finger_2_song`, `finger_3_song`, plus `finger_*_hbd` variants)
- `Src/nextion.c` - display command strings over the UART log queue
- `Src/uart_log.c` - non-blocking USART2 transmit queue
- `Src/final_PID.c`, `Src/sensor_filter.c` - Simulink-generated controller (see MATLAB README)
- `Inc/app_config.h` - timing, mechanical, and tuning constants

**Nextion/** - visual resources for the Nextion GUI

**MATLAB/** - system identification, PID design, Simulink models, and hardware comparison plots.

## Adding or changing songs

Songs are arrays of `Note_data` in `mama.c`. Each entry has:

- `press`: 0 = travel to next key, 1 = solenoid strike
- `duration`: hold time in PID ticks (1 kHz; one whole note = `DUR_WHOLE`)
- `note`, `octave`: target pitch (see `NOTE_*` defines in `mama.h`)

Register the array length in `mama.h` and point the corresponding `FingerSequencer_t` entry in `main.c` at the new table.
