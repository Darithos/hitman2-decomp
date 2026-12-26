// FUN_005cb480 -- 0x005CB480 -- (zrunmatposanim.cpp) search the embedded iterable object at this+0xC for the element whose dword [+4] equals a1 and return its dword [+0x18] through *a2.
//
//   uint32_t __thiscall FUN_005cb480(void* this, uint32_t key, uint32_t* out);    // RET 8; EAX = (result of the last slot-20 call & 0xFFFFFF00) | (found ? 1 : 0)  (`mov al,1` / `xor al,al`)
//
//   obj = this + 0xC;                                 // `lea esi,[ecx+0xC]`, tested against 0 (never true for a real object)
//   obj.vf18(&it);                                    // call [vt+0x48]  (vtable of obj: not stored here), one stack argument = the 12-byte frame slot `it` (R2: the original reserves 0xC bytes)
//   e = obj.vf20(&it);                                // call [vt+0x50], one stack argument; EAX at the call = &it, so every slot-20 call goes through a naked preload thunk;
//   while (it[0] != 0) { if (key == e[+4]) { *out = e[+0x18]; return (e & ~0xFF) | 1; }  e = obj.vf20(&it); }
//   return (e & ~0xFF) | 0;
//
// The initial `test esi,esi ; jz` (this+0xC == 0, i.e. this == 0xFFFFFFF4) is unreachable for a real object; on that path EAX is the caller's EAX with AL = 0: `entryEax`.
// Slots: 0x48/4 = 18 and 0x50/4 = 20 of the object at this+0xC (class unknown): receiver unknown slot 18 / 20 (wide mixed-pop sets, the central audit decides).
// Verified in the function lab (tests/lab/FUN_005cb480.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// lea eax,[esp+8] (the frame slot) ; mov edx,[esi] ; push eax ; mov ecx,esi ; call [edx+0x50]   -- EAX = &it at the call
__declspec(naked) uint32_t __stdcall FUN_005cb480_Call20(void* /*obj*/, uint32_t* /*it*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0x50]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005cb480(void* self, uint32_t entryEax, uint32_t key, uint32_t* out) {
    uint32_t it[3];                                  // the original's 0xC-byte frame slot, passed to the callees by address
    const uint32_t objAddr = (uint32_t)(uintptr_t)self + 0xCu;
    if (objAddr == 0u) return entryEax & 0xFFFFFF00u;
    void* const obj = reinterpret_cast<void*>(objAddr);
    h2::vcall<uint32_t>(obj, 0x48 / 4, it);
    uint32_t e = FUN_005cb480_Call20(obj, it);
    if (it[0] == 0) return e & 0xFFFFFF00u;
    for (;;) {
        if (key == h2::rd<uint32_t>(reinterpret_cast<void*>(e), 4)) {
            *out = h2::rd<uint32_t>(reinterpret_cast<void*>(e), 0x18);
            return (e & 0xFFFFFF00u) | 1u;
        }
        e = FUN_005cb480_Call20(obj, it);
        if (it[0] == 0) return e & 0xFFFFFF00u;
    }
}

} // namespace h2::impl
