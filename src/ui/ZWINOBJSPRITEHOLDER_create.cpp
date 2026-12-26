// ZWINOBJSPRITEHOLDER -- create function 0x004BBBF0 -- allocate a sprite-holder object, run its base constructor, install the vtable, register the object with the engine object's name table (three
// virtual calls, one assert check) and allocate its 0xAC-byte child list.
//
//   ZWINOBJSPRITEHOLDER* __fastcall-like ZWINOBJSPRITEHOLDER_create(uint32_t c1 /*ECX*/, uint32_t c2 /*EDX*/, uint32_t a3, uint32_t a4);     // RET 8; EAX = the new object or 0
//   (a hybrid register / stack signature: ECX and EDX are real inputs (the original saves them in EBX / EDI and passes them to the base constructor); the stack arguments a3, a4 are popped by RET 8.
//   MSVC SEH frame `push -1; push 0x6311E2; fs:[0]`: not observable, not reproduced. The original also reuses its a3 / a4 stack slots as scratch buffers (a3's slot = a two-dword out buffer for slot 34): see `slot`.)
//
// if (a4) o = 0x0043EE60(0x20, a4)  else  o = 0x0043EE00(0x20);            (__cdecl allocators, `add esp,8` / `add esp,4`; the result is the new object: ESI)
// if (!o) return 0;                                                         (EAX = 0)
// 0x00444DA0(ECX = o, a3, c1, c2);                                          (the base constructor, __thiscall RET 12, result ignored)
// [o] = 0x0064F6F8;                                                         (vtable)
// EO = [[0x006A8C64]+0x98];  x = 0x00422270(ECX = EO);                      (RET 0: `lea eax,[ecx+0x1C4B]`, a full value)
// slot = 0;  x->vf34(0x0068AAD0, &slot);                                    (`call [edx+0x88]`, 2 args: the name (address of a global string) and the out dword; vtable read AFTER slot = 0)
// p = 0x00424330([[g (re-read)]+0x98], slot);                               (RET 4: the registered object for that id, or 0)
// if (p != 0 && p != o) { h = [0x006A8C88]; if (h) h(); else INT3; }        (assert: `call eax` with EAX = h, ECX = junk; or the breakpoint, then execution continues)
// x2 = 0x00422270([[g (re-read)]+0x98]);  vt = [x2];                        (`mov edi,eax ; mov ebx,[edi]`: the vtable is read BEFORE the next call)
// id = 0x00424310([[g]+0x98], o);
// vt[24](x2, 0x0068AAD0, id, 4);                                            (`call [ebx+0x60]`, 3 args, through the SAVED vtable; result ignored)
// q = 0x004DFA10(0xAC);                                                     (__cdecl, `add esp,4`)
// [o+0x18] = q ? 0x005AE590(ECX = q) : 0;                                   (the list constructor, RET 0: its EAX (= q) is stored)
// return o;
//
// The two halves of the original (a4 != 0 / a4 == 0) differ only in the allocator call. EAX AT THE RET: `mov eax,esi` = the object (full), or `xor eax,eax` = 0. Neither depends on a callee's EAX.
// Callee-EAX used values: the allocator results (o), 0x00422270 (full write), 0x00424330 (chain 0x428470 -> 0x428400: full), 0x004DFA10 (the vcall of g_pSysMem slot 1: assumed full), the slot-34 out
// dword; nothing partial is known.
// ASSUMPTION (unchecked): the out dword `slot` is 4 bytes written by the slot-34 callee; this version gives it 8 bytes (the original's a3 and a4 slots).
// The INT3 / handler pointer 0x006A8C88: read once per check, after the 0x424330 call (technique of ZParticleController_vf131).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_create.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// EAX = h (`call eax`), or INT3 when h is null; execution continues after either
__declspec(naked) void __stdcall ZWINOBJSPRITEHOLDER_create_Handler(uint32_t /*h*/) {
    __asm {
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        ret  4
    L_int3:
        int  3
        ret  4
    }
}
uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* ptrOf(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
void* engineObj() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
uintptr_t fnAt(uint32_t vt, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(ptrOf(vt), slot * 4)); }
} // namespace

uint32_t __fastcall ZWINOBJSPRITEHOLDER_create(uint32_t c1, uint32_t c2, uint32_t a3, uint32_t a4) {
    const uint32_t o = (a4 != 0u) ? h2::callCdecl<uint32_t>(0x0043EE60, 0x20u, a4) : h2::callCdecl<uint32_t>(0x0043EE00, 0x20u);
    if (o == 0u) return 0u;
    void* const self = ptrOf(o);
    h2::callThis<uint32_t>(0x00444DA0, self, a3, c1, c2);
    h2::wr<uint32_t>(self, 0, 0x0064F6F8u);
    const uint32_t x = h2::callThis<uint32_t>(0x00422270, engineObj());
    volatile uint32_t slot[2];
    slot[0] = 0u;
    slot[1] = a4;
    h2::vcall<uint32_t>(ptrOf(x), 34, bitsOf(h2::gaddr(0x0068AAD0)), static_cast<void*>(const_cast<uint32_t*>(slot)));
    const uint32_t sv = slot[0];
    const uint32_t p = h2::callThis<uint32_t>(0x00424330, engineObj(), sv);
    if (p != 0u && p != o) ZWINOBJSPRITEHOLDER_create_Handler(h2::g<uint32_t>(0x006A8C88));
    const uint32_t x2 = h2::callThis<uint32_t>(0x00422270, engineObj());
    void* const eo = engineObj();
    const uint32_t vt = h2::rd<uint32_t>(ptrOf(x2), 0);
    const uint32_t id = h2::callThis<uint32_t>(0x00424310, eo, o);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t)>(fnAt(vt, 24))(ptrOf(x2), bitsOf(h2::gaddr(0x0068AAD0)), id, 4u);
    const uint32_t q = h2::callCdecl<uint32_t>(0x004DFA10, 0xACu);
    if (q == 0u) {
        h2::wr<uint32_t>(self, 0x18, 0u);
        return o;
    }
    h2::wr<uint32_t>(self, 0x18, h2::callThis<uint32_t>(0x005AE590, ptrOf(q)));
    return o;
}

} // namespace h2::impl
