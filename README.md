# Custom Kernel LED Driver

Simple Linux platform driver that controls one GPIO LED defined in Device Tree.

The driver matches:
- `compatible = "mycompany,my-leds"`

It expects the LED GPIO to be defined in the first child node of that matched node (for example `custom_leds/my_led`).

## Features

- Set LED initial state with module parameter
- Optional blinking via delayed workqueue
- Device Tree based GPIO lookup from nested child node

## Files

- `main.c` - driver implementation
- `Makefile` - out-of-tree module build
- `Kconfig` - kernel config entry
- `bcm2837-rpi-3-b.dts` - example Device Tree with custom LED node

## Device Tree layout expected by the driver

The driver binds to the parent node and reads `gpios` from the first child node.

Example:

```dts
/ {
    custom_leds {
        compatible = "mycompany,my-leds";

        my_led {
            gpios = <&gpio 21 0>;
            default-state = "off";
        };
    };
};
```

## Build

Use your module Makefile as usual:

```bash
make
```

If cross-compiling for Raspberry Pi/Buildroot, ensure you build against the target kernel tree and toolchain used for that kernel.

## Load and test

Insert module with parameters:

```bash
sudo insmod custom_kernel_led_driver.ko turn_on=1 interval=0
```

- `turn_on=1` sets steady ON when `interval=0`
- `interval=N` (seconds, `N > 0`) enables blinking

Check logs:

```bash
dmesg | tail -n 30
```

Remove module:

```bash
sudo rmmod custom_kernel_led_driver
```

## Module parameters

- `turn_on` (bool, default: `0`): initial steady state
- `interval` (int, default: `0`): blink interval in seconds
  - `0` = steady mode
  - `< 0` is clamped to `0`

## Troubleshooting

- If probe fails with missing child LED node, verify your Device Tree has a child under the node with `compatible = "mycompany,my-leds"`.
- If GPIO is not found, verify `gpios` exists in that child node and pinctrl is configured for the selected pin.
- If build fails with header/toolchain mismatch, use the same cross-compiler and kernel headers that built the running kernel.
