// ZWINOBJ vtable slot 6 -- 0x004B9980 -- load from a stream: the 0x0047EC10 thunk (this.vf138()), the base (ZSTDOBJ) load 0x0043BC30, then the window fields, then this.vf135(stream).
//
//   uint32_t __thiscall ZWINOBJ_vf006(ZWINOBJ* this, ZStream* stream);        // RET 4; EAX = see below
//
// callThis(0x0047EC10, this);                                                 // __thiscall, no stack args, plain RET (`mov eax,[ecx] ; jmp [eax+0x228]` = this.vf138()); result ignored
// r = callThis(0x0043BC30, this, stream);                                     // base load (__thiscall, RET 4); only AL is tested
// if (AL(r) == 0) return r;                                                   // early RET 4: EAX = the 0x0043BC30 result in FULL (nothing else touches EAX)
// stream->Get32(&this->0x18);  stream->Get32(&this->0x1C);                    // 0x0042BDE0(stream, ptr): __thiscall, RET 4 (reads a dword through stream.vf6(ptr, 4)); results ignored
// stream.vf6(this + 0x94, 1);                                                 // stream vtable slot 6 (+0x18) = read(ptr, byteCount): __thiscall, 2 stack args
// stream->Get32(&this->0x20);  stream->Get32(&this->0x24);
// stream.vf6(this + 0x28, 8);   stream.vf6(this + 0x44, 8);
// stream->Get8(&this->0x96);                                                  // 0x0042BE20(stream, ptr): __thiscall, RET 4; its result is what EAX holds when vf135 is entered
// this.vf135(stream);                                                         // this vtable slot 135 (+0x21C), __thiscall, 1 stack arg (RET 4)
// this->0x95 = 1 (byte);
// return (EAX & 0xFFFFFF00) | 1;
//
// EAX AT THE RET: the full path ends `call [edx+0x21c] ; pop edi ; mov byte [esi+0x95],1 ; mov al,1 ; pop esi ; ret 4`, so bits 8..31 are whatever the vf135 override left in EAX. A vf135
// that returns without writing EAX hands back the EAX it was entered with, which is the 0x0042BE20 result. A C++ call cannot choose EAX, so the virtual call goes through a small naked
// thunk (CallThisEax1) that loads EAX with that result first. The AL==0 early exit cannot happen in the real game (0x0043BC30 always ends `mov al,1`) but it is reproduced and was driven
// in the lab with a scripted callee. Verified in the function lab (tests/lab/ZWINOBJ_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call dword ptr [esp + 8]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZWINOBJ_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0047EC10, self);
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043BC30, self, stream);
    if ((r0 & 0xFFu) == 0) return r0;
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<const void*>(me + 0x18));
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<const void*>(me + 0x1C));
    h2::vcall<uint32_t>(stream, 6, static_cast<const void*>(me + 0x94), 1u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<const void*>(me + 0x20));
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<const void*>(me + 0x24));
    h2::vcall<uint32_t>(stream, 6, static_cast<const void*>(me + 0x28), 8u);
    h2::vcall<uint32_t>(stream, 6, static_cast<const void*>(me + 0x44), 8u);
    const uint32_t eaxIn = h2::callThis<uint32_t>(0x0042BE20, stream, static_cast<const void*>(me + 0x96));
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));
    const uint32_t r = CallThisEax1(reinterpret_cast<uintptr_t>(vt[135]), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), eaxIn,
                                    static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)));
    wr<uint8_t>(self, 0x95, 1u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
