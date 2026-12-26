// ZHM2BinocularCamera vtable slot 83 -- 0x004EBE70 -- reset the binocular camera state: viewport rectangle, mode 5, the two flags, then tell the geometry object it refers to to adopt this->0x1D4.
//
//   uint32_t __thiscall ZHM2BinocularCamera_vf083(ZHM2BinocularCamera* this);        // plain RET; EAX: see below
//
// float r[4] = {0, 0, 1.0f, 1.0f};                     // `sub esp,0x10`: the whole frame (16 bytes)
// this.vf136(r);                                       // vtable +0x220, RET 4
// id = this->0x19A;  this->0x2C = 5;                   // dword store
// this.vf155(id);                                      // vtable +0x26C, RET 4 (the vtable pointer is read after the id load, before the store: nothing in between writes this+0)
// this->0x1C7 = 0;  this->0x1C6 = 0;                   // BYTE stores, in this order
// 0x004EB980(this, 1);                                 // __thiscall, RET 4
// obj = 0x00424330(sys->0x98 /*ECX*/, this->0x19E);    // sys = [0x006A8C64], global POINTER read unchecked; GeomRefToPtr, may return null
// if (obj == 0) return 0;                              // EAX = the (zero) result of 0x00424330
// o2 = obj.vf9();                                      // vtable +0x24, __thiscall, no stack arguments (the `push edi` before it only saves EDI; the callee is RET 0), result used unchecked
// 0x005C2BE0(this + 0x1D4);                            // __thiscall, plain RET
// return o2.vf41(this + 0x1D4);                        // vtable +0xA4 of o2, RET 4; its result stays in EAX
//
// EAX AT THE RET: 0 when obj is null, otherwise the result of o2.vf41 (a virtual method of a class loaded through a pointer): such methods can return without writing EAX, which hands back the EAX
// the original had at the call, `mov eax,[edi]` = the VTABLE POINTER of o2. The call therefore goes through a naked thunk that loads ECX (o2), EAX (the vtable pointer) and the argument like the original;
// the lab mock of slot 41 is a naked pass-through that sometimes returns its entry EAX unchanged. (Evidence limit: the known slot-41 targets 0x0043D0F0 -> 0x005BD470 and 0x005AE130 and the slot-9 targets
// 0x0043EDE0 and 0x005AE0D0 were judged non-leaky by tools/audit_callee_eax.py; the thunk makes the result right whatever the class.)
// R2: the 16-byte local array is the original's whole frame; the lab mock of slot 136 scribbles over all 4 dwords.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZHM2BinocularCamera_vf083.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZHM2BinocularCamera_vf083_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
}

uint32_t __fastcall ZHM2BinocularCamera_vf083(void* self, void* /*edx*/) {
    uint32_t r[4] = {0u, 0u, 0x3F800000u, 0x3F800000u};
    h2::vcall<uint32_t>(self, 136, r);
    const uint32_t id = h2::rd<uint32_t>(self, 0x19A);
    h2::wr<uint32_t>(self, 0x2C, 5u);
    h2::vcall<uint32_t>(self, 155, id);
    h2::wr<uint8_t>(self, 0x1C7, 0u);
    h2::wr<uint8_t>(self, 0x1C6, 0u);
    h2::callThis<uint32_t>(0x004EB980, self, 1u);
    const uint32_t id2 = h2::rd<uint32_t>(self, 0x19E);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t objBits = h2::callThis<uint32_t>(0x00424330, helper, id2);
    if (objBits == 0u) return objBits;
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(objBits));
    void* const o2 = h2::vcall<void*>(obj, 9);
    uint8_t* const arg = static_cast<uint8_t*>(self) + 0x1D4;
    h2::callThis<uint32_t>(0x005C2BE0, arg);
    const uint32_t vt = h2::rd<uint32_t>(o2, 0);                                     // mov eax,[edi]
    const uintptr_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xA4);
    return ZHM2BinocularCamera_vf083_CallEax1(fn, u32(o2), vt, u32(arg));
}

} // namespace h2::impl
