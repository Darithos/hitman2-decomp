// FUN_005ebde0 -- 0x005EBDE0 -- runtime_signature.cpp: builds a new byte buffer = part A followed by part B (both fetched from the object through virtual methods), frees A and B, stores the total
// length through the argument and deletes the helper object at this+0x4A00.
//
//   uint8_t* __thiscall FUN_005ebde0(void* this, uint32_t* a1);   // RET 4; ECX = this (`mov ebx,ecx`), one stack argument (the out length)
//
//   this->slot118();                                               // 0x1D8 / 4, no stack argument, result ignored
//   A = this->slot119(&L0);  B = this->slot120(&L1);               // 0x1DC / 0x1E0, one stack argument each: the address of a stack length (both zeroed first); A / B = the data pointers
//   buf = 0x005D4FD0(L0 + L1);                                      // __cdecl allocator, one stack argument
//   copy L0 bytes A -> buf, then L1 bytes B -> buf + L0 (`rep movsd` + `rep movsb`);
//   0x005F4400(A);  0x005F4400(B);                                  // __cdecl free, one argument each; the three cdecl pushes are popped by `add esp,0xC` later
//   *a1 = L0 + L1;
//   if (obj = [this+0x4A00]) obj->slot0(1);                         // the scalar deleting destructor (1 stack argument)
//   return buf;                                                     // EAX = `mov eax,ebp` (fully written)
//
// Written as C++ (the rep movs are byte-identical copies; the three virtual results are pointers that are only used as copy sources / free arguments, not returned: no callee-EAX preload needed;
// a slot that returns without writing EAX would hand the original the EAX it had at the call: not exercised). L0 / L1 live in the 8-byte stack record (esp+0x10 / +0x14), which the callees write
// through: R2 satisfied by two uint32_t locals. receiver unknown slots 118 119 120 and 0 ([this+0x4A00]); pops from the pushes (0 / 1 / 1 / 1). Direct callees 0x005D4FD0 / 0x005F4400 are plain-RET cdecl.
// EDX is not read after a call (reloaded each time). Verified in the function lab (tests/lab/FUN_005ebde0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ebde0(void* self, void* /*edx*/, uint32_t* out) {
    uint32_t L[2];
    h2::vcall<uint32_t>(self, 118);
    L[0] = 0;
    L[1] = 0;
    void* const A = h2::vcall<void*>(self, 119, &L[0]);
    void* const B = h2::vcall<void*>(self, 120, &L[1]);
    uint8_t* const buf = h2::callCdecl<uint8_t*>(0x005D4FD0, L[0] + L[1]);
    const uint32_t n0 = L[0];
    for (uint32_t k = 0; k < n0; ++k) buf[k] = static_cast<const uint8_t*>(A)[k];
    const uint32_t n1 = L[1];
    for (uint32_t k = 0; k < n1; ++k) buf[L[0] + k] = static_cast<const uint8_t*>(B)[k];
    h2::callCdecl<uint32_t>(0x005F4400, A);
    h2::callCdecl<uint32_t>(0x005F4400, B);
    *out = L[0] + L[1];
    void* const obj = h2::rdp(self, 0x4A00);
    if (obj != nullptr) h2::vcall<uint32_t>(obj, 0, 1u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf));
}

} // namespace h2::impl
