// FUN_00425c00 -- 0x00425C00 -- eventlist.cpp: destructor body of an event-list-like object: set the vtable pointer, free every owned buffer / sub-object, then tail-jump to the base cleanup.
//
//   uint32_t __thiscall FUN_00425c00(void* this);   // plain RET (no stack arguments); EAX = the result of the base cleanup 0x00428BC0 (tail jump)
//
// NON-CONTIGUOUS: the function is the entry stub 0x00425C00..0x00425C07 (`mov dword ptr [ecx],0x0063F598 ; jmp 0x00425C50`: an internal jump) plus the body 0x00425C50..0x00425D33.
// The bytes 0x00425C0B..0x00425C4F in between are 0x90 NOP filler and four separate tiny methods that this function never reaches (the queue size 308 covers them): 0x00425C10 `mov byte [ecx+0x50],1 ; ret`,
// 0x00425C20 `mov byte [ecx+0x50],0 ; ret`, 0x00425C30 `mov al,[ecx+0x50] ; ret`, 0x00425C40 `mov ecx,[ecx+0x14] ; jmp 0x00472240` (slots 10 / 11 / 12 / 19 of vtable 0x0063F598: tracked and verified as their own rows FUN_00425c10 .. FUN_00425c40 since r1225).
//
//   [this] = 0x0063F598;                                                   // vtable stored (the slot numbers of this class are not used here)
//   for the pointer fields in this order, each only when non-zero, then the field is set to 0:
//     +0x14, +0x1C, +0x18 : 0x00425D40(p) (__thiscall, ECX = p, no stack args: a `jmp 0x00428590` thunk, result ignored) ; 0x004029D0(p) (__cdecl, 1 argument, `add esp,4`: the free)
//     +0x08               : p->vt[0](1)   (call [eax]: the scalar deleting destructor, one argument, RET 4)
//     +0x0C, +0x40, +0x44, +0x51, +0x55, +0x5D : 0x004029D0(p)
//   [this+0x59] = 0;  return 0x00428BC0(this)   // tail `jmp 0x00428BC0` with ECX = this, written as call + return: the target takes no stack arguments (plain RET) and writes EAX itself
//                                               // before reading anything (`mov eax,[ecx]` at its start), so the EAX left by the frees is not an input of it.
// Order of the blocks, the field offsets (+0x51 / +0x55 / +0x5D are odd: a packed record) and the zeroing after each free are the original's. Result of every call but the last is ignored.
// pad: none inside the body. tail jmp 0x00428BC0 as call: target takes no stack args (RET).
// Verified in the function lab (tests/lab/FUN_00425c00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// A field that owns a heap block released through 0x004029D0 (preceded by the 0x00425D40 cleanup for the +0x14 / +0x1C / +0x18 kind).
inline void FreeField(void* self, uint32_t off, bool cleanupFirst) {
    const uint32_t p = h2::rd<uint32_t>(self, off);
    if (p == 0) return;
    if (cleanupFirst) h2::callThis<uint32_t>(0x00425D40, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)));
    h2::callCdecl<uint32_t>(0x004029D0, p);
    h2::wr<uint32_t>(self, off, 0);
}
} // namespace

uint32_t __fastcall FUN_00425c00(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0x0063F598u);
    FreeField(self, 0x14, true);
    FreeField(self, 0x1C, true);
    void* const obj = h2::rdp(self, 0x08);
    if (obj != nullptr) {
        h2::vcall<uint32_t>(obj, 0, 1u);                                     // scalar deleting destructor
        h2::wr<uint32_t>(self, 0x08, 0);
    }
    FreeField(self, 0x0C, false);
    FreeField(self, 0x18, true);
    FreeField(self, 0x40, false);
    FreeField(self, 0x44, false);
    FreeField(self, 0x51, false);
    FreeField(self, 0x55, false);
    FreeField(self, 0x5D, false);
    h2::wr<uint32_t>(self, 0x59, 0);
    return h2::callThis<uint32_t>(0x00428BC0, self);
}

} // namespace h2::impl
