
#ifndef GOODIX_USB_H
#define GOODIX_USB_H

#include <stdbool.h>
#include <libusb-1.0/libusb.h>

#define GOODIX_VENDOR_ID  0x27c6
#define GOODIX_PRODUCT_ID 0x55b4

#define GOODIX_INTERFACE  0
#define GOODIX_CONFIG     1

#define GOODIX_EP_OUT     0x01
#define GOODIX_EP_IN      0x82

typedef struct {
    libusb_context *context;
    libusb_device_handle *handle;
    bool claimed;
} GoodixUSB;

/* Initialize the libusb context. */
int goodix_usb_init(GoodixUSB *usb);

/* Open and verify the Goodix device. */
int goodix_usb_open(GoodixUSB *usb);

/* Claim the fingerprint reader's USB interface. */
int goodix_usb_claim(GoodixUSB *usb);

/* Release the interface, device, and context. */
void goodix_usb_cleanup(GoodixUSB *usb);

#endif