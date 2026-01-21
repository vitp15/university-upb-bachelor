#include "functions.h"

/* Read data from binary file and stock them in sensor vector */
sensor* readVector(int nr, FILE *in) {
    sensor *sensors = calloc(nr, sizeof(*sensors));
    if (!sensors) {
        /* If memory allocation failed return NULL */
        return NULL;
    }
    for (int i = 0; i < nr; i++) {
        /* get sensor type from file */
        fread(&(sensors + i)->sensor_type,
                                        sizeof(enum sensor_type), 1, in);
        /* If sensor is type PMU read data for them
        if it's type is TireSensor read data for them */
        if ((sensors + i)->sensor_type == 1) {
            (sensors + i)->sensor_data = calloc(1,
                                            sizeof(power_management_unit));
            if (!(sensors + i)->sensor_data) {
                return NULL;
            }
            fread(&((power_management_unit*) ((sensors + i)->sensor_data))->voltage
                                                    , sizeof(float), 1, in);
            fread(&((power_management_unit*) ((sensors + i)->sensor_data))->current
                                                    , sizeof(float), 1, in);
            fread(&((power_management_unit*) ((sensors + i)->sensor_data))->power_consumption
                                                    , sizeof(float), 1, in);
            fread(&((power_management_unit*) ((sensors + i)->sensor_data))->energy_regen
                                                    , sizeof(int), 1, in);
            fread(&((power_management_unit*) ((sensors + i)->sensor_data))->energy_storage
                                                    , sizeof(int), 1, in);
        } else {
            (sensors + i)->sensor_data = calloc(1, sizeof(tire_sensor));
            if (!(sensors + i)->sensor_data) {
                return NULL;
            }
            fread(&((tire_sensor*) ((sensors + i)->sensor_data))->pressure
                                                    , sizeof(float), 1, in);
            fread(&((tire_sensor*) ((sensors + i)->sensor_data))->temperature
                                                    , sizeof(float), 1, in);
            fread(&((tire_sensor*) ((sensors + i)->sensor_data))->wear_level
                                                    , sizeof(int), 1, in);
            fread(&((tire_sensor*) ((sensors + i)->sensor_data))->performace_score
                                                    , sizeof(int), 1, in);
        }
        /* Read number of operations */
        fread(&(sensors + i)->nr_operations, sizeof(int), 1, in);
        /* Alloc memory for operations */
        (sensors + i)->operations_idxs = calloc((sensors + i)->nr_operations,
                                        sizeof(*(sensors + i)->operations_idxs));
        if (!((sensors + i)->operations_idxs)) {
            return NULL;
        }
        /* Read operations */
        fread((sensors + i)->operations_idxs, sizeof(int),
                                                (sensors + i)->nr_operations, in);
    }
    return sensors;
}

/* Function used in qsort to sort our sensor vector */
int cmpfunc(const void *a, const void *b) {
    return ((sensor*) b)->sensor_type - ((sensor*) a)->sensor_type;
}

/* Free all memory from our sensors vector */
void freeVector(sensor *sensors, int nr) {
    for (int i = 0; i < nr; i++) {
        free((sensors + i)->sensor_data);
        free((sensors + i)->operations_idxs);
    }
    free(sensors);
}
