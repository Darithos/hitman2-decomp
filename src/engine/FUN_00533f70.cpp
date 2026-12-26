// FUN_00533f70 -- 0x00533F70 (gfxhandler_hitman2.cpp; direct callers GetHM2MouseColi at 0x005341F2 and FUN_00533FA0 at 0x00534025; PS2 hint: CHM2Control::GetSubObject) -- ask this
// object (virtual slot 0, no argument) for a node, walk that node's child list (first child at +0x50, next sibling at +0x60) and return the +0x54 field of the first child that is
// derived from class id 0x0020002C; 0 when there is none.
//
//   uint32_t __thiscall FUN_00533f70(void* this);              // plain RET, no stack argument; EAX = [child+0x54] or 0 (all of EAX)
//
//   node = this->vf0();                                         // `mov eax,[ecx] ; call [eax]` : __thiscall, NO stack argument; the result is dereferenced
//   for (c = node->0x50; c != 0; c = c->0x60)                   // ESI keeps c across the calls
//       if (c->IsDerivedFrom(0x0020002C) & 0xFF) return c->0x54;   // 0x005BDB40: __thiscall, 1 stack argument (RET 4), result in AL only (setz / mov al,imm / xor al,al)
//   return 0;
//
// Callee-EAX: slot 0 of this's own vtable is called with EAX = the vtable pointer (`mov eax,[ecx]` is the last write) and its target may return without writing EAX, which then makes the
// vtable pointer the node: the call goes through a naked preload thunk with EAX = the vtable pointer. The IsDerivedFrom result is only tested in AL, nothing of it reaches EAX.
// Not driven by the lab: the real slot-0 target (it is a virtual method of unknown classes; the test gives a mock). The padding `lea esp,[esp]` before the loop is part of the function (executed
// once as a nop, counted in the 48 bytes).
// Verified in the function lab (tests/lab/FUN_00533f70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with NO stack argument (plain RET) that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_00533f70_Call0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_00533f70(void* self, void* /*edx*/) {
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                                                  // mov eax,[ecx]
    const uint32_t node = FUN_00533f70_Call0(slotFn(self, 0), ptrBits(self), vt);                   // call [eax]
    const void* child = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(node)), 0x50);
    while (child != nullptr) {
        if ((h2::callThis<uint32_t>(0x005BDB40, child, 0x0020002Cu) & 0xFFu) != 0u) return h2::rd<uint32_t>(child, 0x54);
        child = h2::rdp(child, 0x60);
    }
    return 0u;
}

} // namespace h2::impl
