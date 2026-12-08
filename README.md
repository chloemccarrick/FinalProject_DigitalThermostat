# Digital Thermostat Simulation

**Class:** EECE 2140 - Programming Fundamentals for Engineers 
**Names:** Riya Virajpet & Chloe McCarrick 
**Date:** December 6th, 2026 
**Language:** C++

## Description

This program simulates a digital home thermostat. A menu loop lets the user show the system status, set a target temperature, choose a mode (AUTO, HEAT, COOL or OFF) and a deadband, run the simulation, inject a sudden temperature change, view the history log, and reset the system. Each menu choice is handled by a switch case that calls one task function, and the menu repeats until the user enters 0.

During the simulation, each step represents one minute. The thermostat compares the room temperature to the target and deadband, decides whether the HVAC should heat, cool or stand by, and the room temperature changes to match. Every step is saved in a history log. All user input is checked: invalid values are rejected, and settings only change when the input is valid.

## Project Structure

```
FinalProject_DigitalThermostat/
├── src/
│   ├── main.cpp            # menu loop, input helpers, run simulation, disturbance
│   ├── controller.h        # ThermostatController class (settings, control logic, history)
│   ├── hvac.h              # HVACSystem class and HVACState enum
│   ├── sensor.h            # Sensor class and temperature constants
│   ├── sensor.cpp          # room temperature model
│   ├── menu.h              # menu and input helper declarations
│   ├── tasks.h             # one function per menu task
│   ├── sim_run.cpp         # T6: control decision and one simulation step
│   ├── target_temp.cpp     # T2: set target temperature
│   ├── mode_deadband.cpp   # T3: set mode and deadband
│   ├── system_status.cpp   # T4: show system status
│   ├── system_reset.cpp    # T5: reset system
│   ├── history_log.cpp     # T9: view history log
│   └── thermostat_log.csv  # sample log output
├── tests/
│   └── test_sensor.cpp     # Sensor class tests (prints PASS/FAIL for each)
├── log_save.cpp            # T10: save log to file (in progress, not built yet)
├── logger.h                # Logger class for T10 (in progress)
└── README.md
```

## Setup

**Requirements**

- A C++ compiler that supports C++17 (g++ or clang++)

**Get the code**

```
git clone https://github.com/chloemccarrick/FinalProject_DigitalThermostat.git
cd FinalProject_DigitalThermostat
```

No third-party libraries or environment variables are needed.

## Input/Output Contract

**Input** (read from standard input, one value per line):

- A menu choice, integer from 0 to 8.
- Then, depending on the option:

| Option | Task | Input |
|---|---|---|
| 1 | Show system status | none |
| 2 | Set target temperature | target in °F, 50 to 90 |
| 3 | Set mode and deadband | mode 1–4 (1 = AUTO, 2 = HEAT, 3 = COOL, 4 = OFF), then deadband in °F, 0.5 to 5.0 |
| 4 | Run simulation | starting room temperature in °F, 32 to 110, then number of steps, 1 to 100 |
| 5 | Inject disturbance | temperature change in °F (e.g. 8 for a heat wave, -10 for an open window) |
| 6 | View history log | none |
| 7 | Save log to file | none (not implemented yet) |
| 8 | Reset system | y or n to confirm |
| 0 | Exit | none |

**Output** (written to standard output):

| Situation | Output |
|---|---|
| Menu choice is not a number | `Please enter a number from 0-8.` |
| Menu choice is a number outside 0–8 | `Invalid input` |
| Option 2/3 value out of range or not a number | `Please enter a number from <low> to <high>.` and asks again |
| 3 invalid tries in a row | `Too many invalid tries.` and returns to the menu, nothing changed |
| Valid target | `Target set to: <T> F` |
| Valid mode and deadband | `Mode set to <MODE>, deadband +/- <D> F` |
| Run simulation | one line per minute: minute, room temperature, HVAC state |
| History log with no steps yet | `No history yet. Run the simulation first (option 4).` |
| Reset confirmed / cancelled | `System reset to defaults` / `Reset cancelled` |

The program prints the menu again after every task and exits with `return 0` when the user enters 0.

**Control rules:**

- AUTO heats below `target - deadband` and cools above `target + deadband`. HEAT only heats, COOL only cools, OFF always stands by.
- Once the HVAC turns on, it keeps running until the room reaches the target, so it does not switch on and off every minute.

**Room temperature change per minute:**

| HVAC state | Change |
|---|---|
| HEATING | +0.5 °F |
| COOLING | −0.75 °F |
| STANDBY | −0.25 °F (heat loss) |

The room temperature always stays between 32 °F and 110 °F.

**Example 1** (option 2, then 75):

```
Choose an option: Target temperature (50-90 F): Target set to: 75.0 F
```

**Example 2** (option 4, starting at 65 F for 3 steps, default target 70 F):

```
Choose an option: Starting room temperature in F (32-110): Number of steps (1-100): Minute Temp (F) State
1      65.5     HEATING
2      66     HEATING
3      66.5     HEATING
```

**Example 3** (option 9):

```
Choose an option: Invalid input
```

## Build and Test

**Build**

```
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o build/thermostat
```

**Run**

```
./build/thermostat
```

**Run the sensor tests**

```
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_sensor.cpp src/sensor.cpp -o build/test_sensor
./build/test_sensor
```

Each test prints `PASS` or `FAIL`, followed by a total such as `12 passed, 0 failed`.

| Test | What it checks |
|---|---|
| Starting temperature | Sensor starts at 70 °F |
| Set and read back | Accepts 65 °F and reads it back |
| Out-of-range value | Rejects 200 °F and leaves the temperature unchanged |
| Limits | Accepts exactly 32 °F and 110 °F |
| Disturbance | +8 °F from 70 °F gives 78 °F |
| Disturbance clamp | +10 °F from 105 °F stops at 110 °F |
| Heating | Raises the temperature by 0.5 °F |
| Cooling | Lowers the temperature by 0.75 °F |
| Standby | Lowers the temperature by 0.25 °F |

## Limitations

- The simulation is simplified. Heating, cooling and heat loss change the temperature by fixed amounts each minute, and the outdoor temperature is not modeled.
- One step always equals one minute, and a single run is limited to 100 steps.
- The history log is only kept in memory and is cleared when the program exits or the system is reset.
- Run simulation and Inject disturbance give one try. Invalid input returns straight to the menu instead of asking again.
- The simulation output does not use a fixed number of decimal places until another option sets it (e.g. `66` instead of `66.0`).

## Pseudocode

```
START

CREATE Sensor at 70 F
CREATE HVACSystem in STANDBY
CREATE ThermostatController with target 70 F, deadband 1 F, mode AUTO

SET running = true

WHILE running
    DISPLAY menu
    READ choice
    IF choice is not a number
        DISPLAY "Please enter a number from 0-8."
        CONTINUE
    END IF

    SWITCH choice
        CASE 1: DISPLAY status
        CASE 2: READ target (50-90, 3 tries), SET target
        CASE 3: READ mode (1-4) and deadband (0.5-5.0), SET both only if both are valid
        CASE 4: RUN SIMULATION
        CASE 5: READ change, ADD change to room temperature (stay within 32-110)
        CASE 6: DISPLAY history table
        CASE 7: DISPLAY "not implemented yet"
        CASE 8: ASK y/n, IF yes RESET everything to defaults and clear history
        CASE 0: SET running = false
        DEFAULT: DISPLAY "Invalid input"
    END SWITCH
END WHILE

END PROGRAM

RUN SIMULATION:
    READ starting temperature (32-110) and number of steps (1-100)
    FOR each step
        IF mode allows heating AND (temp < target - deadband
                                    OR (already HEATING AND temp < target))
            state = HEATING
        ELSE IF mode allows cooling AND (temp > target + deadband
                                         OR (already COOLING AND temp > target))
            state = COOLING
        ELSE
            state = STANDBY
        END IF
        UPDATE room temperature based on state
        SAVE step, temperature, target, mode, state to history
        DISPLAY minute, temperature, state
    END FOR
```

## AI-Use Disclosure

AI (Claude) was used on this project to diagnose linker errors and to highlight pieces of code that the build was missing: the input validation helpers (`readInt`, `readDouble`, `readYesNo`) from problems stemming from merge errors. AI was used to help draft and format this README. 
