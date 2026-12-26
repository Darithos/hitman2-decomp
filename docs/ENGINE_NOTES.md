# Engine notes (facts established from the binary)

Verified against `game/hitman2.exe` (pristine UPX-unpacked, base 0x00400000).

## Class registry
- Every class has a zero-filled static `*_ClassInfo` object (exported). A tiny startup function per class fills it in:
  `MOV ECX,<ClassInfo>; PUSH args...; CALL <ClassInfo ctor>`. These are named `<Class>_ClassInfo_init`.
- **Entity classes** (`ZGEOMCLASSINFO`, 116; ctor `0x0042CE60`), args in order:
  `name, sizeof(class), parent NAME (string), m_lType, 0, 0, create function`. The hierarchy is therefore explicit.
  (Arg 4 is `m_lType` at +0x23, the class id that `GetClassInfo(id)` 0x00422BD0 matches: 116 distinct values, not "flags"
 The unread GEOM argument is the 6th stack dword, 0 in all 116.)
  (Arg 2 was first misread as a type id. It is the object SIZE: the allocator is called with it, `Z2DOBJ`=0x19 matches its
  last field at +0x18, and every subclass is >= its parent. Structs are packed: fields sit at odd offsets, e.g. +0xa2.)
- **Script routines** (`ZROUTCLASSINFO`, 225; ctor `0x00447B50`), args: `full name ("ZPlayer_ToggleStart"), id, ESI,
  method name, owner class name, ..., handler function`. The handler is `m_pAllocOne` at +0x47 (stack dword a12, 0-based;
  data/classinfo_raw.json lists it as arg 9 of 11 because the 16-byte EVENT at +0x2F is built on the stack, not pushed).
  Handlers are tiny thunks (e.g. `MOV EAX,[g_pSysInterface]`
  then a vtable call): this looks like the engine API that GMS scripts can call. Worth a closer read for modding.
- Registry globals exported: `g_pClassFirst`, `g_pClassLast`, `g_pGeomResourceFirst` (linked list at runtime).
- Subclasses with the same size as their parent (`ZHM2ItemTemplateWeapon`/`ZItemTemplateWeapon` both 0x12B) add methods
  but no fields. `ZLanguageVersion` shares `ZGROUP`'s vtable outright.

## Object construction
- `<Class>_create(...)` allocates `sizeof(Class)` bytes (`FUN_0043ee00(size)` / `FUN_0043ee60(size, x)`, both thin wrappers
  over the allocator at `*(*(g_pSysInterface+0x98)+4)`, vtable slot 4) then calls `<Class>_ctor`.
- A constructor first calls its base constructor, then stores its own vtable: `MOV dword ptr [reg], <vtable>`.
- Abstract classes (no create function: `ZGEOM`, `ZLIGHT`, `ZPlayer`, `ZFONT`) have their ctor inferred from children.
- Vtables are contiguous in `.rdata`; base `ZGEOM` has 129 slots, most entity classes 128-230, `ZActor` 390.
- Code uses MSVC 6 SEH frames (`ExceptionList` in decompiles) and `__thiscall`; `g_pSysInterface` (0x006A8C64) is the
  central service object (the Cheat Engine pointer `g_pSysInterface+0x193C` for `ip_timemultiplier` hangs off it).

## Analysis pitfalls
- **Ghidra's auto-analysis misses code reached only through pointers.** ~775 KB of `.text` was uncovered after the first
  run. Recover functions from *decoded pointers* (vtables, create fns, routine handlers), never by "start a function at
  every gap": that heuristic made ~3,800 fragments (almost none 16-byte aligned) and was rolled back.
- Real function starts here are 16-byte aligned (~99.9% of the pointer-derived ones). Use that as a sanity check.
- **Never replace a placeholder struct in Ghidra by delete-and-recreate** (recreate_struct / replace_placeholder on a /Demangler
  placeholder): Ghidra drops every use of the deleted type (data items, signatures). Grow the placeholder in place instead
  (resize + add fields), so its uses are kept.
- **REFTAB iterator widths.** A list iterator (RefRun) handed to slot 18..21 of a
  REFTAB-family list is 12 bytes, not 4. REFTAB vtables 0x0063B438 / 0x0063B530 / 0x0065F020 / 0x0065F1C0 (0x005ADE50 and 0x005AE590 build
  them): slot 18 0x005AE270 writes [it]=head [it+4]=0 [it+8]=1 (12 bytes); slot 19 0x005AE2A0 writes [it]=tail [it+8]=-1 and [it+4] when the
  tail exists (12); slot 21 0x005AE2F0 reads [it] / [it+4] and writes [it] and [it+4] (8); slot 20 0x005AE2D0 calls slot 21 (8). LINKREFTAB
  0x0063B4B0 / 0x0065F098 / 0x0065F128: slot 18 0x005AF310 / slot 19 0x005AF330 write 8, slot 21 0x005AF350 (and 20) write 4. The originals
  reserve 12 bytes for it (`sub esp` frames read by hand) and read only [it]. Declare it `uint32_t it[3]`, test it[0], pass `it`. A 4-byte
  local is overrun: two crashes in real play (ZHITMAN2_GetNumberOfAmmoClips: iter := 0; CInventory_Command: caller frame) and the
  Save crashes (FUN_004268c0, CDoorBase_Save: saved EBP := 0, return address := 1).
  Rows fixed for this: ZInputActions_GetActiveActions 0x00409710, FUN_004268c0 0x004268C0, ZConditionList_vf154 0x0046BD50 (8 -> 12; its list
  ZLIST+0x18 is built by 0x005ADE50 = REFTAB), CCutSequenceList_CleanUp 0x00492C50, CInventory_Command 0x0049E270, CDoorBase_Save 0x004CE0F0,
  FUN_004d5d30 0x004D5D30, ZHITMAN2_GetNumberOfAmmoClips 0x0051DB40.
- **A lab mock must write as many bytes through an out pointer as the real callee** (read the callee's bytes, not the source's idea of
  it), else a too-small buffer passes the lab. List mocks use `lab::refRunInit` (12 bytes) / `refRunNext` (8) / `refRunSeen` from
  tests/lab/lab.h, and a test that hands a stack buffer to a list calls `lab::FrameWatch(true)`: while our code is stepped, a list mock
  then fails the test ("RefRun overrun") if our own code wrote the iterator's upper 8 bytes. An iterator compiled into a dead argument
  slot overruns into the caller's frame: canary dwords above the arguments show it (tests/lab/CInventory_Command.cpp).
- **A frame slot is dead only if no callee receives the address of a record that contains it**. A slot that the
  function itself never reads back can still be a field of a stack record whose address goes to a callee, which reads it. ZTRACKLNKHM2_vf398
  0x0050B340 called [S+0x88] / [S+0x90] / [S+0x98] dead; they are +0x1C (shooter ref) / +0x24 (ammo type) / +0x2C (= 1) of the hit result
  record at S+0x6C handed to vf400 / vf401 / vf399, and vf399 0x0050BE80 indexes the ragdoll push table with +0x24: every bullet's push was 0
  (seen in play as "enemies fall on the spot"). Before calling a store dead, find every `lea r,[esp+X]` passed to a call after it and check
  that no such record (callee's reads, read in its bytes) covers the slot. **Mocks of callees that get a record by pointer must log the
  CONTENT of the record as passed** (every field the original has defined at that point; not the pointer only, not uninitialised bytes) and
  write the fields the real callee writes, so a later callee's log shows what our code left in the record.

## Global time scale (read from code)
`[g_pSysInterface + 0x193C]` is a float, the game-speed multiplier (the console variable `ip_timemultiplier`). The system interface
initialises it to 1.0 (0x413A5E). The frame update `FUN_00419210` multiplies the clamped frame time by it before adding it to the
game clock (0x419374). The game itself sets it to 0.5 in `ZHITMAN2_vf338` (0x51F011, a hero slow motion) and resets it to 1.0 at
0x51F238 and 0x506395. `[game] TimeScale` in `h2re.ini` (src/game/TimeScale.cpp) drives it without Cheat Engine.

## Slot 177 (+0x2C4): the pop count depends on the receiver's class
The slot number means different methods in different class families, so a call through +0x2C4 has no fixed arity. Read the receiver from the code
first, then take its class's count. Implementations in hitman2.exe (vtable scan; RET n / 4 = stack arguments popped):
- 0 pops: ZItem family 0x004742F0 (GeomRefToPtr([this+0x60]): returns the item's "info object", whose slots 185 / 187 pop 0 / 0, NOT the
  ZItem counts 1 / 2), ZWINDOW (singular) 0x004C3F70 (same shape), ZCONTROL 0x004BEEB0 (`mov al,[ecx+0x88]`), ZCTRLIKLNKOBJ 0x0046F860,
  ZIKLNKOBJ 0x00470510, 0x004C5E60.
- 1 pop: ZTreeGroup 0x00457430, ZItemTemplate / ZItemTemplateContainer 0x004755F0 -> 0x00472F40, ZMoveOnSpline 0x00592AF0, ZCar (own this,
  ZCar_UpdateSound).
- 2 pops: ZWINDOWS (plural, GUI windows) 0x004BD180 "Notify" (RET 8). Real ONLY for a real ZWINDOWS receiver (ZWINDOWS_vf176 on its own this).
  Window-row sites whose receiver is an item, a ZWINDOW or the GUI root pop 0.
- 4 pops: ZWinGfxHandler 0x004BC350 (RET 16; ZWinGfxHandler_vf179 on its own this).
- 6 pops: the collision / line-of-sight query object [[g_pSysInterface+0x98]+0xAD8] (vtable outside the exe; 6 by the frame at every site).
- ZHITMAN2 0x0047CD40 forwards to its own slot 170 (+0x2A8): its count is that slot's.
Every one of the 204 slot-177 sites in the done rows matches its receiver's count.
Item slots 185 / 187 for comparison: ZItem 0x00474650 RET 4 / 0x004745D0 RET 8; ZWINDOWS 0x004BE000 RET 0 / 0x004BD850 RET 4.

