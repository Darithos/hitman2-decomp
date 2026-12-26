// ZSNDOBJ vtable slot 82 -- 0x00454DF0 -- re-link the sound object with its engine record (this+0x18): store the system value, resolve geom / sound references, copy a dword.
//
//   uint32_t __thiscall ZSNDOBJ_vf082(ZSNDOBJ* this);            // plain RET, no stack arguments; EAX = the result of the last call (both exits), see below
//
// rec = this->+0x18;
// if (rec == 0) return this->vf127(1);                          // [this]+0x1FC, RET 4; EAX = its result (non-leaky: audit of slot 127)
// v = [0x006A8C64]->0x14;                                       // g_pSysInterface (pointer, unchecked), read #1
// if (rec + 0x64 != &local) *(uint32_t*)(rec + 0x64) = v;       // `cmp eax,edx` against the address of the original's uninitialised stack slot (the `push ecx`): never equal for a real record
// r9 = this->vf9();                                             // [this]+0x24, RET 0 (2 targets, both non-leaky)
// ref = 0x00424310([[0x006A8C64]+0x98], r9);                    // __thiscall, RET 4 (GeomPtrToRef, tail jmp to 0x004283E0 which writes EAX first); g_pSysInterface read #2
// *(uint32_t*)(this->+0x18 + 0x38) = ref;                       // this+0x18 is RE-READ
// this->+0x1C = 0x004242E0([[0x006A8C64]+0x98] /*ECX, unused by the callee*/, this->+0x18);       // SPtrToRef: RET 4; reads g_pSysInterface itself; read #3 here; this+0x18 RE-READ
// rec = this->+0x18;  rec->0x74 = rec->0x70;                    // RE-READ again
// return 0x00454880(this);                                      // __thiscall, RET 0: its first instruction after `push esi` is `mov eax,[esi+8]`, so EAX never depends on the caller's
//
// Callee-EAX: 0x00454880 (full EAX written before any ret), 0x00424310 / 0x004242E0 (EAX written first) and vf127 / vf9 (audited non-leaky). Locals: the original's single 4-byte slot is
// only used for the address comparison (a local here: the equal-address path cannot be driven in the lab, nor does it occur for heap records).
// Globals: 0x006A8C64 (pointer, read at 4 places). Verified in the function lab (tests/lab/ZSNDOBJ_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSNDOBJ_vf082(void* self, void* /*edx*/) {
    volatile uint32_t local = 0;
    void* const rec = h2::rdp(self, 0x18);
    if (rec == nullptr) return h2::vcall<uint32_t>(self, 0x1FC / 4, 1u);
    const uint32_t v = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x14);
    uint8_t* const slot = static_cast<uint8_t*>(rec) + 0x64;
    if (reinterpret_cast<uintptr_t>(slot) != reinterpret_cast<uintptr_t>(&local)) h2::wr<uint32_t>(slot, 0, v);
    const uint32_t r9 = h2::vcall<uint32_t>(self, 0x24 / 4);
    void* const engine1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engine1, r9);
    h2::wr<uint32_t>(h2::rdp(self, 0x18), 0x38, ref);
    void* const rec2 = h2::rdp(self, 0x18);
    void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t sref = h2::callThis<uint32_t>(0x004242E0, engine2, rec2);
    h2::wr<uint32_t>(self, 0x1C, sref);
    void* const rec3 = h2::rdp(self, 0x18);
    h2::wr<uint32_t>(rec3, 0x74, h2::rd<uint32_t>(rec3, 0x70));
    return h2::callThis<uint32_t>(0x00454880, self);
}

} // namespace h2::impl
