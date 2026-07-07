# Dictionary

## Serial

The `Serial` object is a serial communication interface that sends bytes over a wire.

### Methods

#### `Serial.begin(baudRate)`

Sets the communication speed (baud rate).

- On ESP32/Arduino, it takes one argument:
  - `baudRate`
- On Raspberry Pi (e.g. with pySerial), it typically takes two arguments:
  - USB port
  - baud rate

### ESP-NOW

### `esp_now_add_peer()`

Adds the configuration of another node to the internal ESP-NOW peer table.

The table is looked up when sending data to a MAC address through `esp_now_send()`.

---

### `esp_now_register_send_cb(onDataSent)`

Registers a callback function that runs when a packet has been transmitted by the Wi-Fi layer.

Useful for:

- retrying failed packets
- confirming delivery at the Wi-Fi/MAC layer

---

### `esp_now_register_recv_cb()`

Registers a callback that runs when a packet is received.

Used for:

- processing incoming packets
- routing packets

---

### `esp_now_set_peer_rate_config()`

Sets the physical transmission rate for a specific peer.

- Lower speed → longer range / more reliable
- Higher speed → shorter range / faster transmission

Could be used to dynamically set the speed based on distance or signal strength.

Must be called after initializing Wi-Fi and adding the peer.
