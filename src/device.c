#include <stdio.h>
#include "../include/device.h"

int initialize_devices(Device devices[], int count) {
    if (!devices || count <= 0 || count > MAX_DEVICES) return -1;
    for (int i = 0; i < count; i++) {
        devices[i].device_id = i + 1;
        devices[i].department_id = (i % 10) + 1;
        devices[i].device_type = (DeviceType)(i % 3);
        devices[i].criticality = (Criticality)(i % 4);
        devices[i].active = 1;
    }
    return count;
}
int save_devices(const Device devices[], int count, const char *filename) {
    if (!devices || count < 0 || !filename) return -1;
    FILE *f = fopen(filename, "wb");
    if (!f) return -1;
    int ok = (count == 0) || (fwrite(devices, sizeof(Device), count, f) == (size_t)count);
    fclose(f);
    return ok ? 0 : -1;
}
int load_devices(Device devices[], int capacity, const char *filename) {
    if (!devices || capacity <= 0 || !filename) return -1;
    FILE *f = fopen(filename, "rb");
    if (!f) return -1;
    int n = (int)fread(devices, sizeof(Device), capacity, f);
    fclose(f);
    return n;
}
int find_device_by_id(const Device devices[], int count, int device_id) {
    if (!devices || count <= 0) return -1;
    for (int i = 0; i < count; i++)
        if (devices[i].device_id == device_id) return i;
    return -1;
} 