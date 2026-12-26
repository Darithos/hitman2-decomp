// ZLNKWHANDS vtable slot 303 -- 0x00483DB0 -- set hands state 0xD (when `a` is this.vf309()) or 0xC (when `a` is this.vf308()) unless vf239 already reports it; no-op when this.vf330(a) is 0.
//
//   uint32_t __thiscall ZLNKWHANDS_vf303(ZLNKWHANDS* this, uint32_t a);          // RET 4; EAX = see below
//
// if (this.vf330(a) == 0) return 0;                                              // vtable +0x528, 1 stack arg; EAX = 0
// r = this.vf309();                                                              // vtable +0x4D4
// if (a == r) { s = this.vf239(0xD);  if (s & 0xFF) return s;  code = 0xD; }     // vtable +0x3BC, 1 stack arg
// else {
//     r = this.vf308();  if (a != r) return r;                                   // vtable +0x4D0; EAX = the vf308 result
//     s = this.vf239(0xC);  if (s & 0xFF) return s;  code = 0xC;
// }
// vt = *(uint32_t*)this;                                                         // `mov ebx,[esi]`: read AFTER the global / engine loads, used for the vf271 call
// h = 0x00424310([0x006A8C64]->0x98 /*ECX*/, a);                                 // GeomPtrToRef, __thiscall, 1 stack arg
// return vt[271](this, code, h);                                                 // vtable +0x43C, 2 stack args; EAX = its result
// EAX AT THE vf239 CALLS: both are `mov eax,[esi]` ... `call [eax+0x3bc]`: EAX = the vtable pointer of this. 0x004709E0 (the slot-239 target) returns after `xor al,al` / `mov al,1` / `setnz al`
// without writing the upper 24 bits on its early exits, and the result is returned when AL != 0, so the call goes through a naked thunk that preloads ECX and EAX like the original.
// The vf330 / vf309 / vf308 / vf271 results: EAX = 0 after a zero test, or plain full-EAX values (the audit finds no leaky target for them).
// Global read: 0x006A8C64 (pointer, read once per executed path; the engine object at +0x98 is only passed on). Verified in tests/lab/ZLNKWHANDS_vf303.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing all of EAX
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf303_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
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
inline uintptr_t vtSlot(uint32_t vt, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u)); }
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf303(void* self, void* /*edx*/, uint32_t a) {
    if (h2::vcall<uint32_t>(self, 330, a) == 0u) return 0u;
    uint32_t code;
    const uint32_t r309 = h2::vcall<uint32_t>(self, 309);
    if (a == r309) {
        const uint32_t vt0 = h2::rd<uint32_t>(self, 0);                              // mov eax,[esi]
        const uint32_t s = ZLNKWHANDS_vf303_CallEax1(vtSlot(vt0, 239), bits(self), vt0, 0xDu);
        if ((s & 0xFFu) != 0u) return s;
        code = 0xDu;
    } else {
        const uint32_t r308 = h2::vcall<uint32_t>(self, 308);
        if (a != r308) return r308;
        const uint32_t vt0 = h2::rd<uint32_t>(self, 0);                              // mov eax,[esi]
        const uint32_t s = ZLNKWHANDS_vf303_CallEax1(vtSlot(vt0, 239), bits(self), vt0, 0xCu);
        if ((s & 0xFFu) != 0u) return s;
        code = 0xCu;
    }
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                                   // mov ebx,[esi]
    const uint32_t h = h2::callThis<uint32_t>(0x00424310, eng, a);
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    return reinterpret_cast<Fn>(vtSlot(vt, 271))(self, code, h);
}

} // namespace h2::impl
