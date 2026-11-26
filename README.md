# Reusable Sensor Monitoring Engine in C

A small, modular C component for validating numeric measurements, classifying operating conditions, and generating alert events when monitoring states change. It is designed to be integrated into embedded-system applications that acquire sensor data.

## Project idea

Different embedded applications often need the same monitoring logic: check incoming measurements, validate their units and acceptable ranges, classify the operating condition, and decide whether a change should generate an alert.

This project separates that reusable logic from sensor-specific acquisition. An integrating application supplies a `Measurement` and a `MonitorConfig`; the monitoring engine evaluates the input without needing to know which sensor or hardware produced it.

## Current capabilities

- Configurable expected unit, warning threshold, critical threshold, and acceptable measurement range.
- Validation of configuration consistency.
- Measurement validity, unit, finite-value, and range checks.
- Status classification: `NORMAL`, `WARNING`, `CRITICAL`, `SENSOR_FAULT`, and `CONFIG_ERROR`.
- Separate alert policy for warning, critical, sensor-fault, configuration-error, and recovery notifications.
- Transition-based alert generation, suppressing repeated alerts while the status remains unchanged.
- `AlertEvent` data containing the previous status, current status, and associated measurement when an alert is generated.
- Standalone test programs for the monitoring engine and alert manager.

## Architecture

```text
Application / sensor driver
          |
          | Measurement + MonitorConfig
          v
   Monitoring Engine
   evaluate_measurement()
          |
          | MonitorStatus
          v
     Alert Manager
   alert_manager_update()
          |
          | AlertEvent (when generated)
          v
Application-specific response
```

### Modules

| File | Responsibility |
|---|---|
| `include/monitor.h` | Measurement, configuration, status types, and monitoring API |
| `src/monitor.c` | Configuration and measurement validation; status classification |
| `include/alert_manager.h` | Alert policy, alert event, manager state, and alert API |
| `src/alert_manager.c` | Status-transition detection and alert-event preparation |
| `src/main.c` | Demonstration that connects the monitoring engine and alert manager |
| `tests/test_monitor.c` | Tests for measurement evaluation and configuration validation |
| `tests/test_alert_manager.c` | Tests for alert generation and state transitions |

## Build and run

The examples below use GCC from PowerShell on Windows. Run them from the project root.

### Build and run the integrated demonstration

```powershell
gcc -std=c99 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/monitor.c src/alert_manager.c -o monitor.exe
./monitor.exe
```

### Run monitoring-engine tests

```powershell
gcc -std=c99 -Wall -Wextra -Wpedantic -Iinclude tests/test_monitor.c src/monitor.c -o test_monitor.exe
./test_monitor.exe
```

### Run alert-manager tests

```powershell
gcc -std=c99 -Wall -Wextra -Wpedantic -Iinclude tests/test_alert_manager.c src/alert_manager.c -o test_alert_manager.exe
./test_alert_manager.exe
```

The test programs return exit code `0` when all tests pass and a non-zero code when a test fails.

## Basic integration

An application first configures the accepted measurement range and thresholds, then initializes an alert manager. For each acquired measurement, it evaluates the measurement and passes the resulting status to the alert manager.

```c
MonitorConfig config = {
    "C",       /* expected unit */
    40.0f,     /* warning threshold */
    60.0f,     /* critical threshold */
    -40.0f,    /* minimum accepted value */
    125.0f     /* maximum accepted value */
};

AlertPolicy policy = {1, 1, 1, 1, 1};
AlertManager manager;
alert_manager_init(&manager, policy);

/* Replace this example with a reading supplied by the application or sensor driver. */
Measurement reading = {45.0f, "C", 1};
MonitorStatus status = evaluate_measurement(reading, config);

AlertEvent event;
int alert_generated = alert_manager_update(
    &manager, status, reading, &event
);

if (alert_generated) {
    /* The application decides how to handle the event. */
}
```

Create and initialize a separate `AlertManager` instance for each independently monitored status stream. Each instance remembers one previous status.

## Scope and limitations

This repository contains the reusable monitoring and alert-management logic. The demonstration in `src/main.c` uses predefined example measurements. It does **not** currently include microcontroller-specific firmware, physical sensor drivers, ADC/I²C/SPI acquisition, or hardware testing.

The alert manager prepares an `AlertEvent`; it does not itself send an email, publish a network message, activate a buzzer, or drive an LED. Those actions belong to the application that integrates this component.

The current alert policy is based on changes in the classified status. A change in the underlying fault cause that remains within the same status (for example, one `SENSOR_FAULT` reason changing to another) does not generate a second alert.

## Test coverage

The current test programs contain 25 test scenarios: 17 for the monitoring engine and 8 for the alert manager. They cover normal and boundary values, invalid measurements and units, invalid configurations, non-finite floating-point values, first readings, repeated states, status transitions, recovery, and disabled notification policies.
