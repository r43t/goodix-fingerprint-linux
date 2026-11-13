# Goodix GF3268 Linux Fingerprint Driver Development

Experimental Linux userspace driver development and USB protocol investigation for the Goodix GF3268 fingerprint sensor (USB ID `27c6:55b4`), written in C.

## Project Overview

This project investigates communication with the Goodix GF3268 fingerprint sensor on Linux, with the long-term goal of developing or improving fingerprint reader support through libfprint.

Development is performed on a Lenovo IdeaPad Flex 5 15ITL05 running Linux Mint.

The initial implementation uses libusb to communicate with the device through the Linux USB subsystem.

**Status:** Early development — USB device discovery verified. Fingerprint capture, enrollment, and verification have not been implemented in this project.

## Hardware

| Component | Specification |
|---|---|
| Laptop | Lenovo IdeaPad Flex 5 15ITL05 |
| Fingerprint sensor | Goodix GF3268 |
| USB Vendor ID | `0x27c6` |
| USB Product ID | `0x55b4` |
| USB interface | Vendor-specific |
| OUT endpoint | `0x01` (Bulk) |
| IN endpoint | `0x82` (Bulk) |
| Maximum endpoint packet size | 512 bytes |

## Technologies

- C11
- libusb 1.0
- CMake
- GCC
- Linux USB subsystem
- Git and GitHub

## Build Instructions

On Ubuntu-based Linux distributions:

```bash
sudo apt install build-essential cmake pkg-config libusb-1.0-0-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Run the initial hardware probe:

```bash
sudo ./build/goodix_probe
```

Root access is used for initial hardware diagnostics. More restrictive USB permissions will be investigated later.

## Development Roadmap

- [x] Identify the fingerprint sensor and USB endpoints.
- [x] Implement and verify initial USB device discovery.
- [ ] Implement detailed USB descriptor inspection.
- [ ] Document device protocol and initialization sequence.
- [ ] Implement controlled device communication tests.
- [ ] Investigate fingerprint capture and image processing.
- [ ] Develop or improve libfprint integration.
- [ ] Test enrollment and verification.

## Safety

Experimental fingerprint device operations can affect persistent security settings or firmware. Initial tools are limited to hardware enumeration and read-only USB descriptor inspection.

Firmware flashing, security-key provisioning, and persistent device modifications are outside the initial scope.

## Related Projects

- [libfprint](https://gitlab.freedesktop.org/libfprint/libfprint)
- [Goodix 55b4 Milan driver](https://github.com/TheWeirdDev/libfprint-goodix55b4-milan)
- [libusb](https://github.com/libusb/libusb)

The existing Goodix community implementations are independent projects and will be credited when referenced or incorporated.