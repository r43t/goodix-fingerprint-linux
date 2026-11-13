
#include <stdio.h>
#include <libusb-1.0/libusb.h>

#include "goodix/usb.h"

int main(void)
{
    GoodixUSB usb = {0};
    int ret;

    printf("=== Goodix USB Connection Test ===\n");

    ret = goodix_usb_init(&usb);
    if (ret != LIBUSB_SUCCESS)
        return 1;

    ret = goodix_usb_open(&usb);
    if (ret != LIBUSB_SUCCESS)
        goto cleanup;

    ret = goodix_usb_claim(&usb);
    if (ret != LIBUSB_SUCCESS)
        goto cleanup;

    printf("[PASS] USB interface is accessible\n");

cleanup:
    goodix_usb_cleanup(&usb);

    if (ret == LIBUSB_SUCCESS) {
        printf("[PASS] Connection test complete\n");
        return 0;
    }

    printf("[FAIL] Connection test failed: %s\n",
           libusb_error_name(ret));
    return 1;
}