// CLevelControl81_Init -- 0x00502BF0 -- CLevelControl81::Init(a, reader) : run the base-class Init 0x00506220 with both arguments, read two records from the reader object into this+0x261 and
// this+0x30D (0x005C10C0, reader as ECX, one stack argument), then store the reader's next value (0x005C1430, reader as ECX) at this+0x3B9. Returns that value.
//
//   uint32_t __thiscall CLevelControl81_Init(void* this, void* a, void* reader);   // RET 8; EAX = the 0x005C1430 call's EAX (all 32 bits)
//
//   0x00506220(this, a, reader);                  // __thiscall, two stack arguments (RET 8); result dead
//   0x005C10C0(reader, this + 0x261);             // __thiscall, one stack argument (RET 4); result dead
//   r2 = 0x005C10C0(reader, this + 0x30D);        // same callee; its result is the EAX 0x005C1430 is ENTERED with
//   r  = 0x005C1430(reader);                      // __thiscall, no stack argument (plain RET)
//   this->0x3B9 = r;                              // `mov [esi+0x3b9],eax` after the pops
//   return r;
//
// Callee-EAX rule: the EAX at the `ret` is 0x005C1430's, which may leave EAX untouched on some path, so the last call goes through a naked preload thunk (EAX = r2, ECX = reader) resolved
// through h2::resolveCall (ResEdx) so the lab can mock it; the lab mock of 0x005C1430 is a naked pass-through returning its entry EAX unchanged / AL replaced / random. No direct caller
// (vtable slot only). Verified in the function lab (tests/lab/CLevelControl81_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl CLC81Init_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall CLC81Init_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call CLC81Init_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov ecx,reader ; mov eax,eaxIn ; call 0x005C1430       -- no stack argument, entered with EAX = eaxIn
__declspec(naked) uint32_t __stdcall CLC81Init_Call1430(void* /*reader*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push 0x005C1430
        call CLC81Init_ResEdx
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall CLevelControl81_Init(void* self, void* /*edx*/, void* a, void* reader) {
    h2::callThis<uint32_t>(0x00506220, self, a, reader);
    h2::callThis<uint32_t>(0x005C10C0, reader, reinterpret_cast<uint8_t*>(self) + 0x261);
    const uint32_t r2 = h2::callThis<uint32_t>(0x005C10C0, reader, reinterpret_cast<uint8_t*>(self) + 0x30D);
    const uint32_t r = CLC81Init_Call1430(reader, r2);
    h2::wr<uint32_t>(self, 0x3B9, r);
    return r;
}

} // namespace h2::impl
