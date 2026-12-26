# h2re.ini

The file sits next to `hitman2.exe`. Unless noted, a change is picked up within half a second while the game runs.
Without the file everything is at its default, which is the original behaviour.

## Gameplay

| Section | Key | Default | Meaning |
|---|---|---|---|
| `[game]` | `TimeScale` | 1.0 | Game speed, up to 20. The game's own slow motion is left alone. |
| `[player]` | `DamageTaken` | 1.0 | Multiplier on all damage 47 takes. 0 = none. |
| | `MaxHealth` | 0 | Absolute maximum health, 0 = the game's (120 / 50 / 40 by difficulty). |
| | `LogHeroDamage` | 0 | 1 = log the first 200 hits. |
| `[weapons]` | `DamageScale` | 1.0 | Multiplier on every weapon hit, whoever fires. |
| | `DamageFalloff` | 1 | 0 = full damage at any distance. |
| | `Penetration` | 0 | 0 original, 1 every shot passes obstacles that can be penetrated (doors), 2 none does. |
| | `LogPenetrate`, `VerifyDamage` | 0 | Diagnostics. |

## `[pumpgun]`: the pump-action shotgun

`Enable` is read once at start, the rest live.

| Key | Default | Meaning |
|---|---|---|
| `Enable` | 0 | 1 = the weapon exists. |
| `GiveKey` | 120 | Virtual key code that hands it over (120 = F9, 0 = none). Hands must be empty. Again = more ammo. |
| `GiveAtStart` | 0 | 1 = given one second after the level starts. |
| `PumpDelayMs`, `PumpMs` | 150, 690 | Pause after the shot, length of the pump. |
| `Anim`, `AnimFromMs`, `AnimToMs` | `Ub_Reload_Shotgun`, 200, 700 | The slice of animation used as the pump. |
| `SoundAtPercent` | 35 | When in the pump the sound plays. |
| `ShellByShell` | 1 | 0 = the plain SPAS reload. |
| `ShellFromMs`, `ShellToMs`, `ShellMs`, `ShellReturnMs` | 0, 330, 400, 150 | The slice used for one shell, its length, and the hand's way back. |
| `ShellSoundAtPercent` | 60 | When the shell sound plays and the round counts. |

It needs a level that contains the SPAS-12. A save made while you have the weapon needs `Enable=1` when it is loaded.

## `[decomp]`: running the reimplemented functions

Off by default; mods do not need it. It is there to test the reimplementations in the real game.

```
[decomp]
Enabled=1            ; master switch
All=0                ; 1 = every function that is not switched off below
@played=1            ; a group: engine game items player ui weapons, a class (ZGEOM), tier1.., x87, played
@played+tier1=1      ; "+" = both groups must match
ZGEOM_vf003=1        ; one function by name or address (0043B920=1)
ZItem_vf178=0        ; a function beats groups; between groups a 0 beats a 1
```

Before a function is replaced, its first 16 bytes and a hash of the whole body are compared with the table; anything else is refused.
`h2re_decomp.txt` lists every function with ON / off / FAIL and how often the game called it. To find a bad reimplementation, switch groups
off until the problem goes away.

## Other

- `[hooks]`: `0051AD90=0` disables one hook by its address (read at start).
- `[bot]`: `StateExport=1` writes `h2re_state.json` (position, health, nearby NPCs) every `StateMs` milliseconds, for external tools.
- `[fpu]`: `Probe=0` turns off the logging of the x87 precision mode.
- `[trace]`: with an `h2trace.txt` (made by `tools/make_decomp_table.py --trace-list`) the DLL counts and logs calls of the listed
  functions; results are in `h2trace_summary.txt`. Scroll Lock starts a new labelled segment.
