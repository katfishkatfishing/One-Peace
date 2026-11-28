# One-Peace 🏴‍☠️
>Our plan for Third Space Hack Club - Week 2!

A locked box that refuses to open until brought to a specific geographic coordinate that can be determined through various puzzles.

ARG GitHub here:
[https://github.com/katfishkatfishing/Eye-of-God](https://github.com/katfishkatfishing/Eye-of-God)

## Overview
An arg inspired puzzle, alien-y sci-fi themed reverse geocache box. At first we started with the theme of treasure, then thought of geocaches. But those were already a thing, and we wanted our project to be unique so we did this reverse geocache, where you bring the box to the place then only it opens.
The ARG itself is cosmic horror themed.
To put it short, it's a box that only opens if you bring it to the specific coordinates (approximately 5 metres).

### <ins>The Box</ins>
<ul style="margin-top: -5px; margin-bottom: 0; padding-left: 10px">
  <p style="margin-bottom: 5px">
    <b>GPS Tracking</b>
    <ul style="padding-left: 45px">
      <p style="text-indent: -24px; margin-bottom: 5px">
        <b>GPS Receiver Module:</b> An internal GPS receiver reads satellite signals to calculate latitude, longitude and keep track of its current location.</p>
      <p style="text-indent: -24px; margin-bottom: 5px">
        <b>Geofencing & Distance Logic:</b> The internal microcontroller runs algorithms to calculate the distance between the box's current coordinates and the pre-programmed target coordinates.</p>
      <p style="text-indent: -24px; margin-bottom: 20px">
        <b>Proximity Threshold:</b> The box opens once it is within a designated radius.</p>
    </ul>
  </p>
</ul>
<ul style="margin-top: 0; margin-bottom: 0; padding-left: 10px">
  <p style="margin-bottom: 5px">
    <b>Locking Mechanism</b>
    <ul style="padding-left: 45px">
      <p style="text-indent: -24px; margin-bottom: 5px">
        <b>Electronic Lock:</b> A motorized latch, driven by a micro servo motor that secures the lid mechanism.</p>
    </ul>
  </p>
</ul>
<ul style="margin-top: 0; margin-bottom: 0; padding-left: 10px">
  <p style="margin-bottom: 5px">
    <b>ARG Puzzle</b>
    <ul style="padding-left: 45px">
      <p style="text-indent: -24px; margin-bottom: 5px">
        <b>Puzzles!:</b> Clues that lead to more clues that lead to the destination, to witness the <i><b>"One Peace"</b></i> <i>(ps. the puzzles are ciphers)<i></p>
    </ul>
  </p>
</ul>

## PCB
Let's take a look at what is inside!
<table>
  <tr>
    <td align="center">
      Schematic<br>
      <img width="400" alt="Schematic" src="Images/OnePeace Schematic.png"><br>
    </td>
    <td align="center">
      PCB Routing<br>
      <img width="400" alt="PCB Trace Routing" src="Images/OnePeace PCB Trace Routing.png"><br>
    </td>
  </tr>
</table>

Now, let's take a look outside!
<table>
  <tr>
    <td align="center">
      <img width="400" alt="Pov1" src="Images/OnePeace 3D Model_1.png"><br>
    </td>
    <td align="center">
      <img width="400" alt="Pov2" src="Images/OnePeace 3D Model_2.png"><br>
    </td>
  </tr>
</table>

## Hardware Pinout (from KiCad Schematic & PCB)

| Peripheral | Signal | ESP32-S31 Pad | GPIO |
| --- | --- | --- | --- |
| Servo (`M1`) | `PWM` | Pad 61 (`IO51`) | `GPIO 51` |
| GPS (`U2` NEO-6M) | `TxD1` -> `RX` | Pad 69 (`RX0`) | `GPIO 59` |
| GPS (`U2` NEO-6M) | `RxD1` -> `TX` | Pad 68 (`TX0`) | `GPIO 58` |
| USB-C (`J1`) | `D+` / `D-` | Pads 40 / 41 | Native USB |
| LCD (`LCD1`) | `TOUCH_CS` | Pad 10 (`IO4`) | `GPIO 4` |
| LCD (`LCD1`) | `RST` | Pad 15 (`IO9`) | `GPIO 9` |
| LCD (`LCD1`) | `LCD_CS` | Pad 16 (`IO10`) | `GPIO 10` |
| LCD (`LCD1`) | `MOSI` | Pad 17 (`IO11`) | `GPIO 11` |
| LCD (`LCD1`) | `SCK` | Pad 18 (`IO12`) | `GPIO 12` |
| LCD (`LCD1`) | `MISO` | Pad 19 (`IO13`) | `GPIO 13` |
| LCD (`LCD1`) | `LCD_DC` | Pad 20 (`IO14`) | `GPIO 14` |
| LCD (`LCD1`) | `LED` | Pad 28 (`SD_D1`) | `PIN_LCD_BL` |


## BOM 💹
| Reference          | Qty | Value                         | DNP | Exclude from BOM | Exclude from Board | Footprint                                                                                  | Datasheet                                                                                            |
| ------------------ | --- | ----------------------------- | --- | ---------------- | ------------------ | ------------------------------------------------------------------------------------------ | ---------------------------------------------------------------------------------------------------- |
| C1                 | 1   | 470uF                         |     |                  |                    | Capacitor_Tantalum_SMD:CP_EIA-7343-43_Kemet-X_HandSolder                                   |                                                                                                      |
| C3,C9,C10          | 3   | 10uF                          |     |                  |                    | Capacitor_SMD:C_0603_1608Metric_Pad1.08x0.95mm_HandSolder                                  |                                                                                                      |
| C4,C7              | 2   | 0.1uF                         |     |                  |                    | Capacitor_SMD:C_0402_1005Metric_Pad0.74x0.62mm_HandSolder                                  |                                                                                                      |
| C5,C12,C13,C14,C15 | 5   | 22uF                          |     |                  |                    | Capacitor_SMD:C_0603_1608Metric_Pad1.08x0.95mm_HandSolder                                  |                                                                                                      |
| C6                 | 1   | 1uF                           |     |                  |                    | Capacitor_SMD:C_0603_1608Metric_Pad1.08x0.95mm_HandSolder                                  |                                                                                                      |
| C8                 | 1   | 100nF                         |     |                  |                    | Capacitor_SMD:C_0402_1005Metric_Pad0.74x0.62mm_HandSolder                                  |                                                                                                      |
| C11                | 1   | 10pF                          |     |                  |                    | Capacitor_SMD:C_0402_1005Metric_Pad0.74x0.62mm_HandSolder                                  |                                                                                                      |
| D3,D4,D5           | 3   | LED                           |     |                  |                    | LED_SMD:LED_0603_1608Metric_Pad1.05x0.95mm_HandSolder                                      |                                                                                                      |
| J1                 | 1   | USB_C_Receptacle_USB2.0_16P   |     |                  |                    | Connector_USB:USB_C_Receptacle_GCT_USB4085                                                 | https://www.usb.org/sites/default/files/documents/usb_type-c.zip                                     |
| J2                 | 1   | U.FL                          |     |                  |                    | U.FL_Molex_MCRF_73412-0110_Vertical:U.FL_Molex_MCRF_73412-0110_Vertical                    | https://wmsc.lcsc.com/wmsc/upload/file/pdf/v2/lcsc/2208151830_BAT-WIRELESS-BWU-FL-IPEX1_C5137195.pdf |
| J3                 | 1   | Conn_01x02                    |     |                  |                    | Connector_PinHeader_2.54mm:PinHeader_1x02_P2.54mm_Vertical                                 |                                                                                                      |
| L1                 | 1   | 1uH                           |     |                  |                    | Inductor_SMD:L_APV_ANR4030                                                                 |                                                                                                      |
| LCD1               | 1   | HS280S010B                    |     |                  |                    | lcsc_shared_footprints:C2939938_LCD-TH_HS280S010B                                          | https://wmsc.lcsc.com/wmsc/upload/file/pdf/v2/lcsc/2401291705_HS-HS280S010B_C2939938.pdf             |
| M1                 | 1   | Motor_Servo                   |     |                  |                    | Connector_PinHeader_2.54mm:PinHeader_1x03_P2.54mm_Vertical                                 | http://forums.parallax.com/uploads/attachments/46831/74481.png                                       |
| R6,R7,R8           | 3   | 470R                          |     |                  |                    | Resistor_SMD:R_0402_1005Metric_Pad0.72x0.64mm_HandSolder                                   |                                                                                                      |
| R9,R17             | 2   | 10k                           |     |                  |                    | Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder                                   |                                                                                                      |
| R10                | 1   | 2k                            |     |                  |                    | Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder                                   |                                                                                                      |
| R13,R14            | 2   | 5.1k                          |     |                  |                    | Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder                                   |                                                                                                      |
| R18                | 1   | 0R                            |     |                  |                    | Resistor_SMD:R_0402_1005Metric_Pad0.72x0.64mm_HandSolder                                   |                                                                                                      |
| R19                | 1   | 1.6M                          |     |                  |                    | Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder                                   |                                                                                                      |
| R20                | 1   | 39k                           |     |                  |                    | Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder                                   |                                                                                                      |
| R21                | 1   | 1M                            |     |                  |                    | Resistor_SMD:R_0603_1608Metric                                                             |                                                                                                      |
| R22                | 1   | 180k                          |     |                  |                    | Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder                                   |                                                                                                      |
| SW4                | 1   | SW_Push                       |     |                  |                    | Button_Switch_SMD:SW_SPST_B3U-1000P                                                        |                                                                                                      |
| U1                 | 1   | AMS1117-3.3                   |     |                  |                    | Package_TO_SOT_SMD:SOT-223-3_TabPin2                                                       | http://www.advanced-monolithic.com/pdf/ds1117.pdf                                                    |
| U2                 | 1   | NEO-6M-0-001_C32413118        |     |                  |                    | lcsc_shared_footprints:C32413118_SMD                                                       | None                                                                                                 |
| U3                 | 1   | TPS63020DSJR                  |     |                  |                    | lcsc_shared_footprints:C15483_VSON-14_L4_0-W3_0-P0_50-BL-EP_TI_DSJ                         | https://www.lcsc.com/datasheet/lcsc_datasheet_1809200040_Texas-Instruments-TPS63020DSJR_C15483.pdf   |
| U4                 | 1   | MCP73871-2CC                  |     |                  |                    | Package_DFN_QFN:QFN-20-1EP_4x4mm_P0.5mm_EP2.5x2.5mm                                        | http://www.mouser.com/ds/2/268/22090a-52174.pdf                                                      |
| U5                 | 1   | ESP32-S31-WROOM-3_C9900281993 |     |                  |                    | lcsc_shared_footprints:C9900281993_COMM-SMD_99P-L33_0-W26_0-P0_85_ESP32-S31-MINI-1-H16R16V | None                                                                                                 |
