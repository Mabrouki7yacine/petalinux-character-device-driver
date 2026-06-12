# Character Device Driver on PetaLinux 2019.1

This project builds and tests a simple Linux character device driver on a Zynq board using PetaLinux 2019.1.

The development environment used here is Ubuntu 18.04 running inside a Docker container. PetaLinux tools must already be installed before building the kernel module.

## Files

### `char_dev.c`

Kernel module that registers a static character device:

- Device name: `chardev`
- Major number: `200`
- Implements `open`, `read`, `write`, and `release`
- Uses `copy_from_user()` to receive data from user space
- Uses `copy_to_user()` to send data back to user space
- Stores the last written data in a kernel buffer

A device node must be created manually under `/dev` before the application can access the driver.

### `char_dev_app.c`

User-space test application for the driver.

Usage:

```bash
./char_dev_app <device_file> 1
./char_dev_app <device_file> 2 <data>
```

Modes:

- `1`: read from the device
- `2`: write data to the device

Example:

```bash
./char_dev_app /dev/chardev 2 hello
./char_dev_app /dev/chardev 1
```

## Build Environment

Enter the Ubuntu 18.04 Docker container and source PetaLinux:

```bash
source /opt/pkg/petalinux/2019.1/settings.sh
```

Install the ARM cross-compiler:

```bash
sudo apt update
sudo apt install -y gcc-arm-linux-gnueabihf binutils-arm-linux-gnueabihf
```

Check the compiler:

```bash
which arm-linux-gnueabihf-gcc
arm-linux-gnueabihf-gcc --version
```

## Makefile

The kernel build directory must point to the prepared PetaLinux kernel build directory.

Example:

```makefile
KERN_DIR := /home/yacine/petalinux_projects/starlite_zynq7010/build/tmp/work/plnx_zynq7-xilinx-linux-gnueabi/linux-xlnx/4.19-xilinx-v2019.1+gitAUTOINC+9811303824-r0/linux-plnx_zynq7-standard-build

obj-m := char_dev.o

all:
	$(MAKE) ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- -C $(KERN_DIR) M=$(CURDIR) modules

clean:
	$(MAKE) ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- -C $(KERN_DIR) M=$(CURDIR) clean
```

The command lines under `all:` and `clean:` must start with a real tab.

## Build the Kernel Module

From the directory containing `char_dev.c` and the `Makefile`:

```bash
make clean
make
```

Expected output:

```text
char_dev.ko
```

## Build the Test Application

```bash
arm-linux-gnueabihf-gcc char_dev_app.c -o char_dev_app
```

Expected output:

```text
char_dev_app
```

Check both files:

```bash
ls -lh char_dev.ko char_dev_app
file char_dev.ko char_dev_app
```

## Connect to the Board

Connect the PS Ethernet port of the board to the router.

Find the board IP address from the router interface, serial console, or the board terminal.

Test SSH:

```bash
ssh root@X.X.X.X
```

If the SSH client rejects the old board key type, use:

```bash
ssh -oHostKeyAlgorithms=+ssh-rsa -oPubkeyAcceptedAlgorithms=+ssh-rsa root@X.X.X.X
```

## Prepare the Module Directory on the Board

On the board:

```bash
cd /lib/modules
mkdir -p 4.19.0-xilinx
```

## Copy Files to the Board

From Ubuntu 18.04, in the directory containing `char_dev_app` and `char_dev.ko`:

```bash
scp char_dev_app char_dev.ko root@X.X.X.X:/lib/modules/4.19.0-xilinx/
```

If SCP fails because of old SSH support on the board, use:

```bash
scp -O \
  -oHostKeyAlgorithms=+ssh-rsa \
  -oPubkeyAcceptedAlgorithms=+ssh-rsa \
  char_dev_app char_dev.ko \
  root@X.X.X.X:/lib/modules/4.19.0-xilinx/
```

The root filesystem already has SSH enabled, so SCP can be used directly once the board is reachable on the network.

## Load the Driver

On the board:

```bash
cd /lib/modules/4.19.0-xilinx
insmod char_dev.ko
```

Check that the module is loaded:

```bash
lsmod
```

Check that the character device is registered:

```bash
cat /proc/devices | grep chardev
```

Expected result should include major number `200`.

## Create the Device Node

After the driver is loaded, create the device node under `/dev`:

```bash
mknod /dev/chardev c 200 0
```

Check it:

```bash
ls -l /dev/chardev
```

Expected format:

```text
crw-r--r--    1 root     root      200,   0 /dev/chardev
```

## Run the Test Application

Write data:

```bash
./char_dev_app /dev/chardev 2 hello
```

Read data:

```bash
./char_dev_app /dev/chardev 1
```

Check kernel messages:

```bash
dmesg | tail
```

## Unload the Driver

```bash
rmmod char_dev
```

Check:

```bash
lsmod
```

## Notes

- Module file: `char_dev.ko`
- Test application: `char_dev_app`
- Device node: `/dev/chardev`
- Driver major number: `200`
- Target kernel directory on board: `/lib/modules/4.19.0-xilinx`
- Replace `X.X.X.X` with the board IP address.
