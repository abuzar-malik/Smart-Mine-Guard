# Firmware provenance and changes

The Arduino sketch is a reconstruction/adaptation of Appendix A (PDF pages 53–56 / printed pages 45–48), not an independently supplied original .ino file.

Changes made for repository preparation:

- Restored the missing `);` in the first SOS delay statement and repaired line-wrapped strings from the PDF.
- Normalized garbled symbols in Bluetooth messages to plain text.
- Replaced misleading ppm labels with a relative gas index and removed unsupported gas-species guesses. The original raw ADC mapping and threshold are retained.
- Added a simple DHT read-error indication and included it in the buzzer alert logic; this is not a verified fail-safe implementation.
- Retained the ESP32 implementation and the 95% humidity threshold in Appendix A. The report's algorithm/working section instead mentions Arduino Uno and 90% humidity. The ESP32 firmware is the basis here.

No firmware compilation, electrical verification or physical hardware testing was performed during this repository preparation. Verify the sketch against the team's original code and hardware before bench use. The 2-second delay is not a fixed sampling period because the SOS routine blocks the loop.
