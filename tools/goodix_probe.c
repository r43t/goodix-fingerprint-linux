
#include <stdio.h>
#include <libusb-1.0/libusb.h>

#define GOODIX_VID 0x27c6
#define GOODIX_PID 0x55b4

int main(void)
{
    libusb_context *ctx = NULL;
    libusb_device_handle *handle = NULL;
    struct libusb_device_descriptor desc;

    int ret = libusb_init(&ctx);
    if (ret != LIBUSB_SUCCESS) {
        fprintf(stderr, "libusb initialization failed: %s\n",
                libusb_error_name(ret));
        return 1;
    }

    handle = libusb_open_device_with_vid_pid(
        ctx, GOODIX_VID, GOODIX_PID
    );

    if (!handle) {
        fprintf(stderr, "Unable to open Goodix sensor.\n");
        libusb_exit(ctx);
        return 1;
    }

    libusb_device *device = libusb_get_device(handle);

    ret = libusb_get_device_descriptor(device, &desc);

    if (ret == LIBUSB_SUCCESS) {
        printf("Goodix fingerprint sensor found!\n");
        printf("Vendor ID:  %04x\n", desc.idVendor);
        printf("Product ID: %04x\n", desc.idProduct);
        printf("USB version: %x.%02x\n",
               desc.bcdUSB >> 8, desc.bcdUSB & 0xff);
        printf("Configurations: %u\n",
               desc.bNumConfigurations);
    } else {
        fprintf(stderr, "Descriptor read failed: %s\n",
                libusb_error_name(ret));
    }

    libusb_close(handle);
    libusb_exit(ctx);

    return ret == LIBUSB_SUCCESS ? 0 : 1;
}
