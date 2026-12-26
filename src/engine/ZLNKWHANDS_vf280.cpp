// ZLNKWHANDS vtable slot 280 -- 0x00482EE0 -- clear hands state 9 (when `a` is the current reference) or state 10 (when `a` is 0 or equals this.vf309()), through vf239 / vf271.
//
//   uint32_t __thiscall ZLNKWHANDS_vf280(ZLNKWHANDS* this, uint32_t a);          // RET 4; the second parameter is the caller's EAX (entryEax), see below
//
// eax = entryEax;
// if (a != 0) {
//     0x00424310([0x006A8C64]->0x98 /*ECX*/, a);                                 // GeomPtrToRef; the result is dropped (EAX is overwritten by the next call)
//     ebx = this.vf308();  eax = this.vf309();                                   // vtable +0x4D0, +0x4D4, no stack args
//     if (ebx == a) { r = this.vf239(9);  if (r & 0xFF) return r;  return this.vf271(9, 0); }       // vtable +0x3BC (1 stack arg), +0x43C (2 stack args)
//     if (eax != a) return eax;                                                  // EAX = the vf309 result
// }
// r = this.vf239(0xA);  if (r & 0xFF) return r;  return this.vf271(0xA, 0);
//
// EAX AT THE vf239 CALLS: 0x004709E0 (ZIKLNKOBJ_vf239, the only slot-239 target of this class) returns after `xor al,al` / `mov al,1` / `setnz al` and its early exits leave bits 8..31 untouched, so when the
// vf239 result is returned (AL != 0) its upper bits are the EAX the original had AT THE CALL: the vf309 result on the first call, and on the last call either the vf309 result (a != 0, a == eax) or THE CALLER'S
// EAX (a == 0: nothing wrote EAX since entry). Hence `entryEax` and the naked thunk that preloads ECX/EAX. The vf271 / vf309 / vf308 results are plain (not leaky per the audit).
// Global read: 0x006A8C64 (pointer, read once on the a != 0 path; the engine object at +0x98 is only passed on). Verified in tests/lab/ZLNKWHANDS_vf280.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing all of EAX
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf280_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4u));
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf280(void* self, uint32_t entryEax, uint32_t a) {
    uint32_t eax = entryEax;
    if (a != 0u) {
        const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        h2::callThis<uint32_t>(0x00424310, eng, a);
        const uint32_t ebx = h2::vcall<uint32_t>(self, 308);
        eax = h2::vcall<uint32_t>(self, 309);
        if (ebx == a) {
            const uint32_t r = ZLNKWHANDS_vf280_CallEax1(slotFn(self, 239), bits(self), eax, 9u);
            if ((r & 0xFFu) != 0u) return r;
            return h2::vcall<uint32_t>(self, 271, 9u, 0u);
        }
        if (eax != a) return eax;
    }
    const uint32_t r = ZLNKWHANDS_vf280_CallEax1(slotFn(self, 239), bits(self), eax, 0xAu);
    if ((r & 0xFFu) != 0u) return r;
    return h2::vcall<uint32_t>(self, 271, 0xAu, 0u);
}

} // namespace h2::impl
