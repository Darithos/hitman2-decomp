// ZHM2NightvisionCamera vtable slot 6 -- 0x004EF0A0 -- load the camera state from a save game stream: register a loading note with the scene component, read the ZCAMERA part, three 4-byte blocks and a geometry reference.
//
//   uint32_t __thiscall ZHM2NightvisionCamera_vf006(ZHM2NightvisionCamera* this, ZLoadGame* stream);     // RET 4; RETURNS EAX (callers test AL, see below)
//
// h = sys->0x98;  b = this->0x8;  com = 0x00422270(h);                      // sys = [0x006A8C64] (global POINTER, read unchecked); GetSceneCom: `lea eax,[ecx+0x1C4B]` (the mock returns any object)
// h2 = ([0x006A8C64])->0x98  (re-read);  vt = com->vtable  (read BEFORE the next call and kept: `mov ebp,[edi]`);
// ref = 0x00424300(h2, b);                                                  // GeomPtrToRef: __thiscall, 1 stack arg; its jmp targets 0x00428370 / 0x004283E0 write the whole EAX on every path
// com.vt[+0x60](0x0068C154 /*the ADDRESS of a global*/, ref, 0x10);          // __thiscall, 3 stack args (RET 12), result unused; the slot comes from the vtable pointer read earlier
// r0 = 0x00435940(this, stream);  if (AL(r0) == 0) return r0;                // __thiscall RET 4 (ZCAMERA_vf006, the base load); EAX = r0 in full
// stream.vf6(this + 0x19B, 4);  stream.vf6(this + 0x19F, 4);  stream.vf6(this + 0x1A3, 4);        // vtable +0x18, __thiscall, RET 8: raw read (pointer, byte count)
// int local;  0x0042BDE0(stream, &local);                                    // operator>>(int*), RET 4: `local` is the original's only stack slot (`push ecx` at entry)
// g = ([0x006A8C64])->0x98  (re-read);  obj = 0x00424330(g, local);          // GeomRefToPtr, RET 4, full EAX
// this->0x197 = obj;  0x004EEE90(this);                                      // plain RET, no stack args: stores 0x444D0000 at this+0x193 and NEVER WRITES EAX
// return (obj & 0xFFFFFF00) | 1;                                             // `mov al,1`: the upper 24 bits of EAX are the EAX 0x004EEE90 left alone = the result of 0x00424330
//
// EAX AT THE RET: success path = (result of 0x00424330 & 0xFFFFFF00) | 1: 0x004EEE90 is a callee that returns WITHOUT touching EAX (callee-EAX rule), so its "result" is the EAX at the call, the
// 0x00424330 result in full; it is returned from the variable (a plain call would give whatever the compiler held). The lab mock of 0x004EEE90 is a naked EAX pass-through.
// The failure path returns the 0x00435940 result unchanged; 0x00435940 never hands back the EAX it is entered with (see src/engine/ZHM2BinocularCamera_vf006.cpp), so no preload is needed.
// Globals: 0x006A8C64 (read three times, pointer); 0x0068C154 is only passed by address. Verified in the function lab (tests/lab/ZHM2NightvisionCamera_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2NightvisionCamera_vf006(void* self, void* /*edx*/, void* stream) {
    const void* const h = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t b = h2::rd<uint32_t>(self, 0x8);
    const void* const com = h2::callThis<const void*>(0x00422270, h);
    const void* const h2p = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(com, 0);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424300, h2p, b);
    const uintptr_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x60);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, const void*, uint32_t, uint32_t)>(fn)(com, h2::gaddr(0x0068C154), ref, 0x10u);
    const uint32_t r0 = h2::callThis<uint32_t>(0x00435940, self, stream);
    if ((r0 & 0xFFu) == 0u) return r0;
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::vcall<uint32_t>(stream, 6, p + 0x19B, 4u);
    h2::vcall<uint32_t>(stream, 6, p + 0x19F, 4u);
    h2::vcall<uint32_t>(stream, 6, p + 0x1A3, 4u);
    uint32_t local;
    h2::callThis<uint32_t>(0x0042BDE0, stream, &local);
    const uint32_t id = local;
    const void* const g = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, g, id);
    h2::wr<uint32_t>(self, 0x197, obj);
    h2::callThis<uint32_t>(0x004EEE90, self);
    return (obj & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
