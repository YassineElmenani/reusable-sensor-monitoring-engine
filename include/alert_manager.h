
#ifndef ALERT_MANAGER_H
#define ALERT_MANAGER_H

#include "monitor.h"

typedef struct {
    int notify_warning;
    int notify_critical;
    int notify_sensor_fault;
    int notify_config_error;
    int notify_recovery;
} AlertPolicy;

typedef struct {
    MonitorStatus previous_status;
    MonitorStatus current_status;
    Measurement measurement;
    int has_previous_status;
} AlertEvent;

typedef struct {
    AlertPolicy policy;
    MonitorStatus previous_status;
    int initialized;
} AlertManager;

void alert_manager_init(
    AlertManager *manager,
    AlertPolicy policy
);

int alert_manager_update(
    AlertManager *manager,
    MonitorStatus current_status,
    Measurement measurement,
    AlertEvent *event
);

#endif
