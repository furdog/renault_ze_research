# Renault ZE research

> **TLDR** for those who hates long texts:
>
> CAN analysis results are available as ASCII diagrams.
> See also `Conventions` section for more details.
>
> Logs are available at `logs/` and fully documented (see: `logs/README.md`)

Researching various renault ZE vehicles, since there's not much info
about of them on the internet. And it's either very fragmented, incorrect
or incomplete.

I've doing ZE tuning and CAN filtering for pretty long time now and discovered
a lot of handy messages. But it was never properly organized and I lost
some knowledge and data over time. Pretty much data I had
was poorly documented and I didn't know if I can trust the results anyways.

So this is my attempt to make it fresh and clear with properly documented
research.

## Conventions

Every message will be displayed in ASCII diagram

- Known value bits are marked with letters:<br>
  `AAAA`, `BBBB`, `CCCC` for big endian values (most significant byte is first)<br>
  Example: {`0x07`, `0xD0`} == `2000d` where `0x07` is the most significant byte.<br>
  `aaaa`, `bbbb`, `cccc` for little endian values (least significant byte is first).<br>
  Example: {`0xD0`, `0x07`} == `3335d` where `0xD0` is the least significant byte.

- Unknown value bits are marked with `????`
- Initial values (after wakeup) marked as binary `1010`...
- `p/b` (per bit) = how many units of a value does a single bit contains.
  For example for `0.25A p/b` and `-500A` offset,
  a raw binary integer value of `2026` will contain:
  `2026 * 0.5 - 500 = 6.5`. Which means `6.5A`.

## Charging

### Prologue

When I was creating this research, I was mostly focused on charger side.
Because I was tuning CCS2 charger (ccs32clara/foccci) into Kangoo vehicle and
there has to be way to natively turn vehicle into charging mode.

I have done it before with my own chademo implementation,
but it only worked well on older vehicles where BCB communication line could be
easily disconnected and emulated. Newer vehicles does require MITM
filtering device, and i've found they often been failing without an obvious reason.
And there was also some changes made in new vehicle messages anyways.

While playing some BCB messages back to the vehicle and filtering
real BCB messages usually works, it's not reliable and the car
may stop charging randomly at some point.

Some of my implementation of charging emulation for both older (chademo) and
never (ccs2) could be found in my `ChademoBOX` or `CCSBox` repositories.
(seek `kangoo_charge_mode.h`). All emulators are just hardware agnostic FSM's
and can be easily transfered between projects. Keep in mind that `ChademoBOX`
is fully standalone device, while `CCSBox` is primarily a MITM filtering device,
which also interfaces with Css32clara, not a standalone charger.
Both projects are somewhat poorly documented and there's no publicly available
pcb layout. `I am sorry :(`

## Battery (WIP)

Battery initializes with message:

> 0x155: FF 8F FF 94 FF F8 03 FF

It's pretty clear what ranges are used for each signal.
Based on temporal analysis, i've found pretty much every value range:

```c
| 0x155, BMS, 10ms period, essential                                                                | Brief
| B0        | B1        | B2        | B3          | B4        | B5         | B6         | B7        | Byte index
| 1111 1111 | 1000 1111 | 1111 1111 | 10 01 01 00 | 1111 1111 | 1111 1 000 | 0000 000 1 | 1111 1111 | Initial value
| AAAA AAAA | ???? BBBB | BBBB BBBB | ?? ?? ?? ?? | CCCC CCCC | CCCC C ??? | ???? ??? D | DDDD DDDD | Decoded signal bits
  |-------|   |--| |--------------|   || || || ||   |----------------| |------------| |-----------|
  |           |    |                  |  |  |  |    |                  |              |
  |           |    Current,           |  |  |  |    SOC, 0.02% p/b     ?, static      Voltage, 0.5V p/b
  |           |    0.25A p/b,         |  |  |  |
  |           |    -500A offset       |  |  |  ?, static
  |           |                       |  |  |
  |           ?, static               |  |  ?, (May latch from 01b to 10b. Some sort of fault indication?)
  |                                   |  |
  Charger allowed input power,        |  ?, static.
  1/3kWt (0.333...) p/b               |
                                      ? (Latches from 10b to 01b at start)
```

What i lack here is the exact meaning of every value.

though pretty much everything works correctly on practice.
I can tell that Voltage and Current values are tend to be 100% exact.

SOC is kinda edgy, because i don't see any reason to use 13bit,
even though the range has been proven to take exactly 13bit.

Charging input power is also weird, but works well on practice too, filtering
it via MITM attack changes BCB charging output by this value.

Other values needs a lot of research.

The initial research for `0x155` was based on logs:<br>
`ch1_20261208_161206_SLEEP_CHARGE_START_STOP.scv` and<br>
`ch1_20261208_161206_SLEEP_CHARGE_START_STOP_SLEEP.csv`
