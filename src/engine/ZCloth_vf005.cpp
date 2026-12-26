// ZCloth vtable slot 5 -- 0x00435D90 -- save the cloth to the stream `s` (the serialisation counterpart of ZCloth_vf006).
//
//   uint32_t __thiscall ZCloth_vf005(ZCloth* this, ZStream* s);          // RET 4; EAX: see below
//
// if (!(0x0043BBF0(this, s) & 0xFF)) return <that callee's EAX>;         // base-class part (ZGEOM_vf005, __thiscall, RET 4); returns AL = 1 and a pointer in the upper bytes
// geo = [0x006A8C64]->0x98;                                               // g_pSysInterface (global POINTER, used unchecked), read before each of the two conversions
// s << this->0x90;                                                        // 0x0042BDC0 = operator<< (__thiscall on the stream, RET 4; `mov eax,esi` = full EAX)
// s << 0x00424310(geo, this->0x94);                                       // GeomPtrToRef (__thiscall RET 4: mov ecx,[ecx+4]; jmp ...; its EAX is always fully written)
// s << 0x00424310(geo, this->0xC4);                                       // the second global read happens after the load of this->0xC4
// s << this->0x84;  s << this->0xA4;
// s->vf4(this->0x88, this->0x84 << 1);                                    // vtable +0x10 on the stream, __thiscall, 2 stack args (pointer, byte count)
// return (EAX of that virtual call & 0xFFFFFF00) | 1;                     // `mov al,1`: the upper 24 bits are the call's EAX
//
// EAX AT THE RET (callee-EAX): the stream class is unknown (any ZStream subclass); a Write method may return without writing EAX, then EAX is the value it had when it was
// called: this->0x84 << 1. The call therefore goes through a naked thunk that preloads ECX and EAX like the original. The early return gives 0x0043BBF0's EAX (a callee that
// writes the whole EAX on every path: AL = 1 always, so the early path is unreachable in the real game, but it is reproduced). 0x00424310 -> 0x004283E0 writes EAX first thing.
// Original frame: no locals, no stack buffers. Verified in the function lab (tests/lab/ZCloth_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- a __thiscall virtual method with TWO stack args that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZCloth_vf005_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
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

uint32_t __fastcall ZCloth_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    if ((r0 & 0xFFu) == 0) return r0;
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x90));
    {
        const uint32_t v = h2::rd<uint32_t>(self, 0x94);
        const void* const geo = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, geo, v);
        h2::callThis<uint32_t>(0x0042BDC0, stream, ref);
    }
    {
        const uint32_t v = h2::rd<uint32_t>(self, 0xC4);
        const void* const geo = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, geo, v);
        h2::callThis<uint32_t>(0x0042BDC0, stream, ref);
    }
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x84));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0xA4));
    const uint32_t n = h2::rd<uint32_t>(self, 0x84);
    const uint32_t buf = h2::rd<uint32_t>(self, 0x88);
    const uint32_t fn = h2::rd<uint32_t>(h2::rdp(stream, 0), 0x10);
    const uint32_t r = ZCloth_vf005_CallEax2(fn, ptrBits(stream), n << 1, buf, n << 1);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
