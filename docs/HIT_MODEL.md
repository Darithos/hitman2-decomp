# Hit model: from a flying shot to damage on a character

Evidence tags: **[code]** read from the disassembly/decompile of the pristine exe, **[trace]** confirmed in a play session, **[inferred]** a reading of names/usage that no run has confirmed. Function roles and the same
evidence are stored as plate comments in Ghidra (`data/roles.json`).

## 1. The shot flies and asks every obstacle "may I pass?" (ZSHOTOBJ)
* `ZSHOTOBJ_AdvanceAlongPath` (0x487800) moves the shot by a distance in cm. It loops over at most 5 hits **[code]**.
* `ZSHOTOBJ_CastSegment` (0x487100) casts one segment through the scene (collision object vtable +0x2C4) and stores the
  hit record at `this+0x41`; on a living target it spawns blood spray and splatters **[code]**.
* For each hit, if the hit geom's flag byte (`+0x3C`) has bit 2 **set**, the shot passes through unconditionally. Otherwise,
  if the geom owns an event object at `+0x54`, the shot sends it the **CanPenetrate** message (id stored at
  `ZSHOTOBJ+0x57`) with a data block `{weapon item, byte answer}`. If the answer byte is 1 the shot continues from the hit
  point (remaining distance reduced); otherwise it stops. `vf130` (hit handling) runs for every hit **[code]**.
* The responder is `CPenetrateEvent_HandleMsg_CanPenetrate` (0x4D6FF0, penetrate.cpp, **a function Ghidra had not
  created**; it is a message-handler override in an event-class vtable at 0x6536xx that is not in the ZGEOM registry
  **[code]**): it answers yes when bit `(1 << ammoType)` of the obstacle's mask (`this+0x72`) is set, where
  `ammoType = weapon.vf203().vf200(0).vf196()` (the weapon's first ammo template's Type) **[code]**.
  The mask is filled in the init function 0x4D6FA0 from `FUN_005C1430()` (not yet read; presumably a scene property)
  **[code]**; what each ammo Type number means is **unknown**.
* So penetration is decided by **ammo Type vs. a per-obstacle bitmask**, not by damage, range or weapon properties.
  This is the natural mod point: hook 0x4D6FF0 (or scale the mask) to make every weapon penetrate, or none.

## 2. The victim computes damage (ZTRACKLNKHM2_vf398 = 0x50B340)
A character receives the projectile-hit message handler `vf398(msg)` **[code]**:
```
msg+0x0 hit record   msg+0x8 ammo template   msg+0xC shooter   msg+0x10 weapon template
distance = | vf34(this,0) - vf34(shooter,0) |   // cm; vf34 = local->world transform applied to (0,0,0), i.e. object ORIGINS, not the bullet path
dmg = { kind = 1, distance, pos/dir from the hit record, float damage (at +0x21) = 1.0 }
if (weapon.vf196() /*Type*/ != 8 && != 9)  dmg.damage = weapon.vf207(ammo, distance)   // ComputeDamageAtDistance
vf400(&result, &dmg)       // damage -> integer result
vf401(&result, &dmg, weapon)  // hit zone -> result.+0x28
result.+0x24 = ammo.vf196()   // ammo Type
vf399(&result)             // send the HM2_ProjectileHit message, then stagger + impulse
```
* Implication of the distance rule **[code]**: falloff is measured between the two objects' world-space origins (`ZActor_vf034`
  is a matrix transform of the given point; the caller passes zero), not along the bullet path. Whether the origin is at the
  feet or the body centre is unknown, and the run4 distances (546.7, 869.8 cm) cannot tell the two readings apart.
* Weapon Type 8 and 9 skip the weapon damage entirely (the damage stays 1.0 and `vf400` applies fixed values) **[code]**.
  Which weapons have those Types is unknown (the Type enum is not decoded). **[unknown]**

### vf400: damage -> integer (jump table at 0x50BCC8) **[code]**
Result fields: `+0x18` integer damage, `+0x24` category, `+0x30` big-hit flag.
* Kinds 1, 3, 5, 7 and the default: `ftol(damage * zoneMultiplier)` where `zoneMultiplier = FUN_00484990(this.vf217(pos, dir))`
  (a hit-zone multiplier, presumably head/body/limbs; the table is unread). Kind 2 skips the multiplier.
* Kinds 8 and 9: fixed damage 7 and 10. Kinds 4 and 6: -1 and -2 (no damage).
* Result > 9 sets the big-hit flag.
* Cheat/debug flags `DAT_006AFB6D` and `DAT_006AFB6E` force damage 100 (one-hit kill). These are good, simple memory
  switches for a mod.

### vf399: the reaction **[code]**
Sends the `HM2_ProjectileHit` message, then (if `vf337() == 0`, presumably "still alive") calls `vf203(1,1,0)` and
`vf204(result, result+0xC, force)`. `force = table[ammoType] * this[+0x7A5] * 0.1`: types 0/12 -> 0, 1/11 -> 1, 4 -> 6,
5/6 -> 14, 7 -> 25, 8/10 -> 3, 9 -> 15, else 10; 20 if `result+0x2C == 2`; 50 with the cheat flag.

### Where the health is actually reduced: **not yet found**
Nothing in `vf398`-`vf401` writes health. The `HM2_ProjectileHit` message has subscribers (probably the actor's own
handler or a script). Finding the subscriber is the next read.

## 3. Open questions (ordered by value for modding)
1. Who handles `HM2_ProjectileHit` and subtracts health? (find readers of the registered id; trace it)
2. What do the ammo Type numbers mean, and which obstacles carry which penetrate mask? (run5 answers part of this)
3. Far-range branch of `vf207` (never seen). Is the distance really actor-to-actor? (run5)
4. What `FUN_005C1430` is (penetrate mask source) and the hit-zone multiplier table at `FUN_00484990`.

## 4. Run5 results (hit + penetration session)
The player did not give a per-segment account, so segment meanings below are **[inferred]** from the exact counts.
* **[trace]** The whole run used one weapon (template 32D53470, ammo item 32DF5760 in all 9 damage calls).
* **[trace]** Damage chain 1:1:1:1:1 (`vf398`, `vf207`, `vf400`, `vf401`, `vf399`) in every segment, 5 times in segment 9
  (5 shots, 5 damaging hits). `ZSHOTOBJ_vf130` (hit handling) ran once per handled hit.
* **[trace]** Damage distances (cm) and branch: 544.8, 769.5, 202.8, 201.6, 201.6, 320.5, 1269.3 -> near branch (one
  `GetNearDamage` each); **5927.6 and 6880.9 -> interpolation branch** (`GetNearDamage` x2 + `GetFarDamage` x1 each, exactly
  the pattern in the code). Therefore NearRange is between 1269.3 and 5927.6 cm and FarRange is above 6880.9 cm for this
  weapon. The `d > FarRange` branch is still unobserved.
* **[trace]** A shot is one `Advance` per frame; the first real step cast is 933.3 cm long (958.8 once). Segments 3, 4 and 5
  have **two** `Cast` calls (second length = first minus the distance to the first hit: 97.4, 54.7, 153.8 cm) and two `vf130`.
  By the loop in `ZSHOTOBJ_AdvanceAlongPath` a second cast only happens when the first hit answered "may pass": **those
  shots went through an obstacle** **[inferred from code + counts]**. In segment 5 the second hit was an actor (damage at
  544.8 cm); in 3 and 4 it was not (no damage call). Segments 1 and 2: one cast, one hit handled, shot stopped.
  Segment 8: the shot hit nothing at all (`vf130` = 0).
* **[trace]** The `CanPenetrate` queries themselves were NOT captured: the tracer logs at most 40 calls per function per
  segment, and the handler at 0x4D6FF0 receives every message sent to the obstacle (ids 0x67, 0x4B, ...), which exhausted
  the budget before each shot. The message id value of CanPenetrate is therefore still unknown; use the hook below.

## 5. Run6a result (level Anathema)
The player stood a few metres from a wooden door with a guard behind it, drew the Silverballers (two bullets per press) and
fired once; the guard died. Log, with both hooks live and the game otherwise untouched:
```
CanPenetrate query 1: obstacle=266BBA80 mask=000007F0 ammoType=7 original=yes answer=yes
verify ok: call 1 d=954.832 cm mine=2.1 original=2.1
CanPenetrate query 2: obstacle=266BBA80 mask=000007F0 ammoType=7 original=yes answer=yes
verify ok: call 2 d=954.832 cm mine=2.1 original=2.1
```
* **[trace]** The door is a `CPenetrateEvent` obstacle with **mask 0x7F0** (bits 4-10 set). The Silverballers' ammo has **Type 7**,
  bit 7 is set, so the answer is yes. Each of the two bullets asks separately.
* **[trace]** `ComputeDamageAtDistance` ran once per bullet, distance 954.8 cm (this is the actor-to-actor distance, so the
  guard was ~9.5 m from the player, consistent with "a few metres" to the door plus a few metres behind it). Our reimplementation
  and the original agree exactly (2.1 per bullet, 2 samples). The guard died from 2 x 2.1 base damage times the hit-zone multiplier.
* **[gameplay]** The shot went through the door and killed: the real game behaved as our answer ("yes") says.
* **Meaning of the mask (inferred):** it is a bitmask over ammo Types; this door lets Types 4-10 through. Which Type is which weapon
  is still unmapped except Type 7 = Silverballers' ammo.
* Glass and a door in "The Jacuzzi Job" produced no query: not every door is a `CPenetrateEvent`.

## 6. Run6b results (same save, one session)
Player report: with the door blocking setting nothing penetrated; with `DamageScale=0.1` the guard behind the door took many shots
to kill and the player also took some damage. The log shows the live reload worked (`CanPenetrate: Penetration=0`, then
`DamageScale=0.1` printed when the ini changed, no restart).
* **[trace]** With `Penetration=0, DamageScale=0.1`: 8 door queries (4 presses, 2 bullets each) all `original=yes answer=yes`, then
  12 damage calls total: base value 2.1 per bullet (`out=0.21` after the switch) at 954.9, 892.4, 725.1, 435.7, 569.0 cm
  (the guard walked towards the player), plus one call with base value **1.5** at 498.8 cm. `verify ok` on all 12: hook equals the
  original (cumulative with run6a: 14 calls, 0 mismatches, 2 distinct values).
* **[trace]** About 11 bullet hits of 0.21 killed the guard where 2 hits of 2.1 did. Not 10x: the result is truncated to an integer
  and multiplied by a hit-zone factor (`vf400`), so small base values round down **[inferred]**.
* **[gameplay]** The scale applies to every call of `ComputeDamageAtDistance` regardless of the shooter. Which call, if any, was the
  damage the player took is **unknown**: the hero's own hit handler is NOT `ZTRACKLNKHM2_vf398` (`ZHITMAN2` has a different vtable
  with an unrelated `vf398` at 0x514820), so the player's damage may come through another path that this hook does not see.
* **[lost]** The `Penetration=2` shots were in an earlier launch whose log was overwritten (every launch truncated `h2re.log`).
  The player's observation (nothing penetrated) is consistent but there is no log line `answer=no` yet. The DLL now keeps the
  previous run as `h2re.prev.log`.
* **[code]** Where health is subtracted: `HM2_ProjectileHit` is registered with the **script DLL** (`FUN_00569a90` registers the
  engine's message names, including this one, as events scripts can subscribe to), and `vf399` sends it with the hit-result
  struct (integer damage at +0x18). So the health logic very likely lives in the game's scripts, not in the C++ engine
  **[inferred; scripts not read yet]**.

### Run6c: `Penetration=2` confirmed
Same save, one press at the door: `CanPenetrate query 1/2: mask=000007F0 ammoType=7 original=yes answer=no`, no damage calls, the
guard stayed alive. So both override modes work in the real game (`Penetration=2` blocks, `Penetration=0` passes). `Penetration=1`
(everything passes) is untested but is the same code path.
