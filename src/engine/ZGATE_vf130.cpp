// ZGATE vtable slot 130 -- 0x0043A890 -- add a1 to the lazily created list object at this+0x49: `if (!list->vf10(a1)) list->vf1(a1);`.
//
//   uint32_t __thiscall ZGATE_vf130(void* this, uint32_t a1);        // RET 4; EAX = the result of the LAST virtual call (see below)
//
// list = *(this + 0x49);                                    // UNALIGNED pointer field
// if (!list) {                                              // lazy creation, the allocation result is checked
//     p = callCdecl(0x004DFA10, 0x1C);                      // allocator, __cdecl, 1 argument
//     list = p ? callThis(0x005ADE50, p, 4, 0) : 0;         // constructor (RET 8): thiscall, first argument 4, second 0; returns this in EAX
//     *(this + 0x49) = list;
// }
// list = *(this + 0x49);                                    // re-read (mov ecx,[esi+0x49])
// r = list->vf10(a1);                                       // vtable +0x28, 1 stack argument; EAX at the call = the vtable pointer ([ecx], read once)
// if (r) return r;                                          // test eax,eax (the whole EAX)
// list = *(this + 0x49);                                    // re-read again
// return list->vf1(a1);                                     // vtable +0x04, 1 stack argument; EAX at the call = 0 (the zero result of vf10)
//
// EAX AT THE RET: the result of the last virtual call, with the callee-EAX rule: both calls go through a naked helper that loads ECX and the EAX the original has at the call
// (vf10: the vtable pointer; vf1: exactly 0), so a target that returns after `mov al,..` / without writing EAX hands the same bits back. The list object is created by 0x005ADE50 here
// (vtable 0x0063B530: slot 10 = 0x005AE070 and slot 1 = 0x005ADEC0, both RET 4 and writing the whole EAX on every path); the helper does not rely on that.
// The original builds an MSVC 6 exception frame (fs:[0]) around the allocation + constructor; it is NOT reproduced (it only matters when an exception unwinds through the constructor).
// A null allocation result: the original stores 0 in this+0x49 and then dereferences it (crash in the game too); the same here (the lab compares the log and the stores up to the fault).
// Not checked by the lab: EDX at the target entry (the original has `mov edx,[ecx]` only for vf1, the helper loads the function pointer), the real allocator / constructor / list methods (mocked).
// Verified in the function lab (tests/lab/ZGATE_vf130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx, fn ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call edx   -- a __thiscall virtual method with ONE stack argument whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZGATE_vf130_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZGATE_vf130(void* self, void* /*edx*/, uint32_t a1) {
    void* list = h2::rdp(self, 0x49);
    if (!list) {
        void* const p = h2::callCdecl<void*>(0x004DFA10, 0x1Cu);
        list = p ? h2::callThis<void*>(0x005ADE50, p, 4u, 0u) : nullptr;
        h2::wr<uint32_t>(self, 0x49, ptrBits(list));
    }
    list = h2::rdp(self, 0x49);
    const uint32_t vt1 = h2::rd<uint32_t>(list, 0);
    const uint32_t r = ZGATE_vf130_CallEax1(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt1)), 0x28), ptrBits(list), vt1, a1);
    if (r) return r;
    list = h2::rdp(self, 0x49);
    const uint32_t vt2 = h2::rd<uint32_t>(list, 0);
    return ZGATE_vf130_CallEax1(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt2)), 0x04), ptrBits(list), 0u, a1);
}

} // namespace h2::impl
