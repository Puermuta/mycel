# Concepts

## Hello check

Each node periodiaclly sends a hello check that includes
Node ID

- Battery level
- Sequence number
- Neighbors:
  - Neighbor ID
  - RSSI
this will be used to build the network graph

## batman

Inspiration for routing logic.
Each nodes sends broadcasts heath and signal strength of other nodes
Rasberry pi takes in all the information and generates a table for each node.
The routing table maps destination -> next hop
