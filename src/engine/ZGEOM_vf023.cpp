// ZGEOM vtable slot 23 -- 0x0043C340 -- walk the children of this->0x10->0x14 and, for the first one that a predicate accepts, store a time value in it.
//
//   uint32_t __thiscall ZGEOM_vf023(ZGEOM* this, uint32_t key);    // RET 4; EAX = this->0x10 when its list is null, otherwise 0 (see below)
//
// node = this->0x10;  if (!node) return 0;                       // EAX = [edi+0x10] = 0
// list = node->0x14;  if (!list) return node;                    // EAX = the node pointer on this path
// uint32_t it[3];                                                // sub esp,0xC: exactly 12 bytes (the iterator state)
// list.vf18(it);                                                 // vtable +0x48, __thiscall, 1 stack arg (RET 4); fills `it`
// e = this->0x10->0x14.vf21(it);                                 // vtable +0x54, __thiscall, 1 stack arg; this->0x10 and ->0x14 are RE-READ after the first call: e = next child or 0
// while (e) {
//     if (0x005B2020(e->0x10 /*ECX*/, key /*EDX*/) == 0) {       // __fastcall(ecx, edx), no stack args (`RET`); only EAX == 0 matters
//         e->0x08 = (float)(int32)([0x006A8C64]->0x38) * *(float*)0x0063B854;     // FILD m32; FMUL m32; FSTP m32 (x87, live precision); g_pSysInterface (global POINTER, used unchecked)
//         return 0;                                              // EAX = 0 (the callee returned 0)
//     }
//     e = this->0x10->0x14.vf21(it);                             // re-read again
// }
// return 0;                                                      // EAX = the vf21 result = 0
// Every path returns EAX = 0 except the `list == 0` one (EAX = node): the vf21 result is only returned when it is 0 (`test esi,esi` of a full copy of EAX), 0x005B2020's only when 0.
// Global read: 0x006A8C64 (pointer, only when a match is found). Verified in the function lab (tests/lab/ZGEOM_vf023.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
}

uint32_t __fastcall ZGEOM_vf023(void* self, void* /*edx*/, uint32_t key) {
    const void* node = h2::rdp(self, 0x10);
    if (!node) return 0;
    const void* list = h2::rdp(node, 0x14);
    if (!list) return ptrBits(node);
    uint32_t it[3] = {0u, 0u, 0u};
    h2::vcall<uint32_t>(list, 18, it);
    list = h2::rdp(h2::rdp(self, 0x10), 0x14);
    uint8_t* e = h2::vcall<uint8_t*>(list, 21, it);
    while (e) {
        const uint32_t r = reinterpret_cast<uint32_t(__fastcall*)(const void*, uint32_t)>(h2::resolveCall(0x005B2020))(h2::rdp(e, 0x10), key);
        if (r == 0) {
            const void* const sys = h2::gp(0x006A8C64);
            const uint32_t iv = h2::rd<uint32_t>(sys, 0x38);
            const uint32_t kv = h2::g<uint32_t>(0x0063B854);
            __asm {
                mov   edx, e
                fild  dword ptr [iv]
                fmul  dword ptr [kv]
                fstp  dword ptr [edx + 8]
            }
            return 0;
        }
        list = h2::rdp(h2::rdp(self, 0x10), 0x14);
        e = h2::vcall<uint8_t*>(list, 21, it);
    }
    return 0;
}

} // namespace h2::impl
