// ZItemContainer vtable slot 207 -- 0x00479A00 -- (x87) event handler: dispatch on a 16-bit id; one id forwards to a sub-object, the other re-synchronises a timer value of the object `b` refers to.
//
//   uint32_t __thiscall ZItemContainer_vf207(ZItemContainer* this, uint32_t id, ZEntity* b);          // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
// if ((uint16_t)id == (uint16_t)this->0x74) {                                  // word compare; AX = low word of the first argument
//     o = this->0x6E;                                                          // unaligned dword
//     vtO = o->0;  vtThis = this->0;                                           // both vtable pointers are read BEFORE the first call
//     r = o->vf9();                                                            // vtable +0x24, NO args (slot 9 is RET 0: 0x0043EDE0 / 0x00422720); EAX at the call = b. The `push eax` (b) before it is vf33's
//     this->vf33(r, b);                                                        // vtable +0x84 of the saved vtable (re-read from memory), 2 stack args (0x0043D140 -> 0x005BD0E0 is RET 8); result ignored
//     return 0;
// 2026-11-18: read before as o->vf9(b) + this->vf33(r) (pops add up the same, so the lab whose mocks shared the reading passed); through the naked thunk's fixed `ret 16`
//   that returned to a wrong address in the game once vf9 popped nothing (the former crash).
// }
// if ((uint16_t)id == (uint16_t)this->0x76) {
//     b->vf34(0x006873A4 /*address of a global*/, &out);                       // vtable +0x88, 2 stack args (RET 8); `out` is the CALLER'S first argument slot in the original (lea ecx,[esp+0x10]
//                                                                              //   after 3 pushes = entry ESP + 4): a dword the callee fills. Here a 16-byte local; only the dword is read back
//     g = 0x00424330([g_pSysInterface]->0x98, out);                            // GeomRefToPtr, __thiscall, 1 stack arg (full EAX on every path); used unchecked below (kept in EBX)
//     this->vf34(b);                                                           // vtable +0x88, 1 stack arg; result ignored
//     e = __ftol( (float)this->0x84 * float[0x0063BC1C] );                     // FLD m32 ; FMUL m32 ; call 0x005A145C (x87 in the live precision, done in an __asm thunk)
//     v = [g_pSysInterface]->0x38 - e;                                         // the global is RE-READ
//     g->vf187(this, v);                                                       // vtable +0x2EC, 2 stack args (RET 8): `push ecx` reserves the slot of v, then `push esi`
// }
// return 0;
//
// Callee-EAX: the vf9 result is an ARGUMENT of the next call, so it goes through a naked thunk that preloads ECX and EAX like the original (EAX = b); every other call result is ignored and
// EAX is cleared before the ret. The vf34 call on b writes `out` into the caller's argument area in the original (nothing observable for the caller: the stack arguments are dead after RET 8).
// Global read: 0x006A8C64 (pointer, twice). Address-of: 0x006873A4. Verified in the function lab (tests/lab/ZItemContainer_vf207.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method with NO stack arguments (RET 0) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ItemContainerVf207_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// fld dword [*p] ; fmul dword [*c] ; call fn   -- fn = __ftol (ST0 -> EAX, plain RET)
__declspec(naked) uint32_t __stdcall ItemContainerVf207_FtolMul(uintptr_t fn, const void* p, const void* c) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        fld  dword ptr [ecx]
        fmul dword ptr [edx]
        call dword ptr [esp + 4]
        ret  12
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* bitsPtr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZItemContainer_vf207(void* self, void* /*edx*/, uint32_t id, void* b) {
    const uint16_t ax = static_cast<uint16_t>(id);
    const uint32_t me = ptrBits(self);
    if (ax == h2::rd<uint16_t>(self, 0x74)) {
        void* const o = h2::rdp(self, 0x6E);
        const uint32_t vtO = h2::rd<uint32_t>(o, 0);
        const uint32_t vtThis = h2::rd<uint32_t>(self, 0);
        const uint32_t r = ItemContainerVf207_Call0(h2::rd<uint32_t>(bitsPtr(vtO), 0x24), ptrBits(o), ptrBits(b));
        reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t)>(h2::rd<uint32_t>(bitsPtr(vtThis), 0x84))(self, r, ptrBits(b));
        return 0u;
    }
    if (ax == h2::rd<uint16_t>(self, 0x76)) {
        volatile uint32_t out[4] = {id, ptrBits(b), 0u, 0u};                  // out dword = the original's caller-owned argument slot (the FIRST argument, `id`, when the callee does not write it); 16 bytes of room
        h2::vcall<uint32_t>(b, 34, h2::gaddr(0x006873A4), const_cast<uint32_t*>(&out[0]));
        const uint32_t outv = out[0];
        const uint32_t ebx = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), outv);
        h2::vcall<uint32_t>(self, 34, b);
        const uint32_t e = ItemContainerVf207_FtolMul(h2::resolveCall(0x005A145C), static_cast<const uint8_t*>(self) + 0x84, h2::gaddr(0x0063BC1C));
        const uint32_t sysv = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38);
        h2::vcall<uint32_t>(bitsPtr(ebx), 187, me, sysv - e);
    }
    return 0u;
}

} // namespace h2::impl
