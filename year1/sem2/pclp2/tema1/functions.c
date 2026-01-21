#include "structs.h"
#include "functions.h"

/* Print data for each type of sensor */
void print(sensor *sensors, int nr, int index) {
    if (index < 0 || index >= nr) {
        printf("Index not in range!\n");
    } else if ((sensors + index)->sensor_type == 0) {
        printf("Tire Sensor\n");
        printf("Pressure: %.2f\n",
            ((tire_sensor*) (sensors + index)->sensor_data)->pressure);
        printf("Temperature: %.2f\n",
            ((tire_sensor*) (sensors + index)->sensor_data)->temperature);
        printf("Wear Level: %d%%\n",
            ((tire_sensor*) (sensors + index)->sensor_data)->wear_level);
        if (((tire_sensor*) (sensors + index)->sensor_data)->performace_score != 0) {
            printf("Performance Score: %d\n",
                ((tire_sensor*) (sensors + index)->sensor_data)->performace_score);
        } else {
            printf("Performance Score: Not Calculated\n");
        }
    } else {
        printf("Power Management Unit\n");
        printf("Voltage: %.2f\n",
            ((power_management_unit*) (sensors + index)->sensor_data)->voltage);
        printf("Current: %.2f\n",
            ((power_management_unit*) (sensors + index)->sensor_data)->current);
        printf("Power Consumption: %.2f\n",
            ((power_management_unit*) (sensors + index)->sensor_data)->power_consumption);
        printf("Energy Regen: %d%%\n",
            ((power_management_unit*) (sensors + index)->sensor_data)->energy_regen);
        printf("Energy Storage: %d%%\n",
            ((power_management_unit*) (sensors + index)->sensor_data)->energy_storage);
    }
}

/* Execute all operation for sensor at index ,,index" in our sensors vector */
void analyze(sensor *sensors, int nr, int index, void **operations) {
    if (index < 0 || index >= nr) {
        printf("Index not in range!\n");
    } else {
        for (int i = 0; i < (sensors + index)->nr_operations; i++) {
            int op = *((sensors + index)->operations_idxs + i);
            (*(((void (**)(void*)) operations) + op))((sensors + index)->sensor_data);
        }
    }
}

/* Verify conditions for each type of sensor and if 
they doesn't corespond remove this sensor from vector */
void clean(sensor **sensors, int *nr) {
    for (int i = 0; i < *nr; i++) {
        if ((*sensors + i)->sensor_type == 0) {
            if (((tire_sensor*) (*sensors + i)->sensor_data)->pressure < 19
            || ((tire_sensor*) (*sensors + i)->sensor_data)->pressure > 28
            || ((tire_sensor*) (*sensors + i)->sensor_data)->temperature < 0
            || ((tire_sensor*) (*sensors + i)->sensor_data)->temperature > 120
            || ((tire_sensor*) (*sensors + i)->sensor_data)->wear_level < 0
            || ((tire_sensor*) (*sensors + i)->sensor_data)->wear_level > 100) {
                removeSensor(sensors, nr, i);
                i--;
            }
        } else {
            if (((power_management_unit*) (*sensors + i)->sensor_data)->voltage < 10
            || ((power_management_unit*) (*sensors + i)->sensor_data)->voltage > 20
            || ((power_management_unit*) (*sensors + i)->sensor_data)->current < -100
            || ((power_management_unit*) (*sensors + i)->sensor_data)->current > 100
            || ((power_management_unit*) (*sensors + i)->sensor_data)->power_consumption < 0
            || ((power_management_unit*) (*sensors + i)->sensor_data)->power_consumption > 1000
            || ((power_management_unit*) (*sensors + i)->sensor_data)->energy_regen < 0
            || ((power_management_unit*) (*sensors + i)->sensor_data)->energy_regen > 100
            || ((power_management_unit*) (*sensors + i)->sensor_data)->energy_storage < 0
            || ((power_management_unit*) (*sensors + i)->sensor_data)->energy_storage > 100) {
                removeSensor(sensors, nr, i);
                i--;
            }
        }
    }
}

/* Free all sensor data for sensor from index given,
then move each element after it left by one position 
and then realloc memory for vector */
void removeSensor(sensor **sensors, int *nr, int index) {
    free((*sensors + index)->sensor_data);
    free((*sensors + index)->operations_idxs);
    for (int i = index; i < *nr - 1; i++) {
        *(*sensors + i) = *(*sensors + i + 1);
    }
    (*nr)--;
    sensor *new = (sensor*) realloc(*sensors, (*nr) * sizeof(**sensors));
    if (new) {
        *sensors = new;
    } else {
        // print("Error on realloc\n");
    }
}

