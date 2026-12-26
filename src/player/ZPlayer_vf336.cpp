// ZPlayer vtable slot 336 -- 0x0045F410 -- ask the helper object at g_pSysInterface+0x189C about the id stored at this+0xB2E and the argument; when it answers, fetch this's
// vf9 object and let the engine helper 0x00441320 work with this+8 / this+8+0x24 / the answer.
//
//   uint32_t __thiscall ZPlayer_vf336(ZPlayer* this, uint32_t arg);      // RET 4; EAX: 0 on the three early exits (xor eax,eax), else the full EAX result of 0x00441320
//
// id = this->+0xB2E (unaligned dword);  if (id == 0) return 0;
// helper = [[0x006A8C64] + 0x189C];  if (helper == 0) return 0;                   // g_pSysInterface (pointer global, unchecked) -> the helper pointer is tested
// r = helper->vt[0x60](id, arg);                                                  // __thiscall, RET 8; EAX at the call = id (mov eax,[esi+0xB2E] is the last EAX write): a naked thunk
//                                                                                 // preloads ECX = helper, EAX = id, EDX = vtable, as the helper's class is unknown; if (r == 0) return 0;
// pos = [this+8];  vt = [this];                                                   // both read AFTER the call above
// rr = this->vt[0x24](/* no stack args */);                                       // slot 9, __thiscall, RET 0 (the original has already pushed the 6 arguments of the next call,
//                                                                                 //   they stay on the stack: the callee does not read or pop them)
// return 0x00441320(rr /*ECX*/, pos, pos + 0x24, r, 0, 0, 0);                    // RET 0x18 pops those 6 pushed arguments; its result is EAX (it writes EAX fully on every path:
//                                                                                 //   tools/audit_callee_eax.py finds no leaky path; `xor eax,eax` or `mov eax,ebp`)
// Callee-EAX: slot 9 results only feed ECX (non-leaky, RET 0); 0x00441320's result is returned (full-EAX writer); the helper's result feeds a test and an argument only.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZPlayer_vf336.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (RET 8) that may leave EAX alone.
__declspec(naked) uint32_t __stdcall ZPlayer_vf336_CallVt2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 24]       // a2
        push dword ptr [esp + 24]       // a1 (the arguments moved 4 bytes up with the first push)
        mov  ecx, [esp + 16]            // ecxv  (two pushes: the arguments now start at esp+12)
        mov  eax, [esp + 20]            // eaxIn
        mov  edx, [esp + 24]            // edxIn
        call dword ptr [esp + 12]       // fn
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZPlayer_vf336(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t id = h2::rd<uint32_t>(self, 0xB2E);
    if (id == 0) return 0u;
    void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (helper == nullptr) return 0u;
    const uint32_t vt = h2::rd<uint32_t>(helper, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x60);
    const uint32_t r = ZPlayer_vf336_CallVt2(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(helper)), id, vt, id, arg);
    if (r == 0) return 0u;
    const uint32_t pos = h2::rd<uint32_t>(self, 0x08);
    void* const rr = h2::vcall<void*>(self, 0x24 / 4);
    return h2::callThis<uint32_t>(0x00441320, rr, pos, pos + 0x24u, r, 0u, 0u, 0u);
}

} // namespace h2::impl
