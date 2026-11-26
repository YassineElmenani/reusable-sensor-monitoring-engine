
#include "alert_manager.h"

static int should_notify(
    MonitorStatus previous,
    MonitorStatus current,
    AlertPolicy policy,
    int initialized
)
{
    if (!initialized) {
        switch (current) {
            case WARNING:
                return policy.notify_warning;

            case CRITICAL:
                return policy.notify_critical;

            case SENSOR_FAULT:
                return policy.notify_sensor_fault;

            case CONFIG_ERROR:
                return policy.notify_config_error;

            default:
                return 0;
        }
    }

    if (previous == current) {
        return 0;
    }

    switch (current) {
        case WARNING:
            return policy.notify_warning;

        case CRITICAL:
            return policy.notify_critical;

        case SENSOR_FAULT:
            return policy.notify_sensor_fault;

        case CONFIG_ERROR:
            return policy.notify_config_error;

        case NORMAL:
            return policy.notify_recovery;

        default:
            return 0;
    }
}

void alert_manager_init(
    AlertManager *manager,
    AlertPolicy policy
)
{
    if (manager == 0) {
        return;
    }

    manager->policy = policy;
    manager->previous_status = NORMAL;
    manager->initialized = 0;
}

int alert_manager_update(
    AlertManager *manager,
    MonitorStatus current_status,
    Measurement measurement,
    AlertEvent *event
)
{
    int generate_alert;

    if (manager == 0 || event == 0) {
        return 0;
    }

    generate_alert = should_notify(
        manager->previous_status,
        current_status,
        manager->policy,
        manager->initialized
    );

    if (generate_alert) {
        event->previous_status = manager->previous_status;
        event->current_status = current_status;
        event->measurement = measurement;
        event->has_previous_status = manager->initialized;
    }

    manager->previous_status = current_status;
    manager->initialized = 1;

    return generate_alert;
}
