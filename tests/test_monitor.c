
#include <stdio.h>
#include "monitor.h"

int tests_passed = 0;
int tests_failed = 0;

const char *status_to_string(MonitorStatus status)
{
    switch (status) {
        case NORMAL:       return "NORMAL";
        case WARNING:      return "WARNING";
        case CRITICAL:     return "CRITICAL";
        case SENSOR_FAULT: return "SENSOR_FAULT";
        case CONFIG_ERROR: return "CONFIG_ERROR";
        default:           return "UNKNOWN";
    }
}

void run_test(
    const char *test_name,
    Measurement measurement,
    MonitorConfig config,
    MonitorStatus expected
)
{
    MonitorStatus actual = evaluate_measurement(measurement, config);

    if (actual == expected) {
        printf("[PASS] %s\n", test_name);
        tests_passed++;
    } else {
        printf("[FAIL] %s | Expected: %s | Actual: %s\n",
               test_name,
               status_to_string(expected),
               status_to_string(actual));
        tests_failed++;
    }
}

int main(void)
{
    MonitorConfig temperature_config = {
    "C",
    40.0f,
    60.0f,
    -40.0f,
    125.0f
};

    printf("=== MONITORING ENGINE TESTS ===\n\n");

    run_test("Normal measurement",
             (Measurement){25.0f, "C", 1},
             temperature_config, NORMAL);

    run_test("Warning threshold boundary",
             (Measurement){40.0f, "C", 1},
             temperature_config, WARNING);

    run_test("Critical threshold boundary",
             (Measurement){60.0f, "C", 1},
             temperature_config, CRITICAL);

    run_test("Invalid measurement",
             (Measurement){45.0f, "C", 0},
             temperature_config, SENSOR_FAULT);

    run_test("Incorrect measurement unit",
             (Measurement){45.0f, "F", 1},
             temperature_config, SENSOR_FAULT);

    MonitorConfig invalid_config = {
    "C",
    60.0f,
    40.0f,
    -40.0f,
    125.0f
};
    run_test("Invalid configuration",
             (Measurement){25.0f, "C", 1},
             invalid_config, CONFIG_ERROR);
    // Test 7: Warning range
    run_test("Warning range",
         (Measurement){45.0f, "C", 1},
         temperature_config, WARNING);

// Test 8: Critical range
    run_test("Critical range",
         (Measurement){75.0f, "C", 1},
         temperature_config, CRITICAL);

// Test 9: Equal warning and critical thresholds
  MonitorConfig equal_thresholds = {
    "C",
    40.0f,
    40.0f,
    -40.0f,
    125.0f
}; 
 run_test("Equal thresholds",
         (Measurement){25.0f, "C", 1},
         equal_thresholds, CONFIG_ERROR);   
// Test 10: Below minimum valid value
run_test("Below minimum valid value",
         (Measurement){-41.0f, "C", 1},
         temperature_config, SENSOR_FAULT);

// Test 11: At minimum valid value
run_test("At minimum valid value",
         (Measurement){-40.0f, "C", 1},
         temperature_config, NORMAL);

// Test 12: At maximum valid value
run_test("At maximum valid value",
         (Measurement){125.0f, "C", 1},
         temperature_config, CRITICAL);

// Test 13: Above maximum valid value
run_test("Above maximum valid value",
         (Measurement){126.0f, "C", 1},
         temperature_config, SENSOR_FAULT);
      
         
      // Test 14: Invalid plausibility range
MonitorConfig invalid_range = {
    "C",
    40.0f,
    60.0f,
    125.0f,
    -40.0f
};

run_test("Invalid plausibility range",
         (Measurement){25.0f, "C", 1},
         invalid_range, CONFIG_ERROR);   

    printf("\n=== TEST SUMMARY ===\n");
    printf("Passed: %d\n", tests_passed);
    printf("Failed: %d\n", tests_failed);

    return tests_failed == 0 ? 0 : 1;
}
