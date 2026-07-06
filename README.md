# Mycel

> Self-healing, autonomous network infrastructure for agricultural environments.
> Built on ESP32-S3 and Linux-based SBCs. Routes Layer 2 traffic transparently.

---

## The Problem

Deploying IoT devices in agricultural environments is hard. Farms are large, existing infrastructure is sparse, and the available solutions all have significant drawbacks:

- **Cellular (LTE/5G)** — reliable but expensive per device, with coverage gaps in rural areas
- **Running cable** — stable but requires technical skill, equipment and often a hired technician
- **Consumer mesh systems** — not designed for outdoor agricultural use, require mains power, and don't expose the low-level control needed for custom deployments

The result is that many simple and effective farm improvements — remote monitoring, automated irrigation, distributed sensors — remain out of reach for the average farmer.

---

## The Solution

Mycel is a self-healing mesh network designed to be installed once and forgotten. Nodes are placed wherever there is reasonable line of sight to a neighbour. The network forms automatically, routes around failures, and presents itself to connected devices as a normal network — no special configuration required.

A farmer installs a node, points the solar panel south, and plugs in their camera or sensor. That is the entire installation process.

---

## Architecture

Mycel uses three node types, all built on the same ESP32-S3 hardware platform. The node type is determined at boot by detecting what peripherals are physically connected — a single firmware runs on all nodes.

### Node A — Relay

The backbone of the network. A pure mesh relay with no user-facing interfaces.

- ESP32-S3 (single core active in relay mode, second core idle)
- Battery powered with solar charging
- Receives and forwards packets based on the routing table pushed by the gateway
- Reports link quality statistics to the gateway when polled
- Announces itself to the network on boot, retrying every 10 seconds until acknowledged

### Node B — Access

A Node A with an Ethernet interface. Allows arbitrary IP devices to connect to the mesh transparently.

- ESP32-S3 (both cores active — one for mesh, one for Ethernet bridging)
- Ethernet port for connecting cameras, computers, sensors, or any IP device
- Connected devices see a normal network — Layer 2 transparent
- Acts as a WiFi access point for wireless clients
- Detects Ethernet module on boot and activates bridge mode automatically

### Node C — Gateway

The brain of the network. Runs on a Linux SBC (Raspberry Pi) alongside a Node B.

- Maintains the full network topology map, keyed by MAC address
- Calculates routing tables and pushes them to all nodes
- Runs dynamic link quality analysis — RTT, jitter and packet loss used as routing cost inputs
- Hosts the management dashboard
- Acts as the WAN uplink (LTE, fibre, or other)

---

## Node Discovery Protocol

When a new node powers on it broadcasts an announcement on the mesh. Neighbouring nodes forward the announcement to the gateway. The gateway receives reports from multiple neighbours, calculates the new node's position in the topology, and sends back a configuration packet containing the node's routing table. The new node ACKs and joins the network.

If the gateway is unreachable, the node retries every 10 seconds until acknowledged. Each node is identified by its MAC address.

---

## Routing

Routing decisions are made centrally by Node C and pushed to all nodes as simple next-hop tables:

```
destination_MAC → next_hop_MAC
```

Each node only needs to know one thing per destination — which neighbour to forward to next. The gateway handles all path calculation.

Link quality is measured passively using RTT, jitter and packet loss. Costs are calculated dynamically and updated periodically. A hard cost separation between wired backhaul and wireless links ensures wired paths are always preferred when available.

---

## Transport

V1 uses **ESP-MESH** as the radio transport layer between nodes. ESP-MESH handles low-level node-to-node connectivity and basic self-healing. Mycel's routing protocol sits on top and makes the higher-level path decisions.

The mesh backhaul is infrastructure-only — client devices connect to Node B or Node C access points, not directly to the mesh. This keeps backhaul bandwidth dedicated to node-to-node traffic.

Note: WiFi is half-duplex. Effective throughput per hop is approximately 2–5 Mbps in practice. This is sufficient for the intended use case — sensor data, periodic high-resolution image captures, and low-bandwidth control traffic. High-resolution images may take several seconds to transfer across multiple hops, which is acceptable for farm monitoring.

---

## Planned Deployment

**Phase 1 — Greenhouse**
Controlled indoor environment. Validates node discovery, routing, link quality metrics and sensor data pipeline. Nodes powered from mains. Integration with Home Assistant for temperature, humidity and soil moisture monitoring.

**Phase 2 — Agricultural field**
Outdoor deployment on a working farm. Nodes powered by solar. Camera connected via Node B. Live network status website showing topology, link quality and sensor readings. Formal performance testing — throughput at varying hop counts, failover time, recovery time after node failure.

---

## Management Interface

Node C hosts a dashboard showing:

- Live network topology map
- Per-link signal quality and throughput
- Connected devices per Node B
- Node uptime and last-seen timestamps
- Sensor readings from connected devices

The goal is that a farmer sees a simple status page — green means the network is healthy, red means something needs attention. No networking knowledge required.

---

## Status

**Planning and architecture stage.**

Core architecture decisions are settled. Node discovery protocol designed. Routing philosophy defined. Hardware platform selected (ESP32-S3, single SKU for all node types).

Next step: begin Node A firmware development.

---

## Roadmap

- [ ] Node A firmware — ESP-MESH relay, discovery protocol, heartbeat
- [ ] Node C gateway — topology manager, routing table calculation, push to nodes
- [ ] Node B firmware — Ethernet bridge, access point, Layer 2 transparency
- [ ] Management dashboard — topology map, link quality, device status
- [ ] Greenhouse deployment — sensors, Home Assistant integration, validation
- [ ] Field deployment — solar powered, camera, formal performance testing
- [ ] Live status website — public uptime and sensor feed

**Future (V2):**
- Custom WiFi transport layer replacing ESP-MESH for higher bandwidth
- Multi-channel traffic segregation for QoS
- Multi-gateway support for larger installations
- VLAN separation
- Load balancing

---

## Name

*Mycel* — from mycelium, the underground fungal network that connects and sustains a forest. Distributed, self-healing, invisible infrastructure.
