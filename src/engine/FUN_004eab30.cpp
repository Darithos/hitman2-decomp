// FUN_004eab30 -- 0x004EAB30 -- hm2basecamera.cpp: write the camera's persistent fields to a save stream.
//
//   uint32_t __thiscall FUN_004eab30(void* this, void* stream);     // RET 4; EAX = (EAX after the last stream write & 0xFFFFFF00) | 1
//
//   0x004C4D20(this, stream)                    base-class save, __thiscall, RET 4 (result ignored)
//   I(v) = 0x0042BDC0(stream, v)                ZSaveGame::operator<<(int),    __thiscall, RET 4
//   F(p) = 0x0042BE80(stream, p) (12 bytes)     operator<<(float*) ; G(p) = 0x0042BEC0(stream, p) (36 bytes), both __thiscall, RET 4
//   W(p, n) = [[stream]+0x10](p, n)             the stream's slot 4 (raw write), TWO stack arguments (pop 8: the original pushes size then pointer, balanced)
//   I([+0x8A]); W(+0x92, 0x10); W(+0x9A, 0x10); F(+0xA2); F(+0xAE); G(+0xBA); F(+0xDE); G(+0xEA);
//   W(+0x10E, 0xC); W(+0x11A, 0xC); W(+0x128, 4); W(+0x12C, 4); I([+0x130]); I([+0x134]); W(+0x138, 1); W(+0x139, 0x10); W(+0x149, 0xC); W(+0x155, 0xC);
//   return true;
//
// EAX: the original ends `mov al,1`; bits 8..31 are the EAX left by the last raw write, whose callee may return without writing EAX. Every W goes through a naked preload thunk that enters the slot with
// the original's EAX at that site: the pointer argument (`lea eax,[edi+off]`), the vtable pointer for the two `mov eax,[esi]` sites (+0x10E and +0x138), and for the last write (+0x155) the result of the
// previous write (nothing writes EAX between them). Receiver = the stream (ZSaveGame family, slot 4 = raw write, pop 2 from the original's own pushes). Direct calls are plain (their callees write EAX but it is
// overwritten by the raw writes). The `push ecx ; mov eax,esp ; mov [eax],edx` for +0x134 is `push [edi+0x134]` read after the previous call.
// Verified in tests/lab/FUN_004eab30.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = stream ; eax = eaxIn ; edx = [stream] ; push size ; push ptr ; call [edx+0x10]
__declspec(naked) uint32_t __stdcall FUN_004eab30_Write(void* /*stream*/, uint32_t /*eaxIn*/, uint32_t /*ptr*/, uint32_t /*size*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 10h]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_004eab30(void* self, void* /*edx*/, void* stream) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    uint32_t last = 0;
    auto I = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, off)); };
    auto W = [&](uint32_t off, uint32_t n) { last = FUN_004eab30_Write(stream, base + off, base + off, n); };
    auto WV = [&](uint32_t off, uint32_t n) { last = FUN_004eab30_Write(stream, h2::rd<uint32_t>(stream, 0), base + off, n); };

    h2::callThis<uint32_t>(0x004C4D20, self, stream);
    I(0x8A);
    W(0x92, 0x10);
    W(0x9A, 0x10);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0xA2);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0xAE);
    h2::callThis<uint32_t>(0x0042BEC0, stream, base + 0xBA);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0xDE);
    h2::callThis<uint32_t>(0x0042BEC0, stream, base + 0xEA);
    WV(0x10E, 0xC);
    W(0x11A, 0xC);
    W(0x128, 4);
    W(0x12C, 4);
    I(0x130);
    I(0x134);
    WV(0x138, 1);
    W(0x139, 0x10);
    W(0x149, 0xC);
    last = FUN_004eab30_Write(stream, last, base + 0x155, 0xC);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
