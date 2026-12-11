import csv
from collections import Counter

file_name = "wireshark_packets.csv"

with open(file_name, "r", encoding="utf-8-sig", newline="") as file:
    reader = csv.DictReader(file)
    packets = list(reader)

print("WIRESHARK NETWORK FORENSIC ANALYSIS")
print("-----------------------------------")

print("\nTotal Packets:", len(packets))

protocols = Counter(row["Protocol"] for row in packets)
print("\nProtocol Summary:")
for protocol, count in protocols.items():
    print(protocol, ":", count)

sources = Counter(row["Source"] for row in packets)
print("\nTop Source Addresses:")
for address, count in sources.most_common(5):
    print(address, ":", count)

destinations = Counter(row["Destination"] for row in packets)
print("\nTop Destination Addresses:")
for address, count in destinations.most_common(5):
    print(address, ":", count)

arp_count = protocols.get("ARP", 0)
print("\nARP Packets:", arp_count)

print("\nAnalysis completed successfully!")

with open("wireshark_analysis_report.txt", "w") as report:
    report.write("WIRESHARK NETWORK FORENSIC ANALYSIS\n")
    report.write(f"Total Packets: {len(packets)}\n")

    report.write("\nProtocol Summary:\n")
    for protocol, count in protocols.items():
        report.write(f"{protocol}: {count}\n")

    report.write(f"\nARP Packets: {arp_count}\n")

print("Report saved successfully!")

import hashlib

capture_file = "wifi_capture.pcapng"

sha256 = hashlib.sha256()

with open(capture_file, "rb") as file:
    for chunk in iter(lambda: file.read(4096), b""):
        sha256.update(chunk)

hash_value = sha256.hexdigest()

print("\nSHA-256 Evidence Hash:")
print(hash_value)

with open("evidence_hash.txt", "w") as file:
    file.write("Wireshark Capture SHA-256 Hash\n")
    file.write(hash_value)

print("Hash saved successfully!")