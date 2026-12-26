// ZSaveGame::ForceBufferNr -- 0x0042AD90 -- make sure the save game has its buffer-list object (this+8), then ask it for the buffer with number a1 and remember it at this+0xC.
//
//   uint32_t __thiscall ZSaveGame_ForceBufferNr(ZSaveGame* this, uint32_t a1);        // RET 4; Ghidra says void, but EAX is defined on every path (see below)
//
// if (dword[this+8] == 0) {                                  // create the list object (class ZWINOBJSPRITEHOLDER, vtable 0x0065F098)
//     p = cdecl 0x004DFA10(0x2C);                            // allocator
//     dword[this+8] = p ? __thiscall 0x005AF5A0(p, 8, 4) : 0;       // constructor, RET 8, ends in MOV EAX,ECX (returns p); the store happens in both cases
// }
// list = dword[this+8];                                      // re-read; dereferenced WITHOUT a null check (a failed allocation crashes here, in the original too)
// r = list.vf11(a1);                                         // vtable +0x2C, __thiscall, 1 stack arg (RET 4)
// if (r != 0) { dword[this+0xC] = r + 4; return r + 4; }
// list = dword[this+8];                                      // re-read again
// r = list.vf32(a1, (float)(int)a1, 0);                      // vtable +0x80, 3 stack args (RET 12); the float is FILD dword[a1] / FSTP float (round to nearest)
// dword[this+0xC] = r;
// if (r != 0) return 0x0042AAA0(r, this);                    // __thiscall on r, 1 stack arg (RET 4); ends MOV EAX,ECX: returns r
// return 0;                                                  // EAX = r = 0
//
// EAX AT THE RET: r + 4 (first path), the 0x0042AAA0 result (= r) or 0. Callee-EAX rule: both virtual slots are called on an object built by 0x005AF5A0 (vtable 0x0065F098, the
// ZWINOBJSPRITEHOLDER class has no derived class): slot 11 = 0x005AE130 (every ret: xor eax,eax or the result of slot 21 = 0x005AF350, which writes EAX on every path) and slot 32 =
// 0x005AF700 (every ret: the result of slots 27/28/29 = 0x005AF1E0 / jmp slot 1 = 0x005AF100 / 0x005AEFF0, all ending in LEA EAX,[EDI+4]) write ALL of EAX, tools/audit_callee_eax.py
// finds no leaky target; plain calls are exact. 0x005AF5A0 and 0x0042AAA0 end in MOV EAX,ECX (this).
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZSaveGame_ForceBufferNr.cpp); the allocation-failure path (this+8 = 0, then a load through the null pointer) cannot be mapped on Windows 10+, so
// it was traced on the ORIGINAL alone with a vectored handler (vtable loads emulated); the reimplementation dereferences the null pointer too (same access violation) and is not run there.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSaveGame_ForceBufferNr(void* self, void* /*edx*/, uint32_t a1) {
    if (h2::rd<uint32_t>(self, 8) == 0u) {
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x2Cu);
        uint32_t obj = 0u;
        if (p != 0u) obj = h2::callThis<uint32_t>(0x005AF5A0, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 8u, 4u);
        h2::wr<uint32_t>(self, 8, obj);
    }
    const void* list = h2::rdp(self, 8);
    const uint32_t r1 = h2::vcall<uint32_t>(list, 11, a1);
    if (r1 != 0u) {
        const uint32_t v = r1 + 4u;
        h2::wr<uint32_t>(self, 0xC, v);
        return v;
    }
    list = h2::rdp(self, 8);
    const float f = static_cast<float>(static_cast<int32_t>(a1));
    const uint32_t r2 = h2::vcall<uint32_t>(list, 32, a1, f, 0u);
    h2::wr<uint32_t>(self, 0xC, r2);
    if (r2 == 0u) return 0u;
    return h2::callThis<uint32_t>(0x0042AAA0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r2)), self);
}

} // namespace h2::impl
