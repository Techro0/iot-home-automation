# IoT Home Automation – MVP (ESP32 + MQTT + Node‑RED + Wokwi)

A professional, compact end‑to‑end IoT demo that you can run **without hardware** (Wokwi) or on a real ESP32.  
It showcases embedded skills (Arduino on ESP32), **MQTT** messaging, a **Dockerized backend** (Mosquitto + Node‑RED), and a clean repo with CI.

![Node‑RED Dashboard](assets/ui-dashboard.png)
![System Flow](assets/system-flow.png)

## Features
- Devices: `light1` (dimmable), `plug1` (on/off), `env1` (temperature & humidity – simulated).
- Protocol: **MQTT** with JSON payloads under `home/<device>/...`.
- Backend: **Mosquitto** broker + **Node‑RED Dashboard** (Docker Compose).
- Firmware: **PlatformIO** project, plus a **Wokwi‑ready `.ino`** for one‑click simulation.
- CI: GitHub Actions build for firmware.
- Circuit diagram for the real‑hardware version: see [`assets/circuit-diagram.svg`](assets/circuit-diagram.svg).

---

## Repo Structure
```
.
├─ firmware/
│  ├─ platformio/                 # ESP32 firmware (SIMULATED telemetry)
│  │  ├─ src/main.cpp
│  │  ├─ include/config.h
│  │  ├─ include/secrets.h.example
│  │  └─ platformio.ini
│  └─ wokwi/                      # One‑file Wokwi sketch (no hardware)
│     ├─ sketch.ino
│     └─ diagram.json
├─ docker/                        # Backend
│  ├─ docker-compose.yml
│  ├─ mosquitto.conf
│  └─ nodered/
│     ├─ flows.json               # Uses local Mosquitto (docker service name)
│     └─ flows-public.json        # Uses public broker (broker.hivemq.com)
├─ docs/
│  └─ architecture.md
├─ assets/
│  ├─ ui-dashboard.png
│  ├─ system-flow.png
│  └─ circuit-diagram.svg
├─ .github/workflows/ci.yml
├─ .gitignore
├─ LICENSE
└─ README.md
```

---

## Quick Start

### A) Fast demo (Wokwi + Public Broker)
1. Open **Wokwi** → New Project → ESP32 Arduino.
2. Paste `firmware/wokwi/sketch.ino` and add libs: **PubSubClient**, **ArduinoJson**.
3. Run (defaults: Wi‑Fi `Wokwi-GUEST`, MQTT `broker.hivemq.com:1883`).  
4. Start Dashboard:
   ```bash
   cd docker
   docker compose up -d
   ```
5. In Node‑RED editor (`http://localhost:1880`) → Import → `docker/nodered/flows-public.json` → **Deploy**.  
6. Open `http://localhost:1880/ui` and test.

### B) Local backend + real ESP32
1. `cd docker && docker compose up -d`  
2. Copy `firmware/platformio/include/secrets.h.example` → `secrets.h`, set Wi‑Fi and `MQTT_HOST` to your PC LAN IP.  
3. `cd firmware/platformio && pio run -t upload`  
4. Open `http://localhost:1880/ui`.

## MQTT Contract
- Light: `home/light1/set|state` with `{ "state": "ON|OFF", "brightness": 0..255 }`  
- Plug:  `home/plug1/set|state` with `{ "state": "ON|OFF" }`  
- Env:   `home/env1/telemetry` with `{ "temp": float, "hum": float }` every 5s

## Security
Use TLS (8883), per‑device creds/certs, ACLs; remove `allow_anonymous true` for production.

## License
MIT
