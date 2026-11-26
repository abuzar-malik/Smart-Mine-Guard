# Hardware documentation

The original project report (printed page 35) contains this circuit illustration:

![Original circuit illustration](../assets/circuit-diagram.png)

This figure is retained for historical documentation. It mislabels the gas sensor as DHT11 and is not a verified pin-level wiring schematic. Use the firmware pin definitions as a reference, not as a complete electrical design.

- Confirm the actual ESP32 board and sensor module pinouts before bench use.
- The ESP32 uses 3.3 V logic; ensure the MQ-135 analog output is limited to an appropriate ESP32 ADC input voltage using a correctly designed interface. Never connect a 5 V signal directly to the ESP32.
- Check I2C pull-up voltages and use suitable level shifting where necessary for the LCD module.
- Verify buzzer current and use an appropriate driver if needed, rather than exceeding GPIO ratings.
- Check power supply capacity and common ground; do not modify mains wiring.
- The helmet is an academic demonstration and is not certified protective equipment. Do not use in mines or explosive atmospheres.
