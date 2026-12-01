# NFR27 inverter

`nfr27_bench_nfr26_front_right.xml`: bench config, NFR27 inverter + NFR26 front-right motor, sensorless.
Spun at 1-2 A on a 30-40 V bench supply (2026-11-25).

Bench only: Vin limits 8-60 V and motor leads on clips (R includes about 0.14 ohm of clips).
Set the car's limits before running on the real TS.

`nfr27_bench_nfr26_front_right_500v.xml`: same inverter and motor, after the 2026-11-30 bench run up to 500 V.
Spun at 2-5 A from 30 V up to 500 V with no faults, motor leads bolted (no clips).
Changes from the file above:
- R 0.162 ohm (clips removed), ki 324
- f_zv 40 kHz (was 20 kHz), dead-time compensation 0.3 us (0.55 over-corrects at high voltage, 0.15 fails to start)
- Vin max 570 V (voltage sensing is linear to about 602 V), ERPM limit +-30000
- offsets calibrated at 25 V with no motor; calibrate-on-boot off, so run foc_dc_cal after hardware changes
Still bench limits: 3 A input, -0.5 A regen (the bench supply can't absorb regen), 20 A motor.
At 500 V the FETs heat about 0.6 C/s at 5 A with no cooling, so keep runs short until cooling is fitted.
