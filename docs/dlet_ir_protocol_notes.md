# D-let 2008 IR Protocol Notes

Working target: build an ESPHome `external_component` / `climate_ir`-style component for a D-let air conditioner.

## Device Label

Captured from the indoor unit type plate:

```text
Brand: D-LET / Dahua GmbH
Device: Klima-Splitgerät KF-25GW/HB (Innen-Einheit)
Indoor model: KF-25G/HB
Outdoor model: KF-25W/HB
Voltage: 220-230 V ~ 50 Hz
IP class: IPX4
Device type: Type I
Cooling capacity: 9000 BTU
Rated input power/current: 940 W / 4.4 A
Maximum input power/current: 1190 W / 5.7 A
Rated condition: indoor 32 C / 23 C, outdoor 43 C / 26 C
Airflow: 400 m3/h
Indoor noise level: <= 42 dB(A)
Refrigerant: R407C / 0.61 kg
Net weight: 8 kg
Production date: 02/2006
```

Note: User initially described it as D-let from 2008; the type plate production date says 02/2006.

## Captured Code Index

Use this section as the canonical log of every captured variant. For every new capture, store:

- Human-readable state.
- Original Pronto Hex.
- Decoded 14-byte frame.
- Byte diff against the closest reference.
- What was learned from that diff.

### C001 - On / 21 C / Cool / Fan Low / Wane 2

Status: decoded. State inferred from the 21-24 C temperature series; other settings assumed same as C004.

Decoded bytes:

```text
23 CB 26 01 00 24 03 0A 12 00 00 00 00 58
```

Raw Pronto:

```text
0000 006D 0072 0000 00A2 003F 0019 002C 0019 002D 0019 000C 001A 000B 001A 000C 001A 002C 0019 000C 001A 000B 001A 002C 0019 002C 0019 000C 001A 002D 0019 000C 0019 000D 001A 002D 0019 002C 0019 000B 001A 002C 0019 002C 0019 000C 001A 000B 001A 002D 0019 000C 0019 000D 001A 002C 0019 000C 0019 000D 001A 000C 001A 000B 001A 000C 001A 000B 001A 000C 0018 000D 001A 000C 001A 000B 001A 000C 001A 000B 001A 000C 001A 000B 001A 000C 001A 000B 001A 000C 0018 002D 0019 000C 001A 000B 001A 002D 0019 000C 0019 000D 001A 002C 0019 002C 0019 000B 001A 000C 001A 000B 001A 000C 001A 000B 001A 000C 001A 000B 001A 002D 0019 000C 001A 002C 0019 000C 001A 000C 001A 000B 001A 000C 0018 000D 001A 002D 0019 000C 0018 000D 001A 002D 0019 000C 001A 000B 001A 000D 001A 000C 001A 000C 001A 000B 001A 000C 001A 000B 001A 000C 0018 000E 001A 000C 001A 000C 001A 000C 001A 000B 001A 000C 001A 000B 001A 000D 001A 000B 001A 000C 001A 000B 001A 000C 0018 000D 001A 000C 001A 000B 001A 000C 001A 000B 001A 000C 0018 000D 001A 000C 001A 000B 001A 000C 001A 000B 001A 000D 001A 000B 001A 000D 001A 000B 001A 000D 0018 000D 001A 002C 001A 002B 001A 000C 001A 002C 001A 000C 001A 0180
```

### C002 - On / 22 C / Cool / Fan Low / Wane 2

Status: decoded. State inferred from the 21-24 C temperature series; other settings assumed same as C004.

Decoded bytes:

```text
23 CB 26 01 00 24 03 09 12 00 00 00 00 57
```

Raw Pronto:

```text
0000 006D 0072 0000 00A3 003E 0019 002D 0019 002C 0019 000C 001A 000C 001A 000B 001A 002C 0019 000B 001A 000C 0018 002D 0019 002C 0019 000C 001A 002C 0019 000C 001A 000C 001A 002C 0019 002C 0019 000C 001A 002C 0019 002D 0019 000B 001A 000C 001A 002C 0019 000C 001A 000C 001A 002C 0019 000C 001A 000C 001A 000B 001A 000C 0018 000D 001A 000C 001A 000B 001A 000C 001A 000B 001A 0009 001D 000B 001A 000C 001A 000B 001A 000C 001A 000B 001A 000D 0018 000D 001A 002D 0019 000C 001A 000B 001A 002D 0019 000B 001A 000C 001A 002C 0019 002C 0019 000C 001A 000B 001A 000C 001A 000B 001A 000C 001A 000B 001A 002D 0019 000B 001A 000C 001A 002C 0019 000C 001A 000C 001A 000B 001A 000C 0019 000D 001A 002C 0019 000C 0019 000D 001A 002D 0019 000C 001A 000B 001A 000C 001A 000C 001A 000C 001A 000B 001A 000C 001A 000B 001A 000C 0018 000D 001A 000C 001A 000C 001A 000C 001A 000B 001A 000C 001A 000B 001A 000C 001A 000B 001A 000C 001A 000C 001A 000C 001A 000B 001A 000C 0019 000D 001A 000D 0019 000C 001A 000C 001A 000B 001A 000D 001A 000B 001A 000D 0019 000C 001A 000C 001A 000B 001A 000D 001A 002D 0019 002D 0019 002C 0019 000D 0019 002C 0019 000C 0019 002D 0019 000D 001A 0180
```

### C003 - On / 23 C / Cool / Fan Low / Wane 2

Status: decoded. State inferred from the 21-24 C temperature series; other settings assumed same as C004.

Decoded bytes:

```text
23 CB 26 01 00 24 03 08 12 00 00 00 00 56
```

Raw Pronto:

```text
0000 006D 0072 0000 00A3 003E 0018 002E 0019 002C 0018 000E 0019 000E 001A 000C 001A 002D 0019 000C 001A 000D 001A 002D 0019 002D 0019 000C 001A 002D 0019 000C 001A 000C 001A 002D 0018 002D 0019 000E 001A 002C 0019 002D 0019 000C 001A 000D 001A 002C 0019 000D 0019 000D 001A 002E 0019 000C 001A 000D 001A 000C 001A 000D 001A 000C 001A 000D 001A 000C 001A 000E 001A 000C 001A 000D 0019 000D 001A 000D 001A 000C 001A 000D 001A 000C 001A 000E 001A 000C 001A 002D 0019 000C 001A 000D 001A 002C 0019 000D 001A 000C 001A 002E 0019 002C 0019 000D 001A 000C 001A 000D 0019 000D 001A 000D 0019 000D 0019 000E 0019 000D 0019 000E 0019 002D 0018 000E 0019 000D 0019 000E 0019 000D 0019 000E 0019 002D 0018 000D 0019 000E 0019 002D 0018 000D 001A 000D 001A 000C 001A 000E 0019 000D 0019 000E 0019 000D 0019 000E 0019 000D 0019 000E 0019 000D 0019 000F 0019 000D 0019 000E 0019 000D 0019 000E 0019 000D 0019 000E 0019 000D 0019 000F 0018 000D 0019 000E 0019 000D 0019 000E 0018 000D 0019 000E 0018 000D 0018 000E 0018 000D 0018 000E 0018 000E 0018 000F 0018 000E 0018 000F 0018 000E 0018 0010 0018 002D 0017 002E 0017 000F 0017 002D 0017 000F 0017 002E 0016 000F 0017 0180
```

### C004 - On / 24 C / Cool / Fan Low / Wane 2

Status: decoded. This is the main reference frame.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 12 00 00 00 00 55
```

Raw Pronto:

```text
0000 006D 0072 0000 00A1 003F 0019 002C 0019 002D 0019 000D 0017 000F 0018 000F 0019 002C 0018 000F 0018 000D 0019 002F 0018 002D 0019 000E 0019 002C 0018 000E 0019 000E 0019 002C 0019 002D 0018 000E 0018 002E 0018 002C 0018 000E 0018 000F 0019 002C 0018 000E 0018 000F 0018 002D 0017 000F 0018 000E 0019 000D 0019 000E 0018 000D 0019 000E 0018 000E 0019 000E 0018 000D 0018 000F 0017 000F 0019 000E 0019 000D 0018 000F 0019 000D 0018 0010 0018 000D 0019 002D 0019 000D 0018 000F 0019 002C 0019 000E 0018 000D 0018 002E 0018 002D 0018 000F 0017 000E 0018 000E 0017 000E 0019 000F 0017 000D 0019 002D 0018 002C 0018 002E 0019 000E 0019 000D 0019 000E 0019 000D 0019 000E 0017 000E 0019 002D 0019 000E 0017 000E 0019 002D 0018 000E 0018 000D 0019 000E 0018 000F 0018 000F 0018 000E 0018 000F 0018 000E 0017 000F 0017 000E 0019 000E 0018 000E 0018 000F 0018 000E 0018 000E 0018 000E 0018 000F 0018 000D 0018 000E 0017 000E 0018 000F 0017 000F 0018 000F 0017 000D 0018 000F 0017 000E 0017 0010 0017 000F 0017 000E 0018 000E 0018 000F 0017 000E 0018 000F 0017 000E 0017 000F 0017 002D 0017 000F 0017 002E 0017 000F 0016 002E 0017 000F 0017 002D 0017 000F 0017 0180
```

### C005 - Off / 24 C / Cool / Fan Low / Wane 2

Status: decoded from ESPHome receiver log. Label assumes this was the requested first capture: Power Off from the C004 reference state.

Decoded bytes:

```text
23 CB 26 01 00 80 0C 1C 48 00 00 00 00 44
```

Diff against C004:

```text
byte[5]  24 -> 80
byte[6]  03 -> 0C
byte[7]  07 -> 1C
byte[8]  12 -> 48
byte[13] 55 -> 44
```

Notes:

- This looks like a distinct off-command frame, not just a single power bit in the normal on-state frame.
- The previously confirmed checksum rule for C001-C004 (`sum byte[0..12] & 0xFF`) does not match this frame: sum is `05`, received byte[13] is `44`.
- Keep this checksum/open question until more non-temperature captures are available. It may be a different command class, a decode edge case, or another checksum rule for off/control frames.
- ESPHome log reported `Beo4: n_sym=228` and Pronto `0072`, so use the 114 pairs indicated by the Pronto header. The pasted log contained 4 extra trailing words after the declared frame.

Raw Pronto:

```text
0000 006D 0072 0000 00A2 0040 0017 002E 0017 002D 0017 000E 0019 000E 0018 000D 0019 002E 0017 000D 0019 000E 0017 002F 0017 002E 0017 000D 0018 002D 0017 000E 0019 000E 0018 002D 0017 002E 0017 000E 0018 002D 0017 002E 0017 000D 0019 000E 0018 002D 0017 000E 0019 000E 0018 002D 0017 000E 0019 000E 0018 000D 0019 000E 0017 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 002F 0017 000E 0018 000D 0019 002E 0017 002D 0017 000E 0018 000D 0019 000E 0017 000E 0019 000E 0018 000D 0019 002E 0017 002D 0017 002E 0017 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 000E 0019 002E 0017 000E 0017 000E 0019 002E 0017 000D 0018 000D 0019 000E 0018 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 000E 0018 000E 0018 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0016 000F 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 002C 0017 000F 0018 000E 0018 000D 0019 002D 0018 000D 0018 002D 0018 000D 0018 0181
```

### C006 - On / 24 C / Cool / Fan Low / Wane 2

Status: decoded from ESPHome receiver log. This was captured by pressing Power On after C005 Off.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 12 00 00 00 00 55
```

Diff against C004:

```text
none
```

Notes:

- Power On sends the normal full-state frame, identical to C004.
- This confirms that Off is the special case; On states can likely be generated normally from the state bytes and checksum.

Raw Pronto:

```text
0000 006D 0072 0000 00A1 0041 0017 002E 0017 002D 0017 000E 0018 000D 0019 000E 0017 002F 0017 000E 0018 000D 0019 002E 0017 002D 0017 000E 0018 002D 0017 000E 0019 000E 0018 002D 0017 002E 0017 000E 0019 002E 0017 002D 0017 000E 0018 000D 0019 002E 0017 000D 0019 000E 0018 002E 0017 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 000E 0019 000E 0018 000E 0019 000E 0018 002D 0017 000E 0018 000D 0019 002E 0017 000D 0019 000E 0018 002E 0017 002E 0017 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 002F 0017 002E 0017 002E 0017 000D 0019 000E 0017 000E 0019 000E 0018 000D 0019 000E 0018 002D 0017 000E 0019 000E 0018 002D 0017 000E 0019 000E 0018 000D 0019 000F 0018 000D 0019 000E 0017 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000F 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 001A 000D 0019 000E 0018 000D 0019 000E 0017 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000F 0018 000D 0019 000E 0018 000D 0019 000E 0017 000E 0019 000E 0018 000D 0019 002F 0017 000D 0019 002E 0017 000D 0019 002E 0017 000D 0018 002D 0017 000E 0019 0181
```

### C007 - On / 24 C / Cool / Fan Stufe 2 / Wane 2

Status: decoded from ESPHome receiver log. Captured while cycling fan from Low toward Auto.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 13 00 00 00 00 56
```

Diff against C004:

```text
byte[8]  12 -> 13
byte[13] 55 -> 56
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.
- This confirms `byte[8]` carries at least the fan setting for this state family.

Raw Pronto:

```text
0000 006D 0072 0000 00A1 0040 0017 002E 0017 002D 0017 000E 0018 000D 0019 000E 0018 002D 0017 000E 0018 000D 0019 002F 0017 002D 0017 000E 0019 002E 0017 000D 0017 000E 0019 002E 0017 002E 0017 000D 0019 002E 0017 002D 0017 000E 0018 000D 0019 002E 0017 000E 0017 000E 0019 002E 0017 000D 0018 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000E 0019 000E 0018 002D 0017 000E 0019 000E 0018 002D 0017 000E 0018 000D 0019 002F 0017 002D 0017 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 002E 0017 002E 0017 002D 0017 000E 0017 000E 0018 000E 0018 000D 0018 000F 0018 002D 0017 002E 0016 000E 0018 000F 0017 002D 0016 0010 0016 000E 0018 000F 0016 000E 0017 0010 0016 000E 0018 000F 0016 000F 0017 000F 0015 0010 0017 0010 0017 000F 0017 000F 0017 000E 0017 000F 0017 000E 0017 000F 0017 000D 0019 000F 0016 000F 0018 000E 0018 000D 0019 000F 0015 000F 0019 000F 0017 000D 0019 000F 0017 000D 0019 000F 0017 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000E 0018 002D 0018 002D 0018 000D 0019 002D 0018 000D 0019 002D 0018 000D 0018 0181
```

### C008 - On / 24 C / Cool / Fan Stufe 3 / Wane 2

Status: decoded from ESPHome receiver log. Captured while cycling fan from Low toward Auto.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 15 00 00 00 00 58
```

Diff against C004:

```text
byte[8]  12 -> 15
byte[13] 55 -> 58
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.
- `byte[8] = 15` is currently mapped as fan Stufe 3.

Raw Pronto:

```text
0000 006D 0072 0000 00A1 0041 0017 002D 0017 002E 0017 000E 0017 000C 001B 000E 0018 002D 0017 000B 001C 000D 0019 002F 0017 002D 0017 000B 001B 002D 0017 000E 0019 000E 0018 002D 0017 002E 0017 000E 0019 002E 0017 002D 0017 000E 0018 000D 0019 002E 0017 000D 0019 000E 0018 002E 0017 000E 0018 000D 0019 000E 0018 000D 0019 000A 001C 000D 0019 000E 0018 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 000E 0019 000E 0018 000E 0019 000E 0018 002D 0017 000B 001B 000D 0019 002E 0017 000D 0019 000E 0018 002E 0017 002E 0017 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 002F 0017 002E 0017 002E 0017 000D 0018 000F 0017 000E 0018 000E 0018 000D 0019 002E 0016 000E 0018 002E 0017 000E 0017 002E 0016 000E 0018 000F 0016 000F 0017 000E 0018 000D 0018 0010 0017 000D 0019 000F 0016 000F 0016 0010 0017 000F 0016 0011 0015 000F 0017 0010 0016 000F 0016 0010 0016 000F 0016 0010 0016 0010 0016 0010 0016 000F 0016 0010 0016 000F 0016 0010 0016 000F 0016 0010 0016 000F 0017 0010 0016 000F 0017 000F 0015 0010 0017 000F 0016 000F 0017 000F 0017 000E 0017 0010 0017 000E 0017 000F 0017 002D 0018 002E 0018 000F 0017 002D 0016 0010 0017 0181
```

### C009 - On / 24 C / Cool / Fan Auto / Wane 2

Status: decoded from ESPHome receiver log. Captured after cycling fan through Stufe 2 and Stufe 3 to Auto.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 10 00 00 00 00 53
```

Diff against C004:

```text
byte[8]  12 -> 10
byte[13] 55 -> 53
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.
- Fan mapping so far:
  - Auto: `byte[8] = 10`
  - Low / Stufe 1: `byte[8] = 12`
  - Stufe 2: `byte[8] = 13`
  - Stufe 3: `byte[8] = 15`
- There may be an unused/missing `14` value, or the device may encode fan levels non-linearly.

Raw Pronto:

```text
0000 006D 0072 0000 00A1 0040 0017 002E 0017 002D 0017 000E 0018 000D 0019 000E 0018 002D 0017 000E 0018 000D 0019 002F 0017 002D 0017 000E 0019 002E 0017 000E 0017 000E 0019 002E 0017 002E 0017 000D 0019 002E 0017 002D 0017 000E 0018 000D 0019 002E 0017 000D 0017 000E 0019 002E 0017 000E 0017 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000E 0019 000E 0018 002D 0017 000E 0019 000E 0018 002D 0017 000E 0018 000D 0019 002F 0017 002D 0017 000E 0019 000E 0017 0010 0019 000E 0018 000D 0019 000E 0018 002D 0017 002E 0017 002D 0017 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 002D 0016 000F 0018 000E 0018 000D 0019 000F 0017 000E 0018 000E 0017 000E 0018 000E 0017 000E 0018 000E 0018 000D 0018 0010 0018 000D 0019 000E 0017 000E 0018 0010 0017 000D 0018 000E 0018 000D 0018 0011 0016 000E 0018 000F 0017 000D 0018 0010 0016 000E 0018 000E 0016 000F 0018 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 002F 0017 002C 0018 000E 0018 000D 0019 002D 0018 000D 0019 002D 0018 000D 0019 0181
```

### C010 - On / 24 C / Cool / Fan Low / Wane 1

Status: decoded from ESPHome receiver log. Label assumes this was the requested Wane 1 capture after returning to the reference state.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 0A 00 00 00 00 4D
```

Diff against C004:

```text
byte[8]  12 -> 0A
byte[13] 55 -> 4D
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.
- `byte[8]` appears to contain a combined fan/vane value, not fan alone.
- Current low-fan vane mapping:
  - Wane 1: `byte[8] = 0A`
  - Wane 2: `byte[8] = 12`

Raw Pronto:

```text
0000 006D 0072 0000 00A1 0040 0017 002E 0017 002D 0017 000E 0018 000C 001A 000E 0018 002D 0017 000E 0018 000D 0019 002F 0017 002D 0017 000E 0019 002E 0017 000E 0017 000E 0019 002E 0017 002E 0017 0008 001D 002E 0017 002D 0017 000E 0018 0008 001D 002E 0017 000D 0017 000E 0019 002E 0017 000E 0017 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 000E 0019 000B 001C 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000E 0019 000E 0018 002D 0017 000E 0019 000E 0018 002D 0017 000E 0018 000D 0019 002F 0017 002D 0016 000F 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 002E 0017 002E 0017 002D 0017 000E 0018 000D 0019 000E 0018 000D 0019 000E 0018 000D 0019 002E 0017 000E 0018 002D 0017 000F 0017 000E 0017 000E 0019 000E 0017 000E 0019 000E 0018 000D 0019 000E 0018 000D 0019 000E 0017 000E 0018 000E 0018 000E 0018 000E 0017 000E 0018 000F 0017 000E 0018 0010 0017 000D 0019 000F 0016 000E 0018 000E 0017 000E 0018 000F 0016 000F 0016 0010 0016 000E 0017 0010 0016 0010 0016 0010 0016 000F 0017 000F 0016 000F 0016 0010 0015 0010 0017 000F 0017 002E 0016 0010 0016 002E 0017 002E 0017 000F 0015 0010 0017 002E 0017 000F 0016 0181
```

### C011 - On / 24 C / Cool / Fan Low / Wane 2

Status: decoded from the Wane 2 -> 3 -> 4 -> 5 -> Auto sequence. Duplicate of C004/C006, kept to document the capture sequence.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 12 00 00 00 00 55
```

Diff against C004:

```text
none
```

Raw log source:

```text
work/capture_wane_2_3_4_5_auto_raw_log.txt, frame 1
```

### C012 - On / 24 C / Cool / Fan Low / Wane 3

Status: decoded from the Wane 2 -> 3 -> 4 -> 5 -> Auto sequence.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 1A 00 00 00 00 5D
```

Diff against C004:

```text
byte[8]  12 -> 1A
byte[13] 55 -> 5D
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.

Raw log source:

```text
work/capture_wane_2_3_4_5_auto_raw_log.txt, frame 2
```

### C013 - On / 24 C / Cool / Fan Low / Wane 4

Status: decoded from the Wane 2 -> 3 -> 4 -> 5 -> Auto sequence.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 22 00 00 00 00 65
```

Diff against C004:

```text
byte[8]  12 -> 22
byte[13] 55 -> 65
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.

Raw log source:

```text
work/capture_wane_2_3_4_5_auto_raw_log.txt, frame 3
```

### C014 - On / 24 C / Cool / Fan Low / Wane 5

Status: decoded from the Wane 2 -> 3 -> 4 -> 5 -> Auto sequence.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 2A 00 00 00 00 6D
```

Diff against C004:

```text
byte[8]  12 -> 2A
byte[13] 55 -> 6D
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.

Raw log source:

```text
work/capture_wane_2_3_4_5_auto_raw_log.txt, frame 4
```

### C015 - On / 24 C / Cool / Fan Low / Wane Auto

Status: decoded from the Wane 2 -> 3 -> 4 -> 5 -> Auto sequence.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 02 00 00 00 00 45
```

Diff against C004:

```text
byte[8]  12 -> 02
byte[13] 55 -> 45
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.
- This is Wane/Vane Auto, not Fan Auto. Fan remains Low.

Raw log source:

```text
work/capture_wane_2_3_4_5_auto_raw_log.txt, frame 5
```

### C016 - On / 24 C / Dry / Fan Low / Wane 2

Status: decoded from the Cool -> Dry -> Fan -> Umluft?/Auto? -> Cool mode sequence.

Decoded bytes:

```text
23 CB 26 01 00 24 02 07 12 00 00 00 00 54
```

Diff against C004:

```text
byte[6]  03 -> 02
byte[13] 55 -> 54
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.
- Confirms `byte[6]` as mode byte.

Raw log source:

```text
work/capture_mode_cool_dry_fan_auto_cool_raw_log.txt, frame 1
```

### C017 - On / 24 C / Fan Mode / Fan Low / Wane 2

Status: decoded from the Cool -> Dry -> Fan -> Umluft?/Auto? -> Cool mode sequence.

Decoded bytes:

```text
23 CB 26 01 00 24 01 07 12 00 00 00 00 53
```

Diff against C004:

```text
byte[6]  03 -> 01
byte[13] 55 -> 53
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.
- Confirms `byte[6] = 01` for fan-only mode.

Raw log source:

```text
work/capture_mode_cool_dry_fan_auto_cool_raw_log.txt, frame 2
```

### C018 - On / 24 C / Umluft? Auto? / Fan Low / Wane 2

Status: decoded from the Cool -> Dry -> Fan -> Umluft?/Auto? -> Cool mode sequence. Exact remote label should be confirmed.

Decoded bytes:

```text
23 CB 26 01 00 24 08 07 12 00 00 00 00 5A
```

Diff against C004:

```text
byte[6]  03 -> 08
byte[13] 55 -> 5A
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.
- User described this mode as "Umluft?". This may correspond to Auto, Heat, or another mode depending on the remote icon/label. Confirm before final ESPHome mapping.

Raw log source:

```text
work/capture_mode_cool_dry_fan_auto_cool_raw_log.txt, frame 3
```

### C019 - On / 24 C / Cool / Fan Low / Wane 2

Status: decoded from the Cool -> Dry -> Fan -> Umluft?/Auto? -> Cool mode sequence. Duplicate of C004/C006, kept to document the mode cycle returning to Cool.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 12 00 00 00 00 55
```

Diff against C004:

```text
none
```

Raw log source:

```text
work/capture_mode_cool_dry_fan_auto_cool_raw_log.txt, frame 4
```

### C020 - On / 24 C / Cool / Fan Auto / Wane Auto

Status: confirmed by clean recapture. Earlier pasted receiver log was incomplete/truncated; clean recapture has full 232 words.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 00 00 00 00 00 43
```

Diff against C004:

```text
byte[8]  12 -> 00
byte[13] 55 -> 43
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.
- Confirms `byte[8] = 00` for Fan Auto + Wane Auto.
- Confirms the combined fan/wane formula for the all-auto case:
  - Wane Auto base: `0x00`
  - Fan Auto code: `0x00`
  - Combined byte[8]: `0x00`

### C021 - On / 24 C / Cool / Fan Stufe 2 / Wane 3

Status: decoded from ESPHome receiver log.

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 1B 00 00 00 00 5E
```

Diff against C004:

```text
byte[8]  12 -> 1B
byte[13] 55 -> 5E
```

Notes:

- Checksum matches `sum byte[0..12] & 0xFF`.
- Confirms the combined fan/wane formula:
  - Wane 3 base: `0x18`
  - Fan Stufe 2 code: `0x03`
  - Combined byte[8]: `0x18 + 0x03 = 0x1B`

## Confirmed Signal Format

- Input sequences are Pronto Hex IR codes.
- Carrier: `0000 006D` -> about 38 kHz.
- Each captured frame has 232 Pronto words.
- One frame decodes to 14 bytes / 112 bits.
- Data is LSB-first per byte.
- Timing is Mitsubishi-like:
  - Header mark/space around 3.9-4.2 ms / 1.5-1.7 ms.
  - Bit mark around 430-650 us depending on Pronto conversion/capture tolerance.
  - `0` has short space around 300-400 us.
  - `1` has long space around 1100-1250 us.
- Captured timing jitter such as `0018` vs `0019` or `000C` vs `000D` is normal and not semantically relevant.

## Known Base Frame

Reference state:

- Power: On
- Temperature: 24 C
- Mode: Cool
- Fan: Low
- Wane/Vane: position 2 from top

Decoded bytes:

```text
23 CB 26 01 00 24 03 07 12 00 00 00 00 55
```

## Temperature Mapping

Confirmed from 21, 22, 23, 24 C captures:

```text
byte[7] = 31 - target_temperature_c
```

Examples:

```text
21 C -> byte[7] = 0A, checksum 58
22 C -> byte[7] = 09, checksum 57
23 C -> byte[7] = 08, checksum 56
24 C -> byte[7] = 07, checksum 55
```

Likely next values:

```text
20 C -> byte[7] = 0B, checksum 59
25 C -> byte[7] = 06, checksum 54
26 C -> byte[7] = 05, checksum 53
27 C -> byte[7] = 04, checksum 52
28 C -> byte[7] = 03, checksum 51
```

## Checksum

Confirmed:

```text
byte[13] = sum(byte[0]..byte[12]) & 0xFF
```

For the 24 C reference:

```text
23 + CB + 26 + 01 + 00 + 24 + 03 + 07 + 12 + 00 + 00 + 00 + 00 = 55 mod 256
```

## Relationship To ESPHome Mitsubishi

The frame starts with the same marker bytes used by ESPHome Mitsubishi:

```text
23 CB 26 01 00
```

ESPHome `mitsubishi` is therefore the closest known family/template.

Important differences:

- ESPHome Mitsubishi uses 18 bytes.
- This D-let protocol uses 14 bytes.
- ESPHome Mitsubishi temperature is normal `temp - 16`.
- D-let temperature is inverted `31 - temp`.

Conclusion: ESPHome `platform: mitsubishi` is worth a quick experiment, but likely will not work correctly. Best final approach is a custom/local ESPHome external component, tentatively named `dlet_ir`, based on Mitsubishi-style transmission but with 14-byte frames and D-let byte mappings.

## Current Byte Map Hypothesis

```text
byte[0]  = 23 constant / protocol marker
byte[1]  = CB constant / protocol marker
byte[2]  = 26 constant / protocol marker
byte[3]  = 01 constant or model/version
byte[4]  = 00 constant
byte[5]  = 24 unknown, likely power/mode/flags
byte[6]  = 03 unknown, likely mode/fan/flags
byte[7]  = temperature, confirmed as 31 - temp C
byte[8]  = 12 unknown, likely fan and/or vane
byte[9]  = 00 unknown, maybe timer/options
byte[10] = 00 unknown, maybe timer/options
byte[11] = 00 unknown, maybe timer/options
byte[12] = 00 unknown, maybe timer/options
byte[13] = checksum, confirmed
```

## Confirmed Mode Mapping

`byte[6]` is the mode byte for normal on-state frames.

Confirmed with 24 C, Fan Low, Wane 2:

```text
Fan Only                -> byte[6] = 01
Dry                     -> byte[6] = 02
Cool                    -> byte[6] = 03
Four-arrows-circle mode -> byte[6] = 08
```

Open:

```text
Heat mode not supported by this device.
byte[6] = 08 is shown on the remote as four arrows around four corners in a circle. Likely ESPHome climate mode candidate: AUTO, but confirm from real unit behavior if possible.
```

## Confirmed Fan And Wane Mapping

`byte[8]` combines Wane/Vane position and fan setting.

Confirmed with Mode Cool, 24 C, Fan Low:

```text
Wane Auto -> byte[8] = 02
Wane 1    -> byte[8] = 0A
Wane 2    -> byte[8] = 12
Wane 3    -> byte[8] = 1A
Wane 4    -> byte[8] = 22
Wane 5    -> byte[8] = 2A
```

Wane pattern:

```text
byte[8] = 0x02 + (wane_index * 0x08)

where:
Wane Auto index = 0
Wane 1 index    = 1
Wane 2 index    = 2
Wane 3 index    = 3
Wane 4 index    = 4
Wane 5 index    = 5
```

Confirmed with Mode Cool, 24 C, Wane 2:

```text
Fan Auto  -> byte[8] = 10
Fan Low   -> byte[8] = 12
Fan 2     -> byte[8] = 13
Fan 3     -> byte[8] = 15
```

Confirmed combined formula:

```text
byte[8] = (wane_index * 0x08) + fan_code

wane_index:
Auto = 0
1    = 1
2    = 2
3    = 3
4    = 4
5    = 5

fan_code:
Auto    = 0
Low     = 2
Stufe 2 = 3
Stufe 3 = 5
```

Cross-check:

```text
Fan Stufe 2 + Wane 3 -> 0x18 + 0x03 = 0x1B, confirmed by C021.
Fan Auto + Wane Auto -> 0x00 + 0x00 = 0x00, confirmed by C020.
```

## Needed Captures

Capture sequences with only one parameter changed from the reference state when possible:

```text
Reference: On / 24 C / Cool / Fan Low / Wane 2

Power Off / 24 C / Cool / Fan Low / Wane 2
On / 24 C / Heat / Fan Low / Wane 2
On / 24 C / Dry / Fan Low / Wane 2
On / 24 C / Fan Only / Fan Low / Wane 2
On / 24 C / Auto / Fan Low / Wane 2

On / 24 C / Cool / Fan Auto / Wane 2
On / 24 C / Cool / Fan Medium / Wane 2
On / 24 C / Cool / Fan High / Wane 2

On / 24 C / Cool / Fan Low / Wane 1
On / 24 C / Cool / Fan Low / Wane 3
On / 24 C / Cool / Fan Low / Wane 4
On / 24 C / Cool / Fan Low / Swing on, if available
```

## Capture Session Procedure

Rule for all captures:

- Start from the reference state whenever possible: On / 24 C / Cool / Fan Low / Wane 2.
- Change only one parameter per capture.
- Record the Pronto/raw code immediately with a short label.
- If the remote sends the full state after every button press, one capture per final state is enough.
- If a code looks much shorter than the known 232-word Pronto frames, it may be a repeat/hold code; press briefly and capture the full frame.

Recommended capture order:

```text
C005: Off / 24 C / Cool / Fan Low / Wane 2
C006: On / 24 C / Cool / Fan Auto / Wane 2
C007: On / 24 C / Cool / Fan Medium / Wane 2
C008: On / 24 C / Cool / Fan High / Wane 2
C009: On / 24 C / Cool / Fan Low / Wane 1
C010: On / 24 C / Cool / Fan Low / Wane 3
C011: On / 24 C / Cool / Fan Low / Wane 4
C012: On / 24 C / Cool / Fan Low / Swing enabled, if available
C013: Heat mode is not supported by this device.
C014: On / 24 C / Dry / Fan Low / Wane 2
C015: On / 24 C / Fan Only / Fan Low / Wane 2
C016: On / 24 C / Auto or byte[6]=08 mode / Fan Low / Wane 2
```

Optional later captures:

```text
Timer on/off
Sleep mode
Turbo/powerful mode
Eco mode
Ion/filter/light buttons, if the remote has them
```

## ESPHome Implementation Plan

## Current ESPHome Setup Snapshot

User runs ESPHome as the Home Assistant Add-on.

Current practical ESP device/config:

```text
ESPHome node name: ac-schlafzimmer
Friendly name: ac_schlafzimmer
Board: esp32-c3-devkitm-1
Framework: esp-idf
IR receiver: GPIO4, inverted true, dump all
IR transmitter: GPIO5, inverted false, carrier duty 50%
```

The current YAML with working Pronto template buttons was saved here:

```text
work/current_esphome_pronto_buttons.yaml
```

Current button approach:

```text
Klima Aus
Klima 21 Grad
Klima 22 Grad
Klima 23 Grad
Klima 24 Grad
```

Important note:

```text
The saved "Klima Aus" Pronto string contains one apparent typo: `001B 02B`.
It should likely be `001B 002B`, but the original snapshot was preserved unchanged.
The old working "Klima Aus" Pronto button decodes to:
23 CB 26 01 00 20 01 07 3A 00 00 00 00 77

The first ESPHome driver originally used the receiver-captured off-like frame:
23 CB 26 01 00 80 0C 1C 48 00 00 00 00 44

Real-unit test on 2026-06-04 showed that the driver off frame did not switch the unit off, while the old Pronto button did. The driver should therefore use the old working button's decoded frame:
23 CB 26 01 00 20 01 07 3A 00 00 00 00 77
```

Home Assistant Add-on local external component layout should likely be:

```text
/config/esphome/ac-schlafzimmer.yaml
/config/esphome/components/dlet_ir/
```

And YAML:

```yaml
external_components:
  - source:
      type: local
      path: components
```

This avoids needing an ESPHome fork during development.

## ESPHome Implementation Plan

1. Decode all provided Pronto sequences into bytes.
2. Diff byte/bit changes against the 24 C reference.
3. Build a small `external_components` component:
   - platform: `dlet_ir`
   - climate entity exposed to Home Assistant
   - transmit only first; receiver support can come later
   - supports selected modes/fan/vane values once mapped
4. Generate 14-byte frame dynamically.
5. Send with 38 kHz Mitsubishi-like timing.
6. Compute checksum as sum of bytes 0-12.
