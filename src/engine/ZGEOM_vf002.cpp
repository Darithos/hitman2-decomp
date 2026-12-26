// ZGEOM vtable slot 2 -- 0x0043C0E0 -- destroy the list that hangs off this->0x10->0x14: walk it, release every element, delete the list object itself and clear the pointer.
//
//   uint32_t __thiscall ZGEOM_vf002(ZGEOM* this);          // plain RET, no stack args; RETURNS EAX = this->0x10 (the value `mov eax,[edi+0x10]` left last), see below
//
// P = this->0x10;  L = P->0x14;  if (L == 0) return P;
// L.vf18(&cookie);                                       (vtable +0x48; one stack arg: the address of a 12-byte local cookie, `sub esp,0xC`; result ignored)
// e = this->0x10->0x14.vf21(&cookie);                    (vtable +0x54; the whole chain this -> 0x10 -> 0x14 and the vtable are RE-READ before every call; EAX at the call = the cookie's address)
// while (e != 0) {                                       (the whole EAX is tested, `mov esi,eax ; test esi,esi`)
//     0x004029D0(e->0x10);                               (__cdecl, one stack arg: `add esp,4` after the call; result ignored)
//     sm = [0x006A8C58];                                 (g_pSysMem, a global POINTER used unchecked: `mov ecx,[0x6A8C58]` then `mov edx,[ecx]`)
//     if ((uint8_t)sm.vf46(e->0x14)) {                   (vtable +0xB8, __thiscall, 1 stack arg; only AL is tested; e->0x14 is read AFTER the global)
//         o = e->0x14; if (o) o.vf0(1);                  (scalar-deleting destructor with argument 1; e->0x14 RE-READ)
//     }
//     e = this->0x10->0x14.vf21(&cookie);
// }
// P2 = this->0x10;  sm = [0x006A8C58];  a = P2->0x14;     (this->0x10 read first, then the global, then the field)
// if ((uint8_t)sm.vf46(a)) { o = this->0x10->0x14; if (o) o.vf0(1); }
// P3 = this->0x10;  P3->0x14 = 0;  return P3;
//
// EAX AT THE RET: every exit ends in `mov eax,[edi+0x10]` (the L == 0 exit: the first read; the normal exit: the re-read just before the store of 0), so EAX = this->0x10 as read last, a clean
// pointer; no callee result reaches it. THE vf21 RESULT is however consumed as a full pointer (ESI): vf21 is a virtual method of a list object of unknown class that may return without writing
// EAX, in which case the original's EAX at the call stays, which is the ADDRESS OF THE COOKIE (`lea eax,[esp+8]` right before the push; entry ESP - 12): a stack address of the original's
// frame. It is reproduced as `_AddressOfReturnAddress() - 12` and loaded into EAX by a naked thunk (ZGEOM_vf002_CallEax1); the lab mock sometimes returns its entry EAX unchanged (and makes the
// words at ESP-12+0x10/+0x14 of the pinned stack readable the same way for both sides), the test pins the stack so that both sides have the same entry ESP.
// The AL results of vf46 are only tested in AL. LOCALS (R2): the cookie is 12 bytes in the original (the callee may write all of it).
// Globals read: 0x006A8C58 (g_pSysMem pointer, used unchecked, twice per run at most per element). Verified in the function lab (tests/lab/ZGEOM_vf002.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZGEOM_vf002_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// this->0x10->0x14.vf21(&cookie), chain and vtable re-read; EAX = the original's cookie address at the call
uint32_t nextElement(void* self, uint32_t* cookie, uint32_t origCookieAddr) {
    void* const list = rdp(rdp(self, 0x10), 0x14);
    const uint32_t vt = rd<uint32_t>(list, 0);
    const uint32_t fn = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x54);
    return ZGEOM_vf002_CallEax1(static_cast<uintptr_t>(fn), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(list)), origCookieAddr,
                                static_cast<uint32_t>(reinterpret_cast<uintptr_t>(cookie)));
}
} // namespace

uint32_t __fastcall ZGEOM_vf002(void* self, void* /*edx*/) {
    // The original's cookie sits at entry ESP - 12 (`sub esp,0xC`, `push edi`, `push esi`: lea [esp+8]); _AddressOfReturnAddress() is the entry ESP.
    const uint32_t origCookieAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(_AddressOfReturnAddress())) - 12u;
    void* const p0 = rdp(self, 0x10);
    void* const list = rdp(p0, 0x14);
    if (list == nullptr) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p0));
    uint32_t cookie[3];                                                 // the original's 12-byte local
    h2::vcall<void>(list, 18, &cookie[0]);
    uint32_t e = nextElement(self, &cookie[0], origCookieAddr);
    while (e != 0u) {
        const void* const elem = reinterpret_cast<const void*>(static_cast<uintptr_t>(e));
        h2::callCdecl<uint32_t>(0x004029D0, rd<uint32_t>(elem, 0x10));
        void* const sm = h2::gp(0x006A8C58);
        const uint32_t held = rd<uint32_t>(elem, 0x14);
        if ((h2::vcall<uint32_t>(sm, 46, held) & 0xFFu) != 0u) {
            void* const o = rdp(elem, 0x14);
            if (o != nullptr) h2::vcall<uint32_t>(o, 0, 1u);
        }
        e = nextElement(self, &cookie[0], origCookieAddr);
    }
    void* const p2 = rdp(self, 0x10);
    void* const sm = h2::gp(0x006A8C58);
    const uint32_t held = rd<uint32_t>(p2, 0x14);
    if ((h2::vcall<uint32_t>(sm, 46, held) & 0xFFu) != 0u) {
        void* const o = rdp(rdp(self, 0x10), 0x14);
        if (o != nullptr) h2::vcall<uint32_t>(o, 0, 1u);
    }
    void* const p3 = rdp(self, 0x10);
    wr<uint32_t>(p3, 0x14, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p3));
}

} // namespace h2::impl
