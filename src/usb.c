
#include "goodix/usb.h"

#include <stdio.h>
#include <string.h>

/* Initialize libusb and reset connection state. */
int goodix_usb_init(GoodixUSB *usb)
{
    if (!usb)
        return LIBUSB_ERROR_INVALID_PARAM;

    memset(usb, 0, sizeof(*usb));

    int ret = libusb_init(&usb->context);

    if (ret != LIBUSB_SUCCESS) {
        fprintf(stderr,
                "[ERROR] libusb initialization: %s\n",
                libusb_error_name(ret));
        return ret;
    }

    printf("[INFO] libusb initialized\n");
    return LIBUSB_SUCCESS;
}

/* Open the sensor and verify its active configuration. */
int goodix_usb_open(GoodixUSB *usb)
{
    if (!usb || !usb->context || usb->handle)
        return LIBUSB_ERROR_INVALID_PARAM;

    usb->handle = libusb_open_device_with_vid_pid(
        usb->context,
        GOODIX_VENDOR_ID,
        GOODIX_PRODUCT_ID
    );

    if (!usb->handle) {
        fprintf(stderr,
                "[ERROR] Unable to open Goodix device\n"
                "        Check USB permissions and connection.\n");
        return LIBUSB_ERROR_NOT_FOUND;
    }

    int config = 0;
    int ret = libusb_get_configuration(
        usb->handle, &config);

    if (ret != LIBUSB_SUCCESS) {
        fprintf(stderr,
                "[ERROR] Reading configuration: %s\n",
                libusb_error_name(ret));
        libusb_close(usb->handle);
        usb->handle = NULL;
        return ret;
    }

    if (config != GOODIX_CONFIG) {
        fprintf(stderr,
                "[ERROR] Unexpected active configuration: %d\n",
                config);
        libusb_close(usb->handle);
        usb->handle = NULL;
        return LIBUSB_ERROR_NOT_FOUND;
    }

    printf("[INFO] Goodix device opened\n");
    printf("[INFO] Active USB configuration: %d\n",
           config);

    return LIBUSB_SUCCESS;
}

/* Claim interface 0 without detaching kernel drivers. */
int goodix_usb_claim(GoodixUSB *usb)
{
    if (!usb || !usb->handle)
        return LIBUSB_ERROR_INVALID_PARAM;

    if (usb->claimed)
        return LIBUSB_SUCCESS;

    int ret = libusb_kernel_driver_active(
        usb->handle, GOODIX_INTERFACE);

    if (ret == 1) {
        fprintf(stderr,
                "[ERROR] A kernel driver owns interface 0\n");
        return LIBUSB_ERROR_BUSY;
    }

    if (ret < 0 && ret != LIBUSB_ERROR_NOT_SUPPORTED) {
        fprintf(stderr,
                "[ERROR] Kernel driver check: %s\n",
                libusb_error_name(ret));
        return ret;
    }

    ret = libusb_claim_interface(
        usb->handle, GOODIX_INTERFACE);

    if (ret != LIBUSB_SUCCESS) {
        fprintf(stderr,
                "[ERROR] Claiming interface: %s\n",
                libusb_error_name(ret));
        return ret;
    }

    usb->claimed = true;
    printf("[INFO] Interface 0 claimed\n");

    return LIBUSB_SUCCESS;
}

/* Release all resources owned by the connection. */
void goodix_usb_cleanup(GoodixUSB *usb)
{
    if (!usb)
        return;

    if (usb->handle) {

        if (usb->claimed) {
            int ret = libusb_release_interface(
                usb->handle, GOODIX_INTERFACE);

            if (ret != LIBUSB_SUCCESS) {
                fprintf(stderr,
                        "[WARN] Releasing interface: %s\n",
                        libusb_error_name(ret));
            } else {
                printf("[INFO] Interface 0 released\n");
            }

            usb->claimed = false;
        }

        libusb_close(usb->handle);
        usb->handle = NULL;
        printf("[INFO] USB device closed\n");
    }

    if (usb->context) {
        libusb_exit(usb->context);
        usb->context = NULL;
        printf("[INFO] libusb context released\n");
    }
}