# Goodix GF3268 — USB Descriptor Analysis

## Objective

Identify and document the USB configuration, interface, and endpoint descriptors of the Goodix GF3268 fingerprint sensor (`27c6:55b4`) using a C-based libusb diagnostic utility.

## Test Environment

- **Laptop:** Lenovo IdeaPad Flex 5 15ITL05
- **Operating system:** Linux Mint
- **Kernel:** 7.0.0-42-generic (initial identification)
- **Programming language:** C11
- **USB library:** libusb 1.0

## Device Configuration

| Property | Value |
|---|---|
| Vendor ID | 0x27c6 |
| Product ID | 0x55b4 |
| USB version | 2.00 |
| Configurations | 1 |
| Interfaces | 1 |
| Interface class | 0xFF — vendor-specific |
| Alternate setting | 0 |
| Power requirement reported by USB descriptor | 100 mA |

## Endpoint Configuration

| Endpoint | Direction | Transfer type | Maximum packet size |
|---|---|---|---|
| 0x01 | OUT | Bulk | 512 bytes |
| 0x82 | IN | Bulk | 512 bytes |

## Findings

The Goodix GF3268 exposes a vendor-specific USB interface with two bulk endpoints.

Endpoint `0x01` provides a host-to-device communication path, while endpoint `0x82` provides a device-to-host communication path.

The USB descriptors identify the transport interface but do not document the proprietary command format, response structure, encryption requirements, or fingerprint-processing operations.

The absence of an interface-specific kernel driver does not prevent a user-space application from accessing the device through libusb.

## Next Steps

Investigate the existing Goodix driver implementation and design a modular USB communication interface for further development.

All initial experiments are limited to device enumeration and descriptor inspection. No firmware or persistent security settings are modified.