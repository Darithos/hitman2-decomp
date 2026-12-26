// ZROOM vtable slot 157 -- 0x0044EFE0 -- forward (obj, arg) to the base handler 0x00440290; when obj->+0x54 is an object whose +0xC object has the type id 0x200015 at +0x23, resolve obj through
// the engine (0x00424300) and call this->vf206 with the result.
//
//   uint32_t __thiscall ZROOM_vf157(ZROOM* this, void* obj, uint32_t arg);      // RET 8; EAX: see below
//
// 0x00440290(this, obj, arg);                                    // __thiscall, RET 8, result ignored (EAX is overwritten next)
// p = obj->+0x54;                                                // EAX
// if (p == 0) return 0;                                          // EAX = p = 0
// if ([[p+0xC] + 0x23] != 0x200015) return p;                    // unaligned dword compare; EAX = p (the non-zero pointer)
// engine = [[0x006A8C64] + 0x98];  vt = [this];                  // g_pSysInterface (pointer global, unchecked); vt is kept in EBX (NOT re-read after the next call)
// r = 0x00424300(engine, obj);                                   // __thiscall, RET 4 (`mov ecx,[ecx+4]; jmp 0x428370`), result = EAX (full write; audit: non-leaky)
// return vt[0x338/4](this, r);                                   // slot 206, RET 4, EAX = its result
// Callee-EAX: ZROOM::vf206 (0x0044EF30) CAN return without writing EAX (`je 0x44EFD9` right after `push edi`): the original then returns the EAX it had at the call, which is r (the
// result of 0x00424300, still in EAX after `push eax`). The call therefore goes through a naked thunk that preloads ECX = this, EAX = r, EDX = 0 (the callee overwrites EDX before reading it).
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZROOM_vf157.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx,ecxv ; mov eax,eaxIn ; xor edx,edx ; call fn   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZROOM_vf157_CallVt1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]       // arg
        mov  ecx, [esp + 12]            // ecxv  (one push: the arguments now start at esp+8)
        mov  eax, [esp + 16]            // eaxIn
        xor  edx, edx
        call dword ptr [esp + 8]        // fn
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZROOM_vf157(void* self, void* /*edx*/, void* obj, uint32_t arg) {
    h2::callThis<uint32_t>(0x00440290, self, obj, arg);
    const uint32_t p = h2::rd<uint32_t>(obj, 0x54);
    if (p == 0) return p;
    const void* const q = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x0C);
    if (h2::rd<uint32_t>(q, 0x23) != 0x00200015u) return p;
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t r = h2::callThis<uint32_t>(0x00424300, engine, obj);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x338);
    return ZROOM_vf157_CallVt1(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), r, r);
}

} // namespace h2::impl
