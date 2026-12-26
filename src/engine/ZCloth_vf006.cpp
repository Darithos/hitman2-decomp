// ZCloth vtable slot 6 -- 0x00435E30 -- load the cloth from the stream `s` (the counterpart of ZCloth_vf005).
//
//   uint32_t __thiscall ZCloth_vf006(ZCloth* this, ZStream* s);          // RET 4; EAX: see below
//
// if (!(0x0043BC30(this, s) & 0xFF)) return <that callee's EAX>;         // base-class part (ZGEOM_vf006, __thiscall, RET 4; AL = 1 and a full EAX on every path)
// s >> &this->0x90;                                                       // 0x0042BDE0 = operator>> (__thiscall on the stream, RET 4): reads 4 bytes into the pointer
// s >> &s_slot;  this->0x94 = 0x00424330([0x006A8C64]->0x98, s_slot);     // the out variable of the original is its OWN ARGUMENT SLOT (`lea ecx,[esp+0x10]` = the slot of `s`)
// s >> &s_slot;  this->0xC4 = 0x00424330([0x006A8C64]->0x98, s_slot);     //   (s itself is kept in ESI): reproduced with the address of this function's parameter
// s >> &this->0x84;  s >> &this->0xA4;
// this->0x88 = buf = 0x004DFA10(this->0x84 << 1);                         // allocation (__cdecl, 1 arg); this->0x84 is re-read for the second use
// s->vf6(buf, this->0x84 << 1);                                           // vtable +0x18 on the stream, __thiscall, 2 stack args (pointer, byte count)
// return (EAX of that virtual call & 0xFFFFFF00) | 1;                     // `mov al,1`
//
// EAX AT THE RET (callee-EAX): the stream class is unknown; its Read method may return without writing EAX, then EAX is the value it had at the call: the allocation `buf`.
// The call therefore goes through a naked thunk that preloads ECX and EAX like the original. 0x00424330 -> 0x00428470 writes EAX first thing; 0x004DFA10 never depends on its
// entry EAX (loads EAX before its virtual call / tail jump); the early return gives 0x0043BC30's EAX (always written, AL = 1).
// Original frame: no locals; the pointer passed to operator>> is the argument slot (4 bytes). Verified in the function lab (tests/lab/ZCloth_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- a __thiscall virtual method with TWO stack args that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZCloth_vf006_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZCloth_vf006(void* self, void* /*edx*/, uint32_t streamArg) {
    void* const stream = reinterpret_cast<void*>(static_cast<uintptr_t>(streamArg));
    volatile uint32_t* const slot = &streamArg;                          // the original's out variable: its own argument slot
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043BC30, self, stream);
    if ((r0 & 0xFFu) == 0) return r0;
    h2::callThis<uint32_t>(0x0042BDE0, stream, ptrBits(self) + 0x90u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, ptrBits(const_cast<uint32_t*>(slot)));
    {
        const uint32_t v = *slot;
        const void* const geo = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t ptr = h2::callThis<uint32_t>(0x00424330, geo, v);
        h2::wr<uint32_t>(self, 0x94, ptr);
    }
    h2::callThis<uint32_t>(0x0042BDE0, stream, ptrBits(const_cast<uint32_t*>(slot)));
    {
        const uint32_t v = *slot;
        const void* const geo = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t ptr = h2::callThis<uint32_t>(0x00424330, geo, v);
        h2::wr<uint32_t>(self, 0xC4, ptr);
    }
    h2::callThis<uint32_t>(0x0042BDE0, stream, ptrBits(self) + 0x84u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, ptrBits(self) + 0xA4u);
    const uint32_t bytes = h2::rd<uint32_t>(self, 0x84) << 1;
    const uint32_t buf = h2::callCdecl<uint32_t>(0x004DFA10, bytes);
    const uint32_t bytes2 = h2::rd<uint32_t>(self, 0x84) << 1;
    h2::wr<uint32_t>(self, 0x88, buf);
    const uint32_t fn = h2::rd<uint32_t>(h2::rdp(stream, 0), 0x18);
    const uint32_t r = ZCloth_vf006_CallEax2(fn, ptrBits(stream), buf, buf, bytes2);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
