# Architecture

```mermaid
flowchart LR
  subgraph Device[ESP32 Firmware]
    A[Light Controller] -->|MQTT JSON| B((MQTT Broker))
    C[Plug Controller] -->|MQTT JSON| B
    D[Env Sensor (simulated)] -->|MQTT JSON Telemetry| B
  end

  subgraph Backend[Docker]
    B((Mosquitto))
    E[Node-RED Flows + Dashboard]
  end

  E <-->|Subscribe/Publish| B
  UI[Web Dashboard] <-->|HTTP| E
```
