
#ifndef MONITOR_H
#define MONITOR_H

typedef struct {
    float value;
    const char *unit;
    int valid;
} Measurement;

typedef struct {
    const char *expected_unit;

    float warning_threshold;
    float critical_threshold;

    float minimum_valid_value;
    float maximum_valid_value;

} MonitorConfig;


typedef enum {
    NORMAL,
    WARNING,
    CRITICAL,
    SENSOR_FAULT,
    CONFIG_ERROR
} MonitorStatus;

MonitorStatus evaluate_measurement(
    Measurement measurement,
    MonitorConfig config
);
#endif
