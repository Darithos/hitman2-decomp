// ZSlider vtable slot 110 -- 0x004C3040 -- load the slider from a property stream: ZCONTROL base read, three ints at +0xA4/+0xA8/+0xAC, one int that becomes a float at +0xB8,
// an optional reference table at +0xC8, then skip the rest of the record.
//
//   uint32_t __thiscall ZSlider_vf110(ZSlider* this, ZStream* stream);               // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// callThis(0x004BEFD0, this, stream);                                              // ZCONTROL_vf110 (__thiscall, RET 4); result ignored
// stream.read(this + 0xA4, 1);  stream.read(this + 0xA8, 1);  stream.read(this + 0xAC, 1);    // 0x005C0460(stream, ptr, count) (__thiscall, RET 8)
// slot = (uint32_t)stream;  callThis(0x005C0240, stream, &slot, 1);                // 0x005C0240 = a `jmp 0x005C0460` thunk; the original passes the address of its OWN argument slot
//                                                                                  // (the stream pointer sits there until the callee overwrites it), so `slot` starts as the stream pointer
// e = callThis(0x005BF8E0, stream);                                                // __thiscall, no stack args, record type in AL
// if (AL(e) == 9) e = callThis(0x005C08F0, stream, this + 0xC8);                   // __thiscall, 1 stack arg, RET 4
// r = callThis(0x005BF900, stream) with EAX = e at the call                        // skip-record: see below
// *(float*)(this + 0xB8) = (float)(uint32_t)slot;                                  // `fild qword [esp+8]` (high dword 0) / `fstp dword`: an exact unsigned->float conversion, slot re-read AFTER the calls
// return r;
//
// EAX AT THE RET: the result of 0x005BF900. That callee does not always write EAX: when the record's first byte is 0xFF it returns straight away with `mov al,[edx]` as its only write, i.e.
// EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the previous call (0x005BF8E0, or 0x005C08F0 when AL was 9): only `cmp al,9` and
// `mov ecx,esi` sit in between. The compiler cannot be told to keep that value in EAX, so the whole tail is done with a small naked thunk (ZSlider_vf110_CallEax0) that loads ECX and EAX
// before the call. 0x005BF8E0 and 0x005C08F0 write all of EAX on every path (`mov eax,[ecx+4]` ... / `lea eax,[ebx-4]`), they are not leaky.
//
// R2: the callee 0x005C0240/0x005C0460 writes `count` (= 1) dwords through the pointer: the original's slot is exactly one dword (its argument slot), so one dword is the right room.
// Verified in the function lab (tests/lab/ZSlider_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZSlider_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZSlider_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x004BEFD0, self, stream);
    h2::callThis<uint32_t>(0x005C0460, stream, base + 0xA4, 1u);
    h2::callThis<uint32_t>(0x005C0460, stream, base + 0xA8, 1u);
    h2::callThis<uint32_t>(0x005C0460, stream, base + 0xAC, 1u);
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x005C0240, stream, &slot, 1u);
    uint32_t e = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((e & 0xFFu) == 9u) e = h2::callThis<uint32_t>(0x005C08F0, stream, base + 0xC8);
    const uint32_t r = ZSlider_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), e);
    wr<float>(self, 0xB8, static_cast<float>(static_cast<double>(slot)));
    return r;
}

} // namespace h2::impl
