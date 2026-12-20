# Task 06: Sleep until a time

**Design:** "Sleep until a time". **Decision:** D8 (wait for the owner's answer before starting).

## Build

- The player's bed at home (and the Sanctuary clinic bed postgame) asks "Sleep until morning / day /
  evening / night?".
- Implement as an in-game clock offset, not a change to the real clock. Find how the RTC and the debug
  "Clock to noon" entry set the time (`Debug_Dreamwake_SetClockHour`) and reuse that.
- While the cycle is broken, the bed says you can't sleep properly and does nothing.
- Fade out, heal the party, fade in at the chosen time.

This touches C code in the clock system, so a Claude thread or careful review is recommended.

## Done when

`make` and `make check` pass; choosing each option moves the time of day correctly and survives saving
and reloading.
