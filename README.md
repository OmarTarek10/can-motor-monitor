# Motor monitor over CAN

Two Tiva C microcontrollers watch a motor's temperature and remember its faults.

| Folder | What it does |
| --- | --- |
| `sensor/` | Reads the temperature and sends it over the CAN bus |
| `supervisor/` | Checks the readings, reacts to faults and reports to a PC |

Each controller regularly tells the other that it is alive. If the link drops, a sensor fails or the motor overheats, a fault code is saved to EEPROM so it survives a restart. The work is split into small tasks run by a time-based scheduler.

Open the `.ewp` file in each folder with IAR Embedded Workbench. Team project for the Automotive Embedded course at Ain Shams University, 2023. File headers name the authors.
