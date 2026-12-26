# Weapon model (what is established, and how we know)

Everything below comes from the decompiled code in the pristine exe plus one labelled play session. Evidence tags: **R** the class's `vf110` reader (scene property stream), **C** the `vf111`
copier, **G** a getter, **S** the property schema string embedded in the exe, **K** the constructor, **T** the runtime
trace. Field-by-field evidence is in `data/layouts.json`; function roles and evidence in `data/roles.json`.

## Class layout facts
- Objects are **packed** structs (no alignment padding); `sizeof` comes from the class registry.
- `vf110` reads the object's properties from the scene data **in schema order** and then post-processes them.
  `vf111` copies them from another instance (after an `IsKindOf(type id)` check). The type ids are the numbers the scene
  files use: `ZItemTemplateWeapon` = `0x1007D4`, `ZItemTemplateAmmo` = `0x1007D5`.
- The editor schema strings (`int32 ProjectilesPerMagazine=10;float NearDamage;...`) live in `.rdata` but no retail
  code references them; they match the reader order exactly, so they name the fields.

## Values change units when loaded (important for modding)
`ZItemTemplateWeapon::ReadProps` (0x474FF0, body to 0x475351):

| Scene property | In memory |
|---|---|
| `ShotsPerMinute` | **`60 / value`** = seconds per shot |
| `MuzzleVelocity` (m/s) | `value * 100` (cm/s) |
| `NearRange`, `FarRange` (m) | `value * 100` (cm) |

Patching these fields in a running game must use the in-memory units.

## ZItemTemplateAmmo (size 0xB0) - an ammo type
`+0x7C ProjectilesPerMagazine` (default 10), `+0x80 ProjPerShot` (optional in the stream, default 1), `+0x84 NearDamage`,
`+0x88 FarDamage`, `+0x8C Type`, `+0x90 Projectile` (ref), `+0x94 Cartridge` (ref), then runtime ring buffers of spawned
projectile / cartridge objects at `+0x98..0xAC`. The projectile object for each shot comes from `NextPooledProjectile`.

## ZItemTemplateWeapon (size 0x12B) - a weapon type
Sound handles `0x84..0xB0` (Pull, Holster, Shot, Empty, Chamber, ClipIn, ClipOut, Open, Close, Load, HammerBack,
ChamberClick), then `+0xB4 Operation`, `+0xB8 Type`, `+0xBC AmmoTemplates`, `+0xC0 ShotsPerMagazine`, `+0xC4 MuzzleVelocity`,
`+0xC8 Precision`, `+0xCC NearRange`, `+0xD0 FarRange`, `+0xD4 DamageMul`, `+0xD8 Impact`, `+0xDC ShotsPerMinute`,
`+0xE0 CanFireProjectiles`, `+0xE1 CanHoldMagazines`, `+0xE2 Scope`, `+0xE3 WeaponParts`, `+0xE7 WeaponFlash`,
`+0xEB SoundSet`, `+0xEF PitchChange`.

## The damage model (read from code, `ComputeDamageAtDistance` 0x475880 / `ComputeImpactAtDistance` 0x475950)
```
damage(ammo, d) = DamageMul * ( d <= NearRange ? ammo.NearDamage
                              : d >  FarRange  ? ammo.FarDamage
                              : lerp(ammo.NearDamage, ammo.FarDamage, (d-Near)/(Far-Near)) )
impact(d)       = Impact * ( d <= NearRange ? 1 : d > FarRange ? 0 : 1 - (d-Near)/(Far-Near) )
spread          = clamp(Precision - 1, 0, 10) * 0.1
```
**Confirmed by trace (run4, hit session):** `ComputeDamageAtDistance` ran once per damaging hit (2 of 9 shots), always
followed by exactly one `GetNearDamage` and no `GetFarDamage`, i.e. the "within NearRange" branch. Its caller is
`ZTRACKLNKHM2_vf398` (0x50B340, return address 0x50B53F) and the distance argument is a float in **centimetres**
(546.7 and 869.8 in the two hits), which confirms the load-time metres-to-centimetres conversion. `ComputeImpactAtDistance`
and `GetNearRange` never ran: impact is applied through some other path. The far-range branch is still unobserved.

## What happens when you fire (trace-confirmed: every count scaled 3 -> 5 with 3 -> 5 shots)
Per shot: `ZItemWeapon` StartFire (`vf209`) and Fire (`vf210`, both send a debug message to the ScopeCamera), a new
`ZSHOTOBJ` (`ctor` + `vf087/111/128/130/131/132`), `ZItemTemplateAmmo` GetProjPerShot / projectile + cartridge pool
fetches, `ZItemTemplateWeapon` GetSecondsPerShot, GetPitchChange, GetFarRange, GetPrecision, GetSpreadFromPrecision (5x),
GetSoundShot (2x). `ZSHOTOBJ_ctor` runs once per shot only while the projectile pool is still filling.
Reload: `ZItemWeapon` BeginReload (`vf213`) + Reload (`vf214`), `ZItemAmmo` SetRounds (`vf192`, once), the eight
reload-sound getters, and 26 GetRounds calls. Drawing a weapon gives identical counts both times it was done.

## Open questions
- What `ZTRACKLNKHM2_vf398` does with the damage, and how `CanPenetrate` is answered (read it; trace a shot through a thin wall or glass).
- `ZItemWeapon` / `ZItem` instance layouts (only `ZItemAmmo +0x82 rounds` is known).
- Holster: nearly silent in the traced set; the logic is probably in the character (`zhitman2.cpp`) code.
- Whether the same `vf110` reader approach recovers the layouts of all remaining classes automatically.
