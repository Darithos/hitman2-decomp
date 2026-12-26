// ZWINOBJ vtable slot 5 -- 0x004B98F0 -- save to a stream: the base (ZSTDOBJ) save 0x0043BBF0, then the window fields, then this.vf134(stream).
//
//   uint32_t __thiscall ZWINOBJ_vf005(ZWINOBJ* this, ZStream* stream);        // RET 4; EAX = (the this.vf134 result & 0xFFFFFF00) | 1   (only AL is written: `mov al,1`), see below
//
// callThis(0x0043BBF0, this, stream);                                         // base save (__thiscall, RET 4; result ignored)
// stream->Put32(this->0x18);  stream->Put32(this->0x1C);                      // 0x0042BDC0(stream, value): __thiscall, RET 4 (writes the dword through stream.vf4(&value, 4)); results ignored
// stream.vf4(this + 0x94, 1);                                                 // stream vtable slot 4 (+0x10) = write(ptr, byteCount): __thiscall, 2 stack args
// stream->Put32(this->0x20);  stream->Put32(this->0x24);
// stream.vf4(this + 0x28, 8);   stream.vf4(this + 0x44, 8);
// stream->Put8(byte this->0x96 (zero-extended));                              // 0x0042BE00(stream, value): __thiscall, RET 4; its result is what EAX holds when vf134 is entered
// this.vf134(stream);                                                         // this vtable slot 134 (+0x218), __thiscall, 1 stack arg (RET 4)
// return (EAX & 0xFFFFFF00) | 1;
//
// EAX AT THE RET: the original ends `call [edx+0x218] ; pop edi ; mov al,1 ; pop esi ; ret 4`, so bits 8..31 are whatever the vf134 override left in EAX. A vf134 that returns without
// writing EAX hands back the EAX it was entered with, which is the 0x0042BE00 result (nothing touches EAX between the two calls). A C++ call cannot choose EAX, so the virtual call goes
// through a small naked thunk (CallThisEax1) that loads EAX with that result first. Every value is re-read from the object right where the original re-reads it (after the calls before it).
// Verified in the function lab (tests/lab/ZWINOBJ_vf005.cpp). Not hooked into the game.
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

uint32_t __fastcall ZWINOBJ_vf005(void* self, void* /*edx*/, void* stream) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x18));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1C));
    h2::vcall<uint32_t>(stream, 4, static_cast<const void*>(me + 0x94), 1u);
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x20));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x24));
    h2::vcall<uint32_t>(stream, 4, static_cast<const void*>(me + 0x28), 8u);
    h2::vcall<uint32_t>(stream, 4, static_cast<const void*>(me + 0x44), 8u);
    const uint32_t eaxIn = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x96)));
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));
    const uint32_t r = CallThisEax1(reinterpret_cast<uintptr_t>(vt[134]), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), eaxIn,
                                    static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
