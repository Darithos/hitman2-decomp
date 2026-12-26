// ZLNKWHANDS vtable slot 331 -- 0x00481960 -- ask `this` (slot 329) for the sub-object that belongs to `obj` and, when there is one, call its virtual slot 192 with `value`; a negative
// `value` is first replaced by 0 after a temporary ZString has been built and discarded for `obj`.
//
//   uint32_t __thiscall ZLNKWHANDS_vf331(ZLNKWHANDS* this, ZObj* obj, int32_t value);        // RET 8; EAX = 0, or the result of sub->vf192(value)
//
//   if (value < 0) {                                      // signed test; `obj` is dereferenced unchecked on this path only
//       ZString str;                                      // 0x80-byte local (frame: `sub esp,0x80`, then the saved fs:[0] record)
//       r = obj.vf113(&str, 1);                           // slot 113 (+0x1C4), thiscall, TWO stack args; the only target in every class is 0x0043C550 (returns the out pointer)
//       callThis(0x005B3060, r);                          // `mov eax,[ecx]; ret`, ECX = r, result dead
//       callThis(0x005B28D0, &str);                       // ZString::~ZString(), result dead
//       value = 0;
//   }
//   sub = this.vf329(obj);                                // slot 329 (+0x524), thiscall, ONE stack arg (RET 4); the only target is 0x00481810 (a pointer or 0; the full EAX is tested)
//   if (!sub) return 0;
//   return sub.vf192(value);                              // slot 192 (+0x300), thiscall, ONE stack arg (RET 4), receiver = the loaded pointer
//
// EAX AT THE RET (callee-EAX): 0 when sub == 0, else the result of sub's slot 192. `sub` is a pointer loaded from the game (any class holding that slot), and some targets of slot 192
// (0x00486160, 0x0047D190, 0x00475690: tools/audit_callee_eax.py marks them leaky) can return without writing all of EAX, in which case EAX is what it was at the call: `sub` itself (the
// original did `mov edx,[eax]; push ebx; mov ecx,eax; call [edx+0x300]`). The call therefore goes through a naked thunk that loads ECX and EAX with `sub` and pushes the argument; the
// lab mock is a naked pass-through that sometimes returns its entry EAX. The slot-329 result is used as a full dword (zero test), the 0x00481810 target writes EAX on every path.
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) and its try-level stores are not reproduced.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf331.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf331_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf331(void* self, void* /*edx*/, void* obj, int32_t value) {
    if (value < 0) {
        alignas(4) uint8_t str[0x80];                          // the original's `sub esp,0x80`: the whole block belongs to the ZString local
        const uint32_t r = h2::vcall<uint32_t>(obj, 113, static_cast<const void*>(str), 1u);
        h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)));
        h2::callThis<uint32_t>(0x005B28D0, str);
        value = 0;
    }
    const uint32_t sub = h2::vcall<uint32_t>(self, 329, obj);
    if (sub == 0u) return 0u;
    const uint32_t vt = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(sub)), 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x300);
    return ZLNKWHANDS_vf331_CallThisEax1(static_cast<uintptr_t>(fn), sub, sub, static_cast<uint32_t>(value));
}

} // namespace h2::impl
