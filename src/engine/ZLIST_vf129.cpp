// ZLIST vtable slot 129 (also ZActionArbiter / ZConditionList) -- 0x00445240 -- add `item` to the list's item container (if not already there), then call this->vf134(item, 1).
//
//   uint32_t __thiscall ZLIST_vf129(ZLIST* this, uint32_t item);    // RET 4; EAX = the result of this->vf134(item, 1) as the callee leaves it (see CALLEE-EAX)
//
//   if (this->0x18 == 0) {                                        // lazily created container (ZWINOBJSPRITEHOLDER-family list, 0x1C bytes, vtable 0x0063B530 after 0x005ADE50)
//       mem = 0x004DFA10(0x1C);                                    // __cdecl allocator, the caller pops the argument
//       this->0x18 = mem ? 0x005ADE50(mem, 0x20, 0) : 0;           // __thiscall ctor, RET 8: args (0x20, 0); returns `this` (EAX = mem)
//   }
//   if (this->0x18->vf010(item) == 0)                              // slot 10 (+0x28), RET 4: "contains"; ECX = container, EAX = its vtable pointer at the call
//       this->0x18->vf001(item);                                   // slot 1 (+0x04), RET 4: add; [this+0x18] is RE-READ before each call; result dead (EAX overwritten next)
//   return this->vf134(item, 1);                                   // slot 134 (+0x218), RET 8: ZLIST_vf134 0x00445430; args pushed as (item, 1)
//
// The original runs inside an SEH frame (FS:[0] chain, handler 0x0062CAFB that frees `mem` when the ctor throws); it is not reproduced: if a callee throws, an outer handler runs instead and
// the raw allocation leaks. No game callee in this path throws (tools list it as a plain allocation + constructor).
//
// CALLEE-EAX: the result of vf134 is returned as the callee leaves it. Its target 0x00445430 does NOT write EAX on every path (it returns with `pop ebp ... ret 8` after an early `jz`
// without any write: EAX stays what it was at the call = the vtable pointer `mov eax,[esi]`), so the call goes through a naked thunk that loads ECX = this and EAX = this' vtable pointer
// exactly like the original (CallEax2); the lab mock for slot 134 is a naked pass-through that returns its entry EAX half of the time. Slot 10 of the container goes through the same kind
// of thunk (EAX = the container's vtable pointer at the call): only its full-EAX test result matters and a leaky class would change it.
// Assumptions the lab cannot check: the container's slot 10 / slot 1 pop exactly one argument (the real targets 0x005AE070 / 0x005ADEC0 are RET 4); an allocation failure makes the original
// dereference a null container (it crashes; the lab drove that path only on the original, see the test header).
// Verified in the function lab (tests/lab/ZLIST_vf129.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// __thiscall callee with ONE stack argument: ECX = ecxv, EAX = eaxIn at the call (the callee may return without writing EAX).
__declspec(naked) uint32_t __stdcall CallEax1(uintptr_t fn, void* ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
// __thiscall callee with TWO stack arguments (a1 is the first C argument = pushed last).
__declspec(naked) uint32_t __stdcall CallEax2(uintptr_t fn, void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call edx
        ret  20
    }
}
inline uint32_t vtableOf(const void* obj) { return rd<uint32_t>(obj, 0); }
inline uintptr_t slotFn(const void* obj, unsigned slot) { return rd<uint32_t>(rdp(obj, 0), slot * 4u); }
} // namespace

uint32_t __fastcall ZLIST_vf129(void* self, void* /*edx*/, uint32_t item) {
    if (rd<uint32_t>(self, 0x18) == 0u) {
        void* const mem = h2::callCdecl<void*>(0x004DFA10, 0x1Cu);
        uint32_t made = 0u;
        if (mem != nullptr) made = h2::callThis<uint32_t>(0x005ADE50, mem, 0x20u, 0u);
        wr<uint32_t>(self, 0x18, made);
    }
    void* list = rdp(self, 0x18);
    if (CallEax1(slotFn(list, 10), list, vtableOf(list), item) == 0u) {
        list = rdp(self, 0x18);
        h2::vcall<uint32_t>(list, 1, item);
    }
    return CallEax2(slotFn(self, 134), self, vtableOf(self), item, 1u);
}

} // namespace h2::impl
