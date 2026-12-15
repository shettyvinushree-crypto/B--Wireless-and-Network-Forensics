# Network Intrusion Alert and Evidence Logging System

## Domain B -- Wireless and Network Forensics

## 1. Project Overview

The Network Intrusion Alert and Evidence Logging System is an
educational IoT-based network monitoring and digital forensic evidence
logging project developed using an ESP32-S3 microcontroller.

The project monitors Wi-Fi connectivity events and records relevant
event information for forensic examination. It uses MicroSD storage for
evidence logging, Python for evidence analysis, Wireshark for network
packet analysis, and SHA-256 hashing to generate file-integrity
reference values.

The project demonstrates how network-related events can be recorded,
analysed, and preserved in a structured format.

## 2. Project Objectives

-   Monitor Wi-Fi connectivity events using the ESP32-S3.
-   Record Wi-Fi connection, IP acquisition, and disconnection events.
-   Generate a warning when the programmed repeated-disconnection
    condition is met.
-   Store timestamped event records in CSV format.
-   Capture and examine network traffic using Wireshark.
-   Analyse collected evidence using Python.
-   Generate SHA-256 hashes to support evidence-integrity checks.
-   Maintain structured records for digital forensic examination.

## 3. Hardware Requirements

  Component                    Purpose
  ---------------------------- ------------------------------
  ESP32-S3 development board   Main microcontroller
  MicroSD module               Evidence storage interface
  MicroSD card                 Stores event records
  USB data cable               Programming and power
  Computer or laptop           Development and analysis
  Authorised Wi-Fi network     Network connectivity testing

## 4. Software and Technologies

-   Arduino IDE
-   ESP32 board package
-   Python 3
-   Wireshark
-   CSV file format
-   SHA-256 hashing
-   SPI communication
-   FreeRTOS queue

## 5. System Workflow

1.  The ESP32-S3 initializes the MicroSD card.
2.  The ESP32-S3 connects to an authorised Wi-Fi network.
3.  Wi-Fi event callbacks detect connection, IP acquisition, and
    disconnection events.
4.  Event information is passed through a FreeRTOS queue.
5.  The program records event details and timestamps.
6.  A warning is generated when the programmed repeated-disconnection
    condition is reached.
7.  Event records are stored in `evidence.csv`.
8.  Wireshark is used separately to capture and examine network traffic.
9.  Packet information is exported to `wireshark_packets.csv`.
10. Python scripts analyse the evidence and generate SHA-256 hash
    values.

## 6. ESP32-S3 Wi-Fi Monitoring

The Arduino program (`WIFI.ino`) monitors Wi-Fi connectivity events,
including:

-   Wi-Fi station connected.
-   Wi-Fi station obtained an IP address.
-   Wi-Fi station disconnected.

Automatic reconnection is configured in the program.

### Repeated-disconnection alert

The program contains a rule that generates a warning when three
disconnection events occur within a 60-second window.

Example warning:

`ALERT: Repeated disconnections detected!`

This is a predefined connectivity-alert rule. It does not identify every
possible type of network intrusion. If simulated events are used during
demonstration, they should be distinguished from events observed on the
live network.

## 7. Evidence Logging

The event records are stored in:

`evidence.csv`

The fields used by the project include:

  Field       Description
  ----------- ---------------------------------------------------
  Timestamp   Date and time associated with the event
  Event       Recorded Wi-Fi event
  Status      Event status, such as normal or warning
  Reason      Disconnection reason information, where available

The program uses network time synchronization where configured. If time
synchronization has not completed, the recorded time may indicate that
the time is not synchronized.

## 8. Wireshark Network Capture

Wireshark is used to capture and examine network traffic from an
authorised test environment.

The capture file in the repository is:

`wifi_capture.pcapng`

Packet information exported for analysis is stored in:

`wireshark_packets.csv`

The exported packet information can include fields such as packet
number, time, source address, destination address, protocol, packet
length, and packet details, depending on the export configuration.

## 9. Python Evidence Analysis

The repository contains two Python analysis scripts.

### `analyze_evidence.py`

This script is intended to read and analyse `evidence.csv`. Its analysis
includes event summaries and SHA-256 hash generation for the evidence
CSV, as implemented in the source code.

### `analyze_wireshark.py`

This script is intended to analyse the exported Wireshark packet CSV and
produce a text report. Its analysis includes packet and protocol
summaries and SHA-256 hash generation for the PCAPNG capture, as
implemented in the source code.

Generated report:

`wireshark_analysis_report.txt`

Hash output file:

`evidence_hash.txt`

## 10. SHA-256 Hashing

SHA-256 is a cryptographic hash function that produces a 256-bit digest.

The project uses SHA-256 to generate hash values for evidence files. The
generated capture hash is stored in `evidence_hash.txt`.

A hash value can be used as a reference for a later integrity check. To
demonstrate verification, calculate the hash again and compare it with a
trusted hash recorded at the time of acquisition.

**Implementation note:** Generating and saving a hash is not, by itself,
an automatic integrity comparison. The current workflow should only be
described as performing a successful verification if a separate
comparison has actually been carried out.

## 11. Repository Files

``` text
B--Wireless-and-Network-Forensics/
│
├── WIFI.ino
├── analyze_evidence.py
├── analyze_wireshark.py
├── evidence.csv
├── evidence_hash.txt
├── wifi_capture.pcapng
├── wireshark_analysis_report.txt
├── wireshark_packets.csv
└── README.md
```

  -----------------------------------------------------------------------
  File                                Description
  ----------------------------------- -----------------------------------
  `WIFI.ino`                          ESP32-S3 Arduino program

  `analyze_evidence.py`               Python script for analysing event
                                      evidence

  `analyze_wireshark.py`              Python script for analysing
                                      exported packet data

  `evidence.csv`                      Recorded Wi-Fi event evidence

  `evidence_hash.txt`                 Stored SHA-256 hash information

  `wifi_capture.pcapng`               Wireshark network capture

  `wireshark_analysis_report.txt`     Text report generated by packet
                                      analysis

  `wireshark_packets.csv`             Exported packet information

  `README.md`                         Project documentation
  -----------------------------------------------------------------------

## 12. MicroSD SPI Connections

The Arduino source code uses the following SPI pin assignments for the
MicroSD module:

  MicroSD pin   ESP32-S3 GPIO
  ------------- ---------------
  CS            GPIO 4
  SCK           GPIO 7
  MOSI          GPIO 6
  MISO          GPIO 5

Check the actual board pin labels and wiring before powering the
circuit.

## 13. How to Run the Project

### A. ESP32-S3 program

1.  Install Arduino IDE and the ESP32 board package.
2.  Open `WIFI.ino` in Arduino IDE.
3.  Select the correct ESP32-S3 board and serial port.
4.  Configure Wi-Fi credentials locally. Do not commit real credentials
    to a public repository.
5.  Check the MicroSD wiring and insert the card.
6.  Upload the program.
7.  Open Serial Monitor and observe the output.

### B. Python analysis

Install Python 3. Open a terminal in the project folder and run:

``` bash
python analyze_evidence.py
```

Then run:

``` bash
python analyze_wireshark.py
```

Make sure the input CSV and capture files expected by each script are
available at the paths used in the code. Install any required Python
packages if the scripts report missing dependencies.

### C. Wireshark analysis

1.  Open Wireshark.
2.  Open the authorised network capture or capture traffic in an
    authorised test environment.
3.  Examine the packets.
4.  Export the required packet fields to CSV.
5.  Save the exported data using the filename expected by the Python
    script.
6.  Run `analyze_wireshark.py` to generate the analysis report.

## 14. Observed Analysis Results

The project report currently records a Wireshark analysis of 90 packets,
with the following protocol counts:

  Protocol      Packet count
  ----------- --------------
  ARP                     44
  QUIC                    24
  UDP                     12
  TLSv1.2                  6
  TCP                      4
  **Total**           **90**

These values describe the analysed capture represented in the project
report. Results may differ when a new capture is collected.

Other project outputs include MicroSD detection, Wi-Fi event logging,
CSV evidence records, packet capture, Python analysis, and SHA-256 hash
generation.

## 15. Applications

-   Educational network-event monitoring.
-   Wireless network forensics demonstrations.
-   Wi-Fi connectivity-event investigation.
-   Network packet examination.
-   Structured digital evidence logging.
-   Demonstration of cryptographic hashing in forensic workflows.

## 16. Limitations

-   The alert rule focuses on repeated Wi-Fi disconnections.
-   The system is not a general-purpose intrusion detection system.
-   ESP32 event logging and Wireshark packet capture are separate
    acquisition processes.
-   Packet analysis depends on the traffic available in the capture.
-   SHA-256 hash generation alone does not prove that evidence has never
    been altered.
-   A trusted-hash comparison is required to demonstrate file-integrity
    verification.
-   Simulated alert events must not be represented as real network
    incidents.

## 18. Conclusion

The Network Intrusion Alert and Evidence Logging System demonstrates an
IoT-based approach to recording Wi-Fi connectivity events and supporting
digital forensic analysis.

By combining the ESP32-S3, MicroSD storage, Python analysis, Wireshark
packet examination, and SHA-256 hash generation, the project
demonstrates key concepts in wireless network forensics and digital
evidence management.


------------------------------------------------------------------------

**Project:** Network Intrusion Alert and Evidence Logging System\
**Domain:** B -- Wireless and Network Forensics
