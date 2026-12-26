// ZItemTemplate vtable slot 184 -- 0x004731A0 -- walk the list at this+0x70; every entry whose geometry reference (+4) no longer resolves is removed from the list; every entry whose geometry has an
// "ItemState*" child that reports true (AL) is forwarded to `sink` (vtable slot 1, argument = the entry's reference).
//
//   uint32_t __thiscall ZItemTemplate_vf184(ZItemTemplate* this, ZObject* sink);     // RET 4; second parameter = entry EAX (see below)
//
// L = [this+0x70];  if (L == 0) return <caller's EAX on entry>;                    // `test ecx,ecx; jz` straight to the epilogue: EAX never written
// L.vf18(&it);                                                                     // vtable +0x48, 1 stack arg (RET 4); it = the 12-byte iterator of the original's frame (`sub esp,0xC`)
// e = [this+0x70].vf21(&it);                                                       // vtable +0x54, 1 stack arg; [this+0x70] RE-READ before every list call; the result is a pointer (ESI)
// while (e != 0) {                                                                 // the whole EAX is tested (`mov esi,eax; test esi,esi`)
//     g = 0x00424330([g_pSysInterface]->0x98 /*ECX*/, [e+4]);                      // GeomRefToPtr (__thiscall, 1 stack arg); the global is read AFTER [e+4] is loaded, [+0x98] before the call
//     if (g == 0)                    [this+0x70].vf17(&it);                        // vtable +0x44, 1 stack arg: remove the current entry
//     else if ((r = g.vf58(0x006872A4 /*"ItemState*"*/)) != 0                      // vtable +0xE8, 1 stack arg (RET 4); the whole EAX is tested
//              && (uint8_t)r.vf36() != 0)                                          // vtable +0x90, NO stack arg; ONLY AL is tested, EAX at the call = r (see below)
//         sink.vf1([e+4]);                                                         // vtable +0x04, 1 stack arg; [e+4] RE-READ
//     e = [this+0x70].vf21(&it);
// }
// return 0;
//
// EAX AT THE RET: the loop only ends when the last slot-21 result is 0 (the whole EAX is zero: `mov esi,eax; test esi,esi; jz`), so EAX = 0 on every path that reaches the loop test (an empty list on the
// very first call too); the ONLY other path -- this+0x70 == 0 -- never writes EAX, so it returns the CALLER's EAX on entry: hence the second parameter `uint32_t entryEax` (the hook stub copies the
// caller's EAX into EDX for it).
// CALLEE-EAX: the vf36 call consumes only AL, but slot-36 targets include 0x0043D0D0 (`mov ecx,[ecx+8]; jmp 0x005BD5D0`, statically flagged as able to return without writing EAX), so when such a target
// leaves EAX untouched the original's AL is the low byte of EAX AT THE CALL = r (the vf58 result, `mov ecx,eax` leaves EAX = r) with EDX = the vtable pointer ([r]): the call goes through a naked
// thunk (ZItemTemplate_vf184_CallVf36) that loads ECX = EAX = r and EDX = [r] exactly like the original; the lab mock is a naked pass-through that returns its entry EAX unchanged half the time.
// The slot-21 results (3 targets) are consumed as full pointers and none can leave EAX untouched (static audit); slot-58 results are only tested whole (2 targets, not leaky); 0x00424330 is not leaky.
// Locals (R2): `it` is 12 bytes in the original (`sub esp,0xC`); the slot-18/17/21 targets may write all of it. The original has no exception frame.
// Global read: 0x006A8C64 (g_pSysInterface pointer, used unchecked, once per entry). Address-of: 0x006872A4. Verified in the function lab (tests/lab/ZItemTemplate_vf184.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,r ; mov eax,ecx ; mov edx,[ecx] ; call [edx+0x90] ; ret 4   -- r.vf36() with the original's EAX (= r) and EDX (= vtable) at the call; returns the callee's EAX
__declspec(naked) uint32_t __stdcall ZItemTemplate_vf184_CallVf36(void* /*r*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        call dword ptr [edx + 0x90]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZItemTemplate_vf184(void* self, uint32_t entryEax, void* sink) {
    if (h2::rdp(self, 0x70) == nullptr) return entryEax;
    uint32_t it[3];                                             // the original's 12-byte iterator
    h2::vcall<uint32_t>(h2::rdp(self, 0x70), 18, static_cast<void*>(it));
    void* e = h2::vcall<void*>(h2::rdp(self, 0x70), 21, static_cast<void*>(it));
    while (e != nullptr) {
        const uint32_t ref = h2::rd<uint32_t>(e, 4);
        const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const g = h2::callThis<void*>(0x00424330, engine, ref);
        if (g == nullptr) {
            h2::vcall<uint32_t>(h2::rdp(self, 0x70), 17, static_cast<void*>(it));
        } else {
            void* const r = h2::vcall<void*>(g, 58, h2::gaddr(0x006872A4));
            if (r != nullptr && (ZItemTemplate_vf184_CallVf36(r) & 0xFFu) != 0u) {
                h2::vcall<uint32_t>(sink, 1, h2::rd<uint32_t>(e, 4));
            }
        }
        e = h2::vcall<void*>(h2::rdp(self, 0x70), 21, static_cast<void*>(it));
    }
    return 0u;
}

} // namespace h2::impl
