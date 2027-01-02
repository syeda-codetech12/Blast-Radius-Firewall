#ifndef DEVICE_H
#define DEVICE_H

#include "common.h"

int initialize_devices(Device devices[], int count);
int save_devices(const Device devices[], int count, const char *filename);
int load_devices(Device devices[], int capacity, const char *filename);
int find_device_by_id(const Device devices[], int count, int device_id);

#endif
