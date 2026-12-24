#ifndef DEVICE_H
#define DEVICE_H

typedef enum {
	DEVICE_ALL,
	DEVICE_SERIAL,
	DEVICE_VGA,
	DEVICE_PS2,
	DEVICE_MAX // this is for internal use only
} device_t;

#endif
