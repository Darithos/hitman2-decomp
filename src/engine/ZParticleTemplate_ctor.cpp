// ZParticleTemplate constructor -- 0x00445BF0 -- run the base constructor, install the ZParticleTemplate vtable, clear five fields and register the new template with the engine's template
// list (the object returned by 0x00445D90). Returns `this`.
//
//   uint32_t __thiscall ZParticleTemplate_ctor(ZParticleTemplate* this, uint32_t a1, uint32_t a2, uint32_t a3);        // RET 0xC; EAX = this (`mov eax,esi`, a full write)
//
// thiscall 0x00455100(this, a1, a2, a3);                       // base constructor, RET 0xC (result ignored: `xor eax,eax` follows)
// [this + 0x00] = 0x00643E88;                                  // the vtable (a constant address in .rdata)
// [this + 0xD8] = [this + 0x50] = [this + 0x44] = [this + 0xE8] = [this + 0x48] = 0;        // in this order, all AFTER the base constructor
// list = cdecl 0x00445D90();                                   // plain RET, no arguments: finds / creates the template list object (a list class, vtable 0x0063B530 family); used unchecked
// sys  = [0x006A8C64];                                         // g_pSysInterface (global POINTER, unchecked); engine = [sys + 0x98]
// vt   = [list];                                               // `mov ebx,[edi]`: read HERE, before the next call, and kept in EBX (NOT re-read afterwards)
// ref  = thiscall 0x00424310(engine, this);                    // __thiscall, one stack argument (tail jmp 0x004283E0, RET 4): pointer -> reference id
// thiscall vt[1](list, ref);                                   // [ebx+4]: slot 1 of the list (0x005ADEC0, RET 4), ONE stack argument, result ignored
// return this;
// EAX AT THE RET: `this` on the only path. No callee-EAX issue: every call result is either consumed as a value (ref, list: 0x00424310 / 0x00445D90 write EAX completely) or overwritten.
// The MSVC 6 exception frame of the original (push -1 / handler / fs:[0], state variable at [esp+0x18]) is NOT reproduced: only observable when an exception propagates out of the callees.
// Global read: 0x006A8C64 (pointer). Unchecked by the lab: the real callees (mocked; the base constructor mock scribbles over the five cleared fields and the vtable to prove the ordering),
// a null `list` (the original dereferences it).
// Verified in the function lab (tests/lab/ZParticleTemplate_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
typedef uint32_t(__thiscall* ZParticleTemplate_ctor_Slot1)(void*, uint32_t);
}

uint32_t __fastcall ZParticleTemplate_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x00, 0x00643E88u);
    h2::wr<uint32_t>(self, 0xD8, 0u);
    h2::wr<uint32_t>(self, 0x50, 0u);
    h2::wr<uint32_t>(self, 0x44, 0u);
    h2::wr<uint32_t>(self, 0xE8, 0u);
    h2::wr<uint32_t>(self, 0x48, 0u);
    void* const list = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callCdecl<uint32_t>(0x00445D90)));
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    const uint32_t vt = h2::rd<uint32_t>(list, 0);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engine, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 4);
    reinterpret_cast<ZParticleTemplate_ctor_Slot1>(static_cast<uintptr_t>(fn))(list, ref);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
