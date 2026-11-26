# Seatbelt Reminder System (FSM)

An embedded C++/Arduino implementation of an automotive seatbelt warning system modeled as a **Finite State Machine (FSM)**. The system uses non-blocking timing (`millis()`) to manage grace periods and intermittent alarm signaling without halting program execution.

## How It Works

The system transitions through five distinct states (`OFF`, `WAIT`, `CHECK`, `OKK`, `ALARM`):

1. **OFF:** Default idle state while the engine is off (`motorPin` is `LOW`).
2. **WAIT:** Triggered when the engine starts (`HIGH`). Gives the driver a **5-second** grace period (`5000 ms`) to fasten the seatbelt before checking.
3. **CHECK:** Evaluates the seatbelt sensor (`beltPin`). Moves to `OKK` if fastened, or `ALARM` if unfastened.
4. **OKK:** Normal driving state. If the seatbelt is unbuckled at any point while the engine is running, it immediately triggers `ALARM`.
5. **ALARM:** Toggles an active-low buzzer/LED every **200 ms** until the seatbelt is fastened or the engine is turned off.

## Pin Configuration

| Component | Pin | Mode | Logic |
| :--- | :---: | :--- | :--- |
| Engine / Ignition (`motorPin`) | `38` | `INPUT_PULLDOWN` | `HIGH` = Engine ON |
| Seatbelt Sensor (`beltPin`) | `39` | `INPUT_PULLDOWN` | `HIGH` = Fastened |
| Buzzer / LED (`alarmPin`) | `5` | `OUTPUT` | Active-LOW (`LOW` = Beep) |

## Serial Monitor Output
The current FSM state is logged via Serial (`9600 baud`) every `50 ms` for debugging and state tracking.
