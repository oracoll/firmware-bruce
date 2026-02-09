# Bruce Dual-ESP32 Flashing Instructions

This guide explains how to flash the Master (CYD) and Slave (Hardware Controller) firmwares in the Dual-ESP32 architecture.

## 1. Flash the Master (CYD)

The Master runs the UI and logic. It is part of the main Bruce project.

1.  Open the **root** folder of the Bruce repository in VS Code.
2.  Open the **PlatformIO** sidebar (the Ant icon).
3.  Under **Project Tasks**, look for the environment named `CYD-Master`.
4.  Connect your **CYD (Cheap Yellow Display)** board to your computer via USB.
5.  Expand `CYD-Master` -> `General` and click **Upload**.

---

## 2. Flash the Slave (Hardware Controller)

The Slave controls the hardware modules (CC1101, NRF24, etc.). It is a separate project located in the `slave/` directory.

1.  In VS Code, go to **File > Add Folder to Workspace...** and select the `slave` directory from the Bruce repository.
2.  Now, in the **PlatformIO** sidebar, you should see a second project named `slave`.
3.  Select the `esp32slave` environment under the `slave` project.
4.  Connect your **secondary ESP32** (Slave) to your computer via USB.
5.  Expand `esp32slave` -> `General` and click **Upload**.

---

## 3. Hardware Connections

Connect the two ESP32s as follows:

| Master (CYD) Pin | Slave (ESP32) Pin | Description |
| :--- | :--- | :--- |
| GPIO 17 (TX) | GPIO 16 (RX) | UART Communication |
| GPIO 16 (RX) | GPIO 17 (TX) | UART Communication |
| GND | GND | Common Ground |

**Note:** Ensure both boards are powered correctly. The Master (CYD) expects the Slave to be ready to receive commands.

## Summary of Environments
- **Master:** Root Project -> `env:CYD-Master`
- **Slave:** `slave/` Project -> `env:esp32slave`
