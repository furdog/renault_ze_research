## Vehicle setup
Fully working Kangoo ZE vehicle with AC unit.
Z.E. 33 model (from around 2017 onward)

## Log structure
Every log contains can sniffer channel number (not important),
date since it was recorded and custom name at the end.

For example: ch1_20261208_161206 -
2026 year, 12 december, 08 day, 16 hour, 12 minutes and 6 seconds.

Every entry is just a csv file with the following format:
timestamp in microseconds | hex id | length | data.

It could be parsed natively by Savvy CAN analyzing software.

## General behaviour
AC compressor is usually turned ON while key ignition is OFF (zero state).
It works for some time, then turns down. The vehicle goes into sleep
after about 15 min. It does go into sleep significally
faster after it has been awaken by charger plug and stopped charging.

AC compressor stops after ignition key goes ON (third state, GO signal).
It also goes off after some time by itself.

## Results
> ch1_20261208_161206_SLEEP_CHARGE_START_STOP.txt (RELIABLE)
1. The car sleeps.
2. Charger plug was inserted for short period of time.
3. Remote key sent door open signal
4. Charging has stopped
5. Charger has been unplugged

> ch1_20261208_161206_SLEEP_CHARGE_START_STOP_SLEEP.txt (RELIABLE)
Same as before, but vehicle also goes to sleep and then logging ends.

> ch1_20261208_161623_KEY_0_1_2_3_2_1_0.txt (SEMI-RELIABLE)
1. Car is being awake
2. The ignition key is in zero state (turned off)
3. Key has been slowly turned to every state, then turned back.

Possibly other car functions was touched, headlights, etc.
Compressor might also be turned ON at some point (while in 0 state). Unsure.

> ch1_20261208_161819_IGN_OFF_COMPRESSOR_ON.txt (SEMI-RELIABLE)
1. AC compressor is turned on, while ignition is in zero state.
Can't say for sure if vehicle was in zero key state at the beginning of log,
but it has to be at some point.

> IGN_OFF_LONG_THEN_COMP_ON-THEN_GO.txt (SEMI-RELIABLE)
1. Ignition is being OFF
2. AC compressor turns ON
3. Ignition key is set to ON (last, third state)
4. Compressor turns OFF once ignition key is ON

Not sure if ignition is being off at the beginning,
but it has to be OFF at some point, before compressor turns ON

> ch1_20261208_162341_KEY_1_LONG_THEN_0_SHORT.txt (RELIABLE)
1. Key is turned 1 for very long time
2. Key turned to zero state (OFF) at the end of log

> ch1_20261208_162521_KEY_2_LONG_THEN_1_0_SHORT.txt (RELIABLE)
1. Key is turned 2 for very long time
2. Key turned to 1 then 0 state with short interval at the end of log.

> ch1_20261208_163538_KEY_0_REFUSESLEEP.txt (RELIABLE)
1. Ignition key is in 0 state (OFF)
2. Car refuses to sleep during 15min window
3. Log taken somewhere inbetween

This is just generic log and it may not give some important info

> ch1_20261208_164707_WAKE_DOOR.txt (RELIABLE)
1. Vehicle wakes up from sleep while door is opened

> ch1_20261208_164804_CHARGE_START_FROM_SLLEP.txt (RELIABLE)
1. The car sleeps.
2. Charger plugged in.
3. Charging starts

> ch1_20261208_165438_CHARGE_CONTINUE.txt (SEMI-RELIABLE)
1. Charge continues for few mins

It was cold outside and i may opened door at some point to go inside.
Not sure if it affected log in any way.

> ch1_20261208_165942_CHARGE_CONTINUE2.txt (SEMI-RELIABLE)
1. Charge continues for few mins

See log above for reliability issues.

> ch1_20261208_170412_CHARGE_CONTINUE_3.txt (SEMI-RELIABLE)
1. Charge continues for few mins

See log above for reliability issues.

> ch1_20261208_170622_CHARGE-STOP_3.txt (SEMI-RELIABLE)
1. Charge stops after remote key has sent door open signal
2. Charger cable being plugged out after short time

Not sure if it sleeps after though?
