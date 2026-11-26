
#include <stdio.h>
#include "alert_manager.h"

const char *status_to_string(MonitorStatus status)
{
    switch (status) {
        case NORMAL:
            return "NORMAL";

        case WARNING:
            return "WARNING";

        case CRITICAL:
            return "CRITICAL";

        case SENSOR_FAULT:
            return "SENSOR_FAULT";

        case CONFIG_ERROR:
            return "CONFIG_ERROR";

        default:
            return "UNKNOWN";
    }
}

int main(void)
{
    // 1. Monitoring configuration
    MonitorConfig temperature_config = {
        "C",
        40.0f,
        60.0f,
        -40.0f,
        125.0f
    };

    // 2. Notification policy
    AlertPolicy policy = {
        1, 1, 1, 1, 1
    };

    // 3. Initialize Alert Manager
    AlertManager manager;
    alert_manager_init(&manager, policy);

    // 4. Example measurements
    Measurement readings[] = {
        {25.0f, "C", 1},
        {40.0f, "C", 1},
        {45.0f, "C", 1},
        {60.0f, "C", 1},
        {75.0f, "C", 1},
        {45.0f, "C", 0},
        {45.0f, "F", 1}
    };

    int count = sizeof(readings) / sizeof(readings[0]);

    printf("=== MONITORING SYSTEM ===\n\n");

    // 5. Process measurements
    for (int i = 0; i < count; i++) {

        // Evaluate the measurement
        MonitorStatus status = evaluate_measurement(
            readings[i],
            temperature_config
        );

        printf("Reading: %.1f %s | Status: %s\n",
               readings[i].value,
               readings[i].unit,
               status_to_string(status));

        // Check whether an alert should be generated
        AlertEvent event;

        int alert_generated = alert_manager_update(
            &manager,
            status,
            readings[i],
            &event
        );

        // Process the generated event
        if (alert_generated) {

            printf("  [ALERT GENERATED]\n");

            if (event.has_previous_status) {
                printf("  Transition: %s -> %s\n",
                       status_to_string(event.previous_status),
                       status_to_string(event.current_status));
            } else {
                printf("  Initial alert status: %s\n",
                       status_to_string(event.current_status));
            }

            printf("  Measurement: %.1f %s\n",
                   event.measurement.value,
                   event.measurement.unit);
        }
        else {
            printf("  No alert generated\n");
        }

        printf("\n");
    }

    return 0;
}
