// CTrespassBox_ReadInput -- 0x0050D1F0 -- trespassbox.cpp CTrespassBox::ReadInput(ZGEOM*, DBREAD&): read three floats from the stream and mark the box as initialised. Called from
// CTrespassBox::Init (0x0050D240) and Load (0x0050D2A4) as `push <reader> ; push <geom> ; mov ecx,esi ; call` (the reader is the result of a virtual call).
//
//   uint32_t __thiscall CTrespassBox_ReadInput(void* this, void* geom /*unused*/, void* reader);     // RET 8: two stack arguments (the first is never read)
//
//   *(float*)(this + 0x74) = (float)0x005C1240(reader);      // "operator float" of the reader: __thiscall, ECX = reader, no stack argument, plain RET, float in ST0 (advances the stream)
//   *(float*)(this + 0x78) = (float)0x005C1240(reader);      // fstp dword ptr [esi+0x78]
//   *(float*)(this + 0x7C) = (float)0x005C1240(reader);      // fstp dword ptr [esi+0x7C]
//   *(uint8_t*)(this + 0x72) = 1;
//   *(uint8_t*)(this + 0x73) = 0;
//   return <EAX left by the third 0x005C1240 call>;
//
// The PS2 twin (CTrespassBox::ReadInput(ZGEOM*, DBREAD&)) reads three floats into +0x7C/+0x80/+0x84 and sets two flags: same shape (PS2 offsets differ by +8 from PC).
// EAX AT THE RET: never written by the function itself, so it is the EAX 0x005C1240 leaves; that callee writes ALL of EAX on every path (`xor eax,eax` right after its prologue), so the
// caller's entry EAX never reaches the RET, no `entryEax` and no preload is needed. Each call and its FSTP are one naked helper (a C++ call cannot return both ST0 and EAX).
// Verified in the function lab (tests/lab/CTrespassBox_ReadInput.cpp), full EAX, the x87 stack compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,reader ; call edx (ST0 = float result, EAX = its EAX) ; mov ecx,dst ; fstp dword ptr [ecx] ; ret   (EAX is not touched after the call)
__declspec(naked) uint32_t __stdcall CTrespassBox_ReadInput_CallStore(uintptr_t /*fn*/, void* /*reader*/, void* /*dst*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        call edx
        mov  ecx, [esp + 12]
        fstp dword ptr [ecx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CTrespassBox_ReadInput(void* self, void* /*edx*/, void* /*geom*/, void* reader) {
    const uintptr_t fn = h2::resolveCall(0x005C1240);
    uint8_t* const p = static_cast<uint8_t*>(self);
    CTrespassBox_ReadInput_CallStore(fn, reader, p + 0x74);
    CTrespassBox_ReadInput_CallStore(fn, reader, p + 0x78);
    const uint32_t eax = CTrespassBox_ReadInput_CallStore(fn, reader, p + 0x7C);
    h2::wr<uint8_t>(self, 0x72, 1u);
    h2::wr<uint8_t>(self, 0x73, 0u);
    return eax;
}

} // namespace h2::impl
