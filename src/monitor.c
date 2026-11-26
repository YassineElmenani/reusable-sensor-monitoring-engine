
#include <string.h>
#include "monitor.h"

static int is_config_valid(MonitorConfig config)
{
    if (config.expected_unit == 0) {
        return 0;
    }

    if (config.warning_threshold >= config.critical_threshold) {
        return 0;
    }

    if (config.minimum_valid_value >= config.maximum_valid_value) {
        return 0;
    }

    if (config.warning_threshold < config.minimum_valid_value ||
        config.critical_threshold > config.maximum_valid_value) {
        return 0;
    }

    return 1;
}

MonitorStatus evaluate_measurement(
    Measurement measurement,
    MonitorConfig config
)
{
    if (!is_config_valid(config)) {
        return CONFIG_ERROR;
    }

    if (!measurement.valid || measurement.unit == 0) {
        return SENSOR_FAULT;
    }

    if (strcmp(measurement.unit, config.expected_unit) != 0) {
        return SENSOR_FAULT;
    }

    if (measurement.value < config.minimum_valid_value ||
        measurement.value > config.maximum_valid_value) {
        return SENSOR_FAULT;
    }

    if (measurement.value >= config.critical_threshold) {
        return CRITICAL;
    }

    if (measurement.value >= config.warning_threshold) {
        return WARNING;
    }

    return NORMAL;
}