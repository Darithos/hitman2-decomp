// ZActionArbiter vtable slot 143 -- 0x00461F20 -- look an entry up in the list at this+0x40; when found reset its two fields to -1, otherwise resolve the geometry reference through the engine
// data base and copy two names through ZString temporaries.
//
//   uint32_t __thiscall ZActionArbiter_vf143(ZActionArbiter* this, uint32_t ref);        // RET 4; EAX = see below
//
//   L = this + 0x40;  vt0 = [L];                                    // embedded list, vtable at +0x40
//   e = L.vf11(ref)                                                  // vtable +0x2C, __thiscall, 1 stack arg (RET 4); EAX at the call = vt0 (`mov eax,[esi+0x40]`)
//   if (e != 0) { [e+4] = -1;  [e+8] = -1;  return e; }              // the whole EAX is tested; EAX at the RET is e
//   eng = [0x006A8C64] -> +0x98;  p = callThis(0x00424320, eng, ref);        // GeomRefToBasePtr (a tail jmp to 0x00428400; every path writes EAX)
//   ZString s2, s1;                                                  // two 0x80-byte locals: the original's `sub esp,0x100` = s1 at +0 and s2 at +0x80 (up to the saved fs:[0])
//   r = this.vf113(&s2, 1)                                           // vtable +0x1C4 (read from [this] after the 0x00424320 call), __thiscall, TWO stack args (RET 8); EAX at the call = &s2
//   callThis(0x005B3060, r);                                         // ECX = r (the vf113 result as is), `mov eax,[ecx]; ret`
//   r2 = callThis(0x005BDE90, p, &s1, 1);                            // (RET 8) ECX = p
//   callThis(0x005B3060, r2);   callThis(0x005B28D0, &s1);   return callThis(0x005B28D0, &s2);      // ZString destructors (RET 0)
//
// EAX AT THE RET: found path: e (the vf11 result: a naked thunk preloads EAX = the vtable pointer like the original, because the callee may return without writing EAX; the lab mock
// sometimes returns its ENTRY EAX unchanged); not-found path: the result of the last 0x005B28D0 call (the ZString destructor: `mov eax,[ecx]` first, so every path writes EAX; the value is the
// string's data pointer or the allocator's free result: STACK/ALLOCATOR JUNK, in the original a stack address of ITS frame, in ours the address in OUR frame -- it cannot be bit-identical in the
// game; callers have no use for it). The vf113 call is preloaded with EAX = &s2 as in the original (a callee that does not write EAX makes ECX = &s2 for the 0x005B3060 call).
// R2: the strings are 0x80 bytes each (the callees write the whole object). The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read once on the not-found path, used unchecked). Verified in the function lab (tests/lab/ZActionArbiter_vf143.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZActionArbiter_vf143_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// push b ; push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- the same with TWO stack arguments
__declspec(naked) uint32_t __stdcall ZActionArbiter_vf143_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZActionArbiter_vf143(void* self, void* /*edx*/, uint32_t ref) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    void* const list = base + 0x40;
    const uint32_t vt0 = rd<uint32_t>(self, 0x40);
    const uint32_t e = ZActionArbiter_vf143_CallThisEax1(static_cast<uintptr_t>(rd<uint32_t>(P(vt0), 0x2C)), A(list), vt0, ref);
    if (e != 0u) {
        wr<uint32_t>(P(e), 0x04, 0xFFFFFFFFu);
        wr<uint32_t>(P(e), 0x08, 0xFFFFFFFFu);
        return e;
    }
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t p = h2::callThis<uint32_t>(0x00424320, eng, ref);
    uint8_t frame[0x100];                                   // the original's `sub esp,0x100`: s1 = frame[0..0x80), s2 = frame[0x80..0x100)
    uint8_t* const s1 = frame;
    uint8_t* const s2 = frame + 0x80;
    const uint32_t vt = rd<uint32_t>(self, 0);
    const uint32_t r = ZActionArbiter_vf143_CallThisEax2(static_cast<uintptr_t>(rd<uint32_t>(P(vt), 0x1C4)), A(self), A(s2), A(s2), 1u);
    h2::callThis<uint32_t>(0x005B3060, P(r));
    const uint32_t r2 = h2::callThis<uint32_t>(0x005BDE90, P(p), A(s1), 1u);
    h2::callThis<uint32_t>(0x005B3060, P(r2));
    h2::callThis<uint32_t>(0x005B28D0, s1);
    return h2::callThis<uint32_t>(0x005B28D0, s2);
}

} // namespace h2::impl
