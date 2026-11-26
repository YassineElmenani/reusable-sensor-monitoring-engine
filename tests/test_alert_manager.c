
#include <stdio.h>
#include <string.h>
#include "alert_manager.h"

int tests_passed = 0;
int tests_failed = 0;

void run_test(const char *name, int condition)
{
    if (condition) {
        printf("[PASS] %s\n", name);
        tests_passed++;
    } else {
        printf("[FAIL] %s\n", name);
        tests_failed++;
    }
}

int main(void)
{
    AlertPolicy policy = {1, 1, 1, 1, 1};

    AlertManager manager;
    AlertEvent event;

    int generated;

    // TEST 1: First NORMAL reading
    alert_manager_init(&manager, policy);

    generated = alert_manager_update(
        &manager,
        NORMAL,
        (Measurement){25.0f, "C", 1},
        &event
    );

    run_test("First NORMAL generates no alert",
             generated == 0 &&
             manager.initialized == 1 &&
             manager.previous_status == NORMAL);


    // TEST 2: First WARNING reading
    alert_manager_init(&manager, policy);

    generated = alert_manager_update(
        &manager,
        WARNING,
        (Measurement){40.0f, "C", 1},
        &event
    );

    run_test("First WARNING generates alert",
             generated == 1 &&
             event.current_status == WARNING);


    // TEST 3: Initial event has no real previous status
    run_test("Initial alert has no previous status",
             event.has_previous_status == 0 &&
             event.previous_status == NORMAL);


    // TEST 4: Repeated WARNING
    generated = alert_manager_update(
        &manager,
        WARNING,
        (Measurement){45.0f, "C", 1},
        &event
    );

    run_test("Repeated WARNING generates no alert",
             generated == 0);


    // TEST 5: WARNING -> CRITICAL
    generated = alert_manager_update(
        &manager,
        CRITICAL,
        (Measurement){60.0f, "C", 1},
        &event
    );

    run_test("WARNING to CRITICAL generates alert",
             generated == 1 &&
             event.previous_status == WARNING &&
             event.current_status == CRITICAL &&
             event.has_previous_status == 1);


    // TEST 6: CRITICAL -> NORMAL (Recovery)
    generated = alert_manager_update(
        &manager,
        NORMAL,
        (Measurement){30.0f, "C", 1},
        &event
    );

    run_test("Recovery generates alert",
             generated == 1 &&
             event.previous_status == CRITICAL &&
             event.current_status == NORMAL);


    // TEST 7: Disabled WARNING policy
    AlertPolicy restricted_policy = {0, 1, 1, 1, 1};

    alert_manager_init(&manager, restricted_policy);

    generated = alert_manager_update(
        &manager,
        WARNING,
        (Measurement){45.0f, "C", 1},
        &event
    );

    int warning_state_saved =
        manager.previous_status == WARNING &&
        manager.initialized == 1;

    int warning_suppressed = (generated == 0);


    // The next transition must still detect WARNING -> CRITICAL
    generated = alert_manager_update(
        &manager,
        CRITICAL,
        (Measurement){75.0f, "C", 1},
        &event
    );

    run_test("Disabled WARNING still updates manager state",
             warning_suppressed &&
             warning_state_saved &&
             generated == 1 &&
             event.previous_status == WARNING &&
             event.current_status == CRITICAL);


    // TEST 8: Repeated SENSOR_FAULT
    alert_manager_init(&manager, policy);

    int first_fault = alert_manager_update(
        &manager,
        SENSOR_FAULT,
        (Measurement){45.0f, "C", 0},
        &event
    );

    int second_fault = alert_manager_update(
        &manager,
        SENSOR_FAULT,
        (Measurement){50.0f, "C", 0},
        &event
    );

    run_test("Repeated SENSOR_FAULT is suppressed",
             first_fault == 1 &&
             second_fault == 0);


    printf("\n=== ALERT MANAGER TEST SUMMARY ===\n");
    printf("Passed: %d\n", tests_passed);
    printf("Failed: %d\n", tests_failed);

    return tests_failed == 0 ? 0 : 1;
}
