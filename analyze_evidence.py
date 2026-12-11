import csv
import hashlib
from collections import Counter

file_name = "evidence.csv"

print("NETWORK INTRUSION EVIDENCE ANALYSIS")
print("-----------------------------------")

with open(file_name, "r", newline="") as file:
    reader = csv.DictReader(file)
    data = list(reader)

print("\nTotal Events:", len(data))

events = Counter(row["Event"] for row in data)
print("\nEvent Summary:")
print(events)

statuses = Counter(row["Status"] for row in data)
print("\nStatus Summary:")
print(statuses)

print("\nWarning Records:")
for row in data:
    if row["Status"] == "WARNING":
        print(row)

# SHA-256 integrity verification
with open(file_name, "rb") as file:
    hash_value = hashlib.sha256(file.read()).hexdigest()

print("\nSHA-256 Hash:")
print(hash_value)

print("\nEvidence analysis completed!")