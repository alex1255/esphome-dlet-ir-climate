# ESPHome D-LET IR Climate

ESPHome external component for the D-LET / Dahua `KF-25GW/HB` split air conditioner.

This component was reverse-engineered from Pronto Hex captures. It exposes a normal Home Assistant climate entity and an optional Vane select entity.

## Features

- Power off/on
- Modes: Cool, Dry, Fan Only, Auto
- Target temperature
- Fan: Auto, Low, Medium, High
- Vane: Auto, Position 1-5
- Optional receiver support to follow commands from the original remote
- Optional external current-temperature sensor via the standard `sensor:` option inherited from ESPHome `climate_ir`

## Local Installation

Copy the `components/dlet_ir` folder next to your ESPHome YAML:

```text
/config/esphome/ac-schlafzimmer.yaml
/config/esphome/components/dlet_ir/__init__.py
/config/esphome/components/dlet_ir/climate.py
/config/esphome/components/dlet_ir/dlet_ir.h
/config/esphome/components/dlet_ir/dlet_ir.cpp
```

Then add:

```yaml
external_components:
  - source:
      type: local
      path: components
```

## Git Installation

After publishing this repository to GitHub, use:

```yaml
external_components:
  - source:
      type: git
      url: https://github.com/alex1255/esphome-dlet-ir-climate
      ref: v0.1.0
```

## Example

```yaml
remote_receiver:
  id: ir_rx
  pin:
    number: GPIO4
    inverted: true
  dump: all

remote_transmitter:
  id: ir_tx
  pin:
    number: GPIO5
    inverted: false
  carrier_duty_percent: 50%
  non_blocking: false

climate:
  - platform: dlet_ir
    name: "Klima Schlafzimmer"
    transmitter_id: ir_tx
    receiver_id: ir_rx
    default_vane: 2
    supports_heat: false
    supports_cool: true
    vane:
      name: "Klima Vane"
```

See [examples/ac-schlafzimmer.yaml](examples/ac-schlafzimmer.yaml) for a fuller configuration.

## External Temperature Sensor

The component inherits the standard `sensor:` option from ESPHome `climate_ir`.

```yaml
sensor:
  - platform: homeassistant
    id: schlafzimmer_temp
    entity_id: sensor.schlafzimmer_temperatur
    internal: true

climate:
  - platform: dlet_ir
    name: "Klima Schlafzimmer"
    transmitter_id: ir_tx
    receiver_id: ir_rx
    sensor: schlafzimmer_temp
    default_vane: 2
    supports_heat: false
    supports_cool: true
    vane:
      name: "Klima Vane"
```

## Protocol

Normal on-state frame:

```text
23 CB 26 01 00 24 MM TT FV 00 00 00 00 CS
```

Mappings:

```text
MM:
01 = Fan Only
02 = Dry
03 = Cool
08 = Auto

TT:
31 - target_temperature_c

FV:
(vane_index * 0x08) + fan_code

vane_index:
Auto = 0
1    = 1
2    = 2
3    = 3
4    = 4
5    = 5

fan_code:
Auto   = 0
Low    = 2
Medium = 3
High   = 5

CS:
sum byte[0..12] & 0xFF
```

Confirmed off frame:

```text
23 CB 26 01 00 20 01 07 3A 00 00 00 00 77
```

Detailed notes are in [docs/dlet_ir_protocol_notes.md](docs/dlet_ir_protocol_notes.md).
