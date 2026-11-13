
#include <stdio.h>
#include <stdint.h>
#include <libusb-1.0/libusb.h>

#define GOODIX_VID 0x27c6
#define GOODIX_PID 0x55b4

static const char *transfer_type(uint8_t attributes)
{
    switch (attributes & LIBUSB_TRANSFER_TYPE_MASK) {
        case LIBUSB_TRANSFER_TYPE_CONTROL: return "Control";
        case LIBUSB_TRANSFER_TYPE_ISOCHRONOUS: return "Isochronous";
        case LIBUSB_TRANSFER_TYPE_BULK: return "Bulk";
        case LIBUSB_TRANSFER_TYPE_INTERRUPT: return "Interrupt";
        default: return "Unknown";
    }
}

static void print_endpoint(
    const struct libusb_endpoint_descriptor *ep)
{
    const char *direction =
        (ep->bEndpointAddress & LIBUSB_ENDPOINT_DIR_MASK)
        ? "IN" : "OUT";

    printf("      Endpoint: 0x%02x\n",
           ep->bEndpointAddress);
    printf("        Direction: %s\n", direction);
    printf("        Transfer type: %s\n",
           transfer_type(ep->bmAttributes));
    printf("        Max packet size: %u bytes\n",
           ep->wMaxPacketSize & 0x07ff);
    printf("        Interval: %u\n", ep->bInterval);
}

static void print_configuration(
    const struct libusb_config_descriptor *config)
{
    printf("\nConfiguration %u\n",
           config->bConfigurationValue);

    printf("  Interfaces: %u\n",
           config->bNumInterfaces);

    printf("  Max power: %u mA\n",
           config->MaxPower * 2);

    printf("  Attributes: 0x%02x\n",
           config->bmAttributes);

    for (int i = 0; i < config->bNumInterfaces; i++) {

        const struct libusb_interface *iface =
            &config->interface[i];

        for (int j = 0; j < iface->num_altsetting; j++) {

            const struct libusb_interface_descriptor *alt =
                &iface->altsetting[j];

            printf("\n  Interface %u (Alternate %u)\n",
                   alt->bInterfaceNumber,
                   alt->bAlternateSetting);

            printf("    Class: 0x%02x\n",
                   alt->bInterfaceClass);
            printf("    Subclass: 0x%02x\n",
                   alt->bInterfaceSubClass);
            printf("    Protocol: 0x%02x\n",
                   alt->bInterfaceProtocol);
            printf("    Endpoints: %u\n",
                   alt->bNumEndpoints);

            for (int k = 0; k < alt->bNumEndpoints; k++) {
                print_endpoint(&alt->endpoint[k]);
            }
        }
    }
}

int main(void)
{
    libusb_context *ctx = NULL;
    libusb_device **devices = NULL;
    int result = 1;
    int ret = libusb_init(&ctx);

    if (ret != LIBUSB_SUCCESS) {
        fprintf(stderr, "libusb init failed: %s\n",
                libusb_error_name(ret));
        return 1;
    }

    ssize_t count = libusb_get_device_list(ctx, &devices);

    if (count < 0) {
        fprintf(stderr, "Device enumeration failed: %s\n",
                libusb_error_name((int)count));
        goto cleanup;
    }

    for (ssize_t i = 0; i < count; i++) {

        struct libusb_device_descriptor desc;

        ret = libusb_get_device_descriptor(devices[i], &desc);
        if (ret != LIBUSB_SUCCESS)
            continue;

        if (desc.idVendor != GOODIX_VID ||
            desc.idProduct != GOODIX_PID)
            continue;

        printf("Goodix fingerprint sensor found!\n");
        printf("Vendor ID:  0x%04x\n", desc.idVendor);
        printf("Product ID: 0x%04x\n", desc.idProduct);
        printf("USB version: %x.%02x\n",
               desc.bcdUSB >> 8,
               desc.bcdUSB & 0xff);
        printf("Bus: %u\n",
               libusb_get_bus_number(devices[i]));
        printf("Address: %u\n",
               libusb_get_device_address(devices[i]));

        int all_ok = 1;

        for (int c = 0; c < desc.bNumConfigurations; c++) {

            struct libusb_config_descriptor *config = NULL;

            ret = libusb_get_config_descriptor(
                devices[i], c, &config);

            if (ret != LIBUSB_SUCCESS) {
                fprintf(stderr, "Configuration %d: %s\n",
                        c, libusb_error_name(ret));
                all_ok = 0;
                continue;
            }

            print_configuration(config);
            libusb_free_config_descriptor(config);
        }

        result = all_ok ? 0 : 1;
        goto cleanup;
    }

    fprintf(stderr, "Goodix sensor not found.\n");

cleanup:
    if (devices != NULL)
        libusb_free_device_list(devices, 1);

    libusb_exit(ctx);
    return result;
}