# Hero (ZHITMAN2) damage and health

Evidence tags as in HIT_MODEL.md: **[code]** read from the exe, **[trace]** seen in a run, **[inferred]**, **[untested]**.

## Layout facts [code]
* `sizeof(ZHITMAN2)` = 0x1263 (the only class of that size, so an `AllocEntity(0x1263)` is the hero).
* `+0xD72` float **hit points**, `+0xD76` float **max hit points**; the constructor writes 60.0 (`0x42700000`) to both
  (0x511546-0x511551). The HUD bar percent is `100 * hp / max` (0x51ADE8: `[0x641A60]` / max * hp, then `ftol`).
* Console variable `God` (float at 0x6AB614): `ZPlayer_vf338` ("can the player be hurt", 0x45C2D0) returns true only when God == 0.

## The damage path [code]
```
bullet hits the hero  ->  ZHITMAN2_BulletHitHandler (0x51AA50)
    distance = |hero - shooter|;  dmg = int( weaponTemplate.vf207(ammoItem, distance) )     // the hooked ComputeDamageAtDistance
    -> ZHITMAN2_ApplyHitZoneDamage (0x51ABE0):  amount = dmg * hitZoneMultiplier(zone)        // FUN_00484990, same table as NPCs
        -> ZHITMAN2_ApplyDamage (0x51AD90, float amount):
               if (God == 0) { hp -= amount; FUN_0051ABB0() }
               send MSG_SETHITPOINTS (HUD)
               if (hp <= 0) Die (ZHITMAN2_vf338, 0x51EEB0)  else  play "Hitman_Pain"
```
Other callers of `ApplyDamage`: `FUN_00516E10` (0x516EF2, also reads God) and an unrecovered site at 0x52BECA. Their damage sources are
unknown (candidates: melee, falling, explosions, scripted damage) [unknown].
`ZHITMAN2_vf338_Die` (0x51EEB0) is the death routine: sets the death flag, sends `HITMAN_DEAD`, `MSG_ENABLECONTINUE`, `DisableCUI`,
sets the game speed to 0.5 (a built-in slow motion) and disables hero control.
Other writers of `hp`: `vf085` (0x516AE7) sets hp = max (a full heal on some event), `vf083` (0x5135DF..) restore from a save, and per-level
code in `c1_1.cpp` etc. (0x4FA504, 0x4FAF37, 0x4FB3A7) that writes hp absolutely. [code]

## Mod switches (src/player/, h2re.ini `[player]`, hot-reloaded)
| Setting | Effect |
|---|---|
| `DamageTaken=1.0` | multiplier on EVERY hit point the hero loses (hook on `ApplyDamage`); 0 = unhurtable (without God), 10 = very fragile |
| `LogHeroDamage=1` | logs the first 200 damage events: amount, multiplier, hp before/after, max |
| `MaxHealth=0` | 0 / 60 = off; e.g. 300 sets max hp and rescales current hp proportionally once the hero exists |
Notes: `[weapons] DamageScale` also scales the damage that reaches the hero because the hero's handler calls the same
`ComputeDamageAtDistance`, but the hero handler truncates it to an integer first, so base values below 1 become 0 (a 1.5 shot scaled
by 0.1 does nothing) [code]. Prefer `DamageTaken` for tuning the player's toughness.

## Hero HP by difficulty [code], and what the first run showed [trace]
Written at level start (not the constructor alone):
* constructor: hp = max = 60.0
* `ZHITMAN2_vf083` (0x5135A0) reads the difficulty variable (scene var at 0x68CA18, stored at hero+0xC97): difficulty 2 -> max = 50 (0x42480000),
  difficulty 3 -> max = 40 (0x42200000), other (1) -> max stays 60; then hp = max.
* the mission code (`FUN_004FA440`, `FUN_004FAE10`, `FUN_004FB310`, per-level modules `c1_1`..) doubles max (and sets hp) when difficulty is 1.
So difficulty 1 gives 120 hp, 2 gives 50, 3 gives 40. The run7 log showed `hp 120 (max 120)` at the first hit: the player's game was on difficulty 1.
Run7 (level Anathema):
* **`DamageTaken` verified.** x1: hits of 1 and 4 hp (`amount=1`, `amount=4`; 1 = a normal bullet after truncation and zone factor, 4 = a heavier
  hit / zone). x0: 16 hits took 0 hp (hp stayed 103). x10: hits of 10 and 40; hp 103 -> -17 in 6 hits and the hero died. Live ini reload worked.
* **Bug found:** `MaxHealth=300` was applied to a hero that existed at 09:06:33, but the real level's hero (new object) was then set by the
  game to 120/120 and the first version only acted on 60 or its own value, so it never re-applied. Fixed: `MaxHealth` is now an absolute override
  that re-asserts whenever the game's max differs (sanity-bounded).

## Run8 (MaxHealth re-test): verified [trace]
`MaxHealth: max 60 -> 300` (first hero object), then for the level's hero `max 120 -> 300, hp now 300`; hits then took hp 300 -> 299 ... -> 281 with
max 300; a live change to `MaxHealth=20` gave `max 300 -> 20, hp now 18.7333` (hp rescaled by 20/300). The absolute override beats the game's own
difficulty-based values.

## Status
`ZHITMAN2_ApplyDamage` hook + `DamageTaken` + `LogHeroDamage` + `MaxHealth`: all verified in the real game (run7, run8).
