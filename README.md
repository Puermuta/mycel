# mycel
Self-healing, autonomous network infrastructure for agricultural environments. Built on ESP32 and Linux-based SBCs. Routes Layer 2 traffic transparently.

# Status
_Planning stage._
The goal now is to make a good plan for how to attack this problem.

*Need:* When deploying IoT-devices in agricultural installations, it is hard for the farmer to do it by him or herself because of the lack of network connectivity. This makes many otherwise simple and effective improvements hard to implement for the average farmer. Although it can be solved using LTE or 5G, that is often expensive. Running wires is stable, but requires technical skill and resources, which usually is solved by hiring some techician.

*Possible solution:* A system that eases the installation of IoT-devices by using a mesh of small low power and wireless nodes, which can be installed wherever there is somewhat line of sight to another node - making expansion simple. Design and build an architecture that is both simple but that also works well enough for the system to be "plug and play" for the client. The network will be built using the ESP NOW framework, and might also need to create new routing protocols to make this work.

# Detailed architecture
## Node types
### Type A - Relay node
The backbone for the whole network. All nodes are built with this node as its bedrock. Contains an ESP32 3S as well as a battery. Uses simple logic to route packets received to its neighbouring nodes, based on the routing protocol which will be implemented. Also allows an interface for conencting other devices to it for creating other node types.

### Type B - Access node
Type A node with an ethernet port. Might need to offload some of the traffic and create a small routing interface or something on a raspberry pi zero 2, for example, so that there is less strain on the ESP32. Should allow a user to connect with ethernet and discover other devices on the mesh network, as well as reaching the gateway - all as if they were connected to the same switch (layer 2 transparency).

### Type C - Gateway node
Built on a Type B node, and contains some SBC or more beefy linux computer to handle routing calculations and hold all sorts of routing tables and such. Also works as a router between the mesh network and some other WAN.

# TODO
- Plan architecture enough to have a viable product that is also testable.
    - Must figure out packet routing conceptually before continuing to the next step.
- Start building the Type A nodes
- Build Type B
- Build Type C
    - Test a small mesh
- Test in forest and get metrics for performance

*Nice to have:*
GUI for the end user with both a Management interface, as well as a user dashboard with node status and such.
Load balancing to optimize the network.
VLAN separation
Multi-gateway networks, to allow the use of multiple LTE or 5G modems as well as fibre in larger installations.
