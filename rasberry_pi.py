import serial
import json
from collections import defaultdict

ser = serial.Serial("/dev/ttyUSB0", 115200)

# topology graph
graph = defaultdict(dict)

routing_table = {}


def update_graph_link(a, b, quality=1.0):
    graph[a][b] = quality
    graph[b][a] = quality


# Dijstra-like minimal route generation
def compute_routes():
    routing_table.clear()

    for src in graph:
        for dst in graph:
            if src == dst:
                continue

            best = None
            best_q = -1

            for neighbor, q in graph[src].items():
                if q > best_q:
                    best_q = q
                    best = neighbor

            if best:
                routing_table[(src, dst)] = best


# Serial parser
def parse(line):
    parts = line.strip().split(",")

    if len(parts) < 3:
        return

    src = int(parts[0])
    dst = int(parts[1])
    payload = parts[2]

    print("Packet:", src, dst, payload)

    # treat as link discovery (simplified)
    update_graph_link(src, dst, 1.0)


# Main loop
while True:
    line = ser.readline().decode(errors="ignore")
    parse(line)

    compute_routes()

    print("Routing table:", dict(routing_table))
