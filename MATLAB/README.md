# MATLAB — finger position control

MATLAB work for the PID loop that runs in `Core/Src/main.c` at 1 kHz. The deployed code is Simulink-generated: `final_PID.c` and `sensor_filter.c`.

## How it was built

1. Ran a wide-pulse impulse response test on the hardware and logged position over UART.
2. Fit the plant with the System Identification Toolbox.
3. Designed the controller in `control_design/design_pid.m` using phase-margin search (`ZeroSearch.m`, `KSearch.m`, `PIDGains.m`).
4. Simulated the closed loop in `models/PID_block_diagram.slx`.
5. Generated embedded C from `models/final_PID.slx` and `models/sensor_filter.slx` with Simulink Coder, then integrated into the STM32 project.

`PID_stm32_simulink.slx` is an earlier iteration. `final_PID.slx` is the final implementation.

Gains were tuned again on hardware after code generation — the multipliers in `Core/Src/final_PID.c` (e.g. `3.9*Kp`) are from that step, not straight from the `.slx` defaults.

## Folders

**system_identification/** — impulse test capture and identified plant parameters.

- `capture_impulse_response.m` reads serial data from the MCU
- `transient_response.mat`, `Generated_pid_and_plant.mat` — saved test runs
- `identified_plant_params.m` — identified TF coefficients and initial gains

**control_design/** — analytical PID design scripts.

**models/** — Simulink models. `final_PID.slx` and `sensor_filter.slx` are the ones in firmware.

## Firmware connection

In `main.c`, `pid_step()` filters encoder position with `run_sensor_filter()`, then calls `final_PID_step()` per finger. PWM output comes from `update_motor_control()`.
