# Renault ZE research

> [!IMPORTANT]
> **WIP** The repository currently is in work in progress state
>
> **TLDR** for those who hates long texts:<br>
> ~~CAN analysis results are available as `ASCII` diagrams.~~<br>
> ~~See also `Conventions` section for more details.~~
>
> CAN Analysis is now moved to `renault_ze.dbc`.
> Use any dbc viewer to observe results.
>
> Logs are available at `logs/` and fully documented (see: `logs/README.md`)
>
> Third party research data available at `resources/`

> [!NOTE]
No LLM has been used in this research. All the data gained below is
a legacy of research done before me, as well as my own effort.

Researching various renault ZE vehicles, since there's not much info
about of them on the internet. And it's either very fragmented, incorrect
or incomplete.

I've doing ZE tuning and CAN filtering for pretty long time now and discovered
a lot of handy messages. But it was never properly organized and I lost
some knowledge and data over time. Pretty much data I had
was poorly documented and I didn't know if I can trust the results anyways.

So this is my attempt to make it fresh and clear with properly documented
research.

## General observations
> 28.12.2026

Pretty much every Renault ZE message MAY contain binary status signals.
Such signals are often encoded in two bits. Their meaning is usually next:
- 0: "UNSET" `# It usually means that value is not present in system. `
- 1: "FALSE"
- 2: "TRUE"
- 3: "INVALID". `# Set during initialization, or while some critical error`
I have decided to name every unknown signal like this with "latch_unk(0..9)"
prefix. I have not applied this rule to older signals yet.

Almost every integer is unsigned. And if signed -
offset is often used rather than conventional sign bit.
Don't expect data to be byte aligned. It's pretty much unaligned and abuses
non-standard 7-9-13bit signals, which makes reverse engineering significally
harder since data packed very tightly.

## Conventions
> This section and everything below it is considered outdated since 28.12.2026
> and will no longer receive significant updates. See header for more info.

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

Every message must be documented with the next sections:
`After wake up`, `Diagram`, `Interpretation`,
`Temporal behaviour`, `Relationships`

## Charging
> This section and everything below it is considered outdated since 28.12.2026
> and will no longer receive significant updates. See header for more info.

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

### Frame 0x1C7
> This section and everything below it is considered outdated since 28.12.2026
> and will no longer receive significant updates. See header for more info.

Older vehicles have 4 bytes length.
6 bytes Introduced in Z.E. 33 models (from around 2017 onward)

The initial research is based on logs:
1. `ch1_20261208_161206_SLEEP_CHARGE_START_STOP_SLEEP.csv`
2. `ch1_20261208_164804_CHARGE_START_FROM_SLLEP.csv`

#### After wake up
> 00 83 FF CE FE 00

#### Diagram
```C
| 0x1C7, BCB, 10ms period, significance is unknown                             | Brief
| B0          | B1          | B2        | B3          | B4         | B5        | Byte index
| 00 00 00 00 | 10 00 00 11 | 1111 1111 | 11 00 111 0 | 1111 111 0 | 0000 0000 | Initial value
| AA AA AA AA | AA AA AA ?? | ???? ???? | ?? ?? BBB ? | CCCC CCC ? | ???? ???? | Signal ID
  || || || ||   || || || |-----------------| || |-| |   |------| |-----------|
  |/ |/ |/ |/   |/ |/ |/ |                   |/ |   |   |        |
  |  |  |  |    |  |  |  ?, Static           |  |   |   PWM,     ?, Static
  |  |  |  |    |  |  |                      |  |   |   %p/b 
  |  |  |  |    |  |  |                      |  |   |    
  Loolks like some unknown                   |  |   ?, Static
  sensor statuses                            |  |
  00b - no data available                    | BCB state
  10b - status OK                            |
  01b - unknown/fault?                       ?, Static
  11b - unknown/fault?                       
```

#### Interpretation
I've found that BCB state has few possible values:
- `001b` - Looks like connector is plugged in?
- `010b` - Actively charging
- `100b` - No connector plugged in?

At the same time when connector goes missing, signal `C`
is set to `1111111b`.

The signal `C` does report `PWM` value in percentage, It's been confirmed.

I've also have found that vehicle doesn't really care much about this message

### Frame 0x428
> This section and everything below it is considered outdated since 28.12.2026
> and will no longer receive significant updates. See header for more info.

7 byte dlc in old vehicles
8 byte dlc in in Z.E. 33 models (from around 2017 onward)

### Frame 0x429
> This section and everything below it is considered outdated since 28.12.2026
> and will no longer receive significant updates. See header for more info.

Static for all vehicles. Importance has not been proven.
Not found in Z.E. 33 models (from around 2017 onward)

#### After wake up
> FF FF FF FF FF 3F 3F FF

### Frame 0x4F7 (WIP)
> This section and everything below it is considered outdated since 28.12.2026
> and will no longer receive significant updates. See header for more info.

### Frame 0x42F
> This section and everything below it is considered outdated since 28.12.2026
> and will no longer receive significant updates. See header for more info.

Introduced in Z.E. 33 models (from around 2017 onward)

The initial research is based on logs:
1. `ch1_20261208_161206_SLEEP_CHARGE_START_STOP_SLEEP.csv`

#### After wake up
> FF AE FF FF FF F8 

#### Diagram
```C
| 0x42F, BCB, 100ms period, significance is unknown                       | Brief
| B0        | B1         | B2        | B3         | B4        | B5        | Byte index
| 1111 1111 | 1 010 1110 | 1111 1111 | 11 11 1111 | 1111 1111 | 1111 1000 | Initial value
| GGGG GGGG | G ??? ?BB? | FFFF FFFF | FF ?? AA?? | A??? EEEE | EEEE E??? | Signal ID
  |-----------| |------|   |------------| |------------| |-----------|
  |             |||  ||    |              |              |
  ?, integer    ||/  |/    AC Voltage     ?, Flags       AC Current 0.1A p/b
                |/   |     0.5V p/b
                |    |
                |    ?, Charger sign blinks on dash if 11b (00b doesn't)
                |
                ?, Static
```

#### Interpretation
`G` and `F` and `E` are clearly integer values. Looks like they're related
to charger current/voltage/power or some other `sensor` parameters.

Ranges `A` and `B` contain binary flags.

I've found value that corresponds to current. Not sure if it's DC or AC current
component though... 1/18 divisor looks strange for DC, So i decided to use
1/10divisor which looks more plausible and fits AC current.
At the start and at the end both values are set to maximum.
Either invalidated, or multiplexed, or set to -1?

I've found that `F` does looks like an `AC` grid voltage
The signal `G` does repeat `AC` grid voltage by some degree. What's that?

#### Temporal behaviour
- Signals `G` and `B` and `A` switch from initial state to working state after
first frame.
- Signals `F` and `E` switch from initial state to working state in about<br>
`0.86s` for `log #1` after wake up.

- Signal `E` switches from working state to zero state after<br>
`12.46249s` for `log #1` after wake up.
- Signal `G` switches from working state to zero state after<br>
`12.66261s` for `log #1` after wake up.
- Signal `F` switches from working state to zero state after<br>
`12.76267s` for `log #1` after wake up.
(Charging ends? #1)

- Signal `A` switch from working state to zero state after<br>
`15.26415s` for `log #1` after wake up. Sinal `F` is set to maximum value.
And the next frame after(`15.36421s`), `E` is set to maximum value.
(Plug released? #2)

#### Relationships
Signals `G` and `B` and `A` are changed at the same time.
Singal `E` is related to battery current in `0x155` message.
Signal `G` is closely related to signal `F`

(WIP)

## Battery

### Frame 0x155
> This section and everything below it is considered outdated since 28.12.2026
> and will no longer receive significant updates. See header for more info.

#### After wake up
> FF 8F FF 94 FF F8 03 FF

It's pretty clear what ranges are used for each signal.
Based on temporal analysis, i've found pretty much every value range:

#### Diagram
```c
| 0x155, BMS, 10ms period, essential                                                                | Brief
| B0        | B1        | B2        | B3          | B4        | B5         | B6         | B7        | Byte index
| 1111 1111 | 1000 1111 | 1111 1111 | 10 01 01 00 | 1111 1111 | 1111 1 000 | 0000 00 11 | 1111 1111 | Initial value
| AAAA AAAA | ???? BBBB | BBBB BBBB | EE ?? FF ?? | CCCC CCCC | CCCC C ??? | ???? ?? DD | DDDD DDDD | Signal ID
  |-------|   |--| |--------------|   |/ |/ |/ |/   |----------------| |-----------| |------------|
  |           |    |                  |  |  |  |    |                  |             |
  |           |    Current,           |  |  |  |    SOC, 0.02% p/b     ?, static     Voltage, 0.5V p/b
  |           |    0.25A p/b,         |  |  |  |
  |           |    -500A offset       |  |  |  ?, static
  |           |                       |  |  |
  |           ?, static               |  |  ?, (May latch from 01b to 10b. Some sort of fault indication?)
  |                                   |  |
  Charger allowed input power,        |  ?, static.
  1/3kWt (0.333...) p/b               |
                                      ? (Latches from 10b to 01b at start)
```

#### Interpretation
What i lack here is the exact meaning of every value.

though pretty much everything works correctly on practice.
I can tell that Voltage and Current values are tend to be 100% exact.

SOC is kinda edgy, because i don't see any reason to use 13bit,
even though the range has been proven to take exactly 13bit.

Charging input power is also weird, but works well on practice too, filtering
it via MITM attack changes BCB charging output by this value.

Other values needs a lot of research.

The initial research for `0x155` was based on logs:
1. `ch1_20261208_161206_SLEEP_CHARGE_START_STOP.scv` and
2. `ch1_20261208_161206_SLEEP_CHARGE_START_STOP_SLEEP.csv`

> 10.12.2026

#### Temporal behaviour
- Signals `B` and `D` switch from initial state to working state in about<br>
`1.03466s` for `log #1` after wake up.<br>
`1.03665s` for `log #2`

- Signals `A` and `C` switches from initial state to working state in about<br>
`1.10458s` for `log #1` after wake up.<br>
`1.10657`  for `log #2`

- Signal `E` Switches from initial state to `01b` in about<br>
`1.46612s` for `log #1` after wake up.<br>
`1.46839`  for `log #2`

- (Unconfirmed) Signal `F` have been shown to indicate some sort of fault.
It's not withing repository logs yet.

#### Relationships
Signals `B` and `D` are changed at the same time
Signals `A` and `C` are changed at the same time
