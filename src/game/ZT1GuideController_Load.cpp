// ZT1GuideController_Load -- 0x0049B770 -- ZT1GuideController::Load(ZLoadGame*) (eventsbase.cpp): clear bit 0x40 of the flags dword at this+8, read the dword this+0x74 from the save stream,
// register a message with the engine object (0x004206E0 with the strings 0x00689220 / 0x00689144 and the line number 0x2FA) and keep the low word of its result at this+0x72.
//
//   uint32_t __thiscall ZT1GuideController_Load(void* this, void* stream);       // RET 4; EAX = (result of 0x004206E0 & 0xFFFFFF00) | 1  (`mov al,1`: only AL is written)
//
//   this->8 &= ~0x40;                                          // read, then written BEFORE the stream call
//   0x0042BDE0(stream, this + 0x74);                           // __thiscall on the stream, ONE stack argument (a pointer to read 4 bytes into), RET 4; always returns its ECX
//   r = 0x004206E0([[0x006A8C64] + 0x98], 0x00689220, 0, 0x00689144, 0x2FA);   // __thiscall on the engine object, 4 stack arguments (RET 16), g_pSysInterface used unchecked
//   *(uint16_t*)(this + 0x72) = (uint16_t)r;                   // `mov word ptr [esi+0x72],ax`
//   return (r & 0xFFFFFF00) | 1;
//
// EAX AT THE RET: `mov al,1` replaces only AL, so bits 8..31 are the result of 0x004206E0 (a 1079-byte function that is not proved to write EAX on every path): the call goes through a naked thunk
// that enters it with the original's EAX (= the result of 0x0042BDE0, untouched by the instructions between), and the lab mock is a naked pass-through that sometimes returns its entry EAX.
// Global read once: 0x006A8C64 (pointer; the lab gives it a mock block). Verified in the function lab (tests/lab/ZT1GuideController_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push d ; push c ; push b ; push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall with FOUR stack arguments (RET 16) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZT1GuideController_Load_CallEax4(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/) {
    __asm {
        push dword ptr [esp + 28]           // d
        push dword ptr [esp + 28]           // c
        push dword ptr [esp + 28]           // b
        push dword ptr [esp + 28]           // a
        mov  edx, [esp + 20]
        mov  ecx, [esp + 24]
        mov  eax, [esp + 28]
        call edx
        ret  28
    }
}
} // namespace

uint32_t __fastcall ZT1GuideController_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu;
    h2::wr<uint32_t>(self, 8, flags);
    const uint32_t eaxIn = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x74);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = ZT1GuideController_Load_CallEax4(h2::resolveCall(0x004206E0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(engine)), eaxIn,
                                                         0x00689220u, 0u, 0x00689144u, 0x2FAu);
    h2::wr<uint16_t>(self, 0x72, static_cast<uint16_t>(r));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
