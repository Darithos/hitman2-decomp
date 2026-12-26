// CElevatorHouse_Init -- 0x004D1E50 -- elevator.cpp: CElevatorHouse::Init(<unused>, reader): reads the elevator's setup from a property reader and looks up its seven sounds.
// Only reference: the vtable entry 0x00653028 (no direct caller).
//
//   uint32_t __thiscall CElevatorHouse_Init(CElevatorHouse* this, uint32_t unused, Reader* r);   // RET 8 (the first argument is never read; r = [esp+0x18] after 4 pushes)
//   EAX at the RET: the last 0x004206E0 result.
//
// Calls (thiscall on the reader r unless said otherwise): 0x005C1240 ReadFloat (float in ST0, stored as a float), 0x005C1330 ReadDword, 0x005C10C0 Read(dest) (RET 4),
// 0x005C1530 ReadWord (AX stored), 0x005C1430 (a dword, only for type 8); slot 5 of the object embedded at this+0x7A (+0x14, no argument; no vtable is stored in this function,
// 0x005C10C0 fills it; the epilogue-free stretch after it shows it pops none); 0x004206E0 on [sys+0x98] (thiscall, RET 0x10) seven times with a .data name string, 0, the
// file string 0x0068B6AC and a line number 0x4B..0x52.
// The type test `movsx ecx,al ; cmp ecx,0xFF ; je` can never be true (a sign-extended byte is never 255): the type byte is always masked with 0x3F (the test drives 0xFF).
//
// Callee-EAX (strict rule): 0x004206E0 ends with `mov ax,bx` (writes only AX; bits 16..31 come from a deeper callee) and its last result is this function's EAX, so all seven
// calls go through the naked thunk CElevatorHouse_Init_Call06E0 that enters it with the EAX the original has there: call 1 the EAX left by the type test (0x005C1430's result
// for type 8, else 0x005C1330's last result with AL = the masked type byte), calls 2 and 5 the g_pSysInterface value (`mov eax,[0x006A8C64]` loads it before them), calls
// 3 / 4 / 6 / 7 the previous call's result (the original loads ECX / EDX from the global there).
// Global read: 0x006A8C64 (g_pSysInterface, pointer, read once per sound lookup, 7 reads).
// Verified in the function lab (tests/lab/CElevatorHouse_Init.cpp) at FNLAB_PC=24 and 53. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uintptr_t CElevatorHouse_Init_tgt = 0;
// ECX = db, EAX = the original's EAX at the call, then name, 0, file, line pushed like the original (line first); 0x004206E0 pops the four (RET 0x10)
__declspec(naked) uint32_t __stdcall CElevatorHouse_Init_Call06E0(void* /*db*/, uint32_t /*eaxIn*/, uint32_t /*name*/, uint32_t /*zero*/, uint32_t /*file*/, uint32_t /*line*/) {
    __asm {
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        mov  ecx, dword ptr [esp + 14h]
        mov  eax, dword ptr [esp + 18h]
        call dword ptr [CElevatorHouse_Init_tgt]
        ret  18h
    }
}
} // namespace

uint32_t __fastcall CElevatorHouse_Init(void* self, void* /*edx*/, uint32_t /*unused*/, void* r) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(t, 0x2A8, 0u);
    h2::wr<float>(t, 0x72, h2::callThis<float>(0x005C1240, r));
    h2::wr<uint32_t>(t, 0x76, h2::callThis<uint32_t>(0x005C1330, r));
    void* const sub = t + 0x7A;
    h2::callThis<uint32_t>(0x005C10C0, r, sub);
    h2::vcall<uint32_t>(sub, 5);
    h2::callThis<uint32_t>(0x005C10C0, r, t + 0x126);
    h2::wr<uint16_t>(t, 0x1D2, (uint16_t)h2::callThis<uint32_t>(0x005C1530, r));
    h2::wr<uint16_t>(t, 0x1D4, (uint16_t)h2::callThis<uint32_t>(0x005C1530, r));
    h2::wr<uint32_t>(t, 0x1DA, h2::callThis<uint32_t>(0x005C1330, r));
    h2::wr<uint32_t>(t, 0x1D6, h2::callThis<uint32_t>(0x005C1330, r));
    const uint32_t last = h2::callThis<uint32_t>(0x005C1330, r);
    h2::wr<uint32_t>(t, 0x1DE, last);
    uint8_t type = h2::rd<uint8_t>(h2::rdp(r, 0), 0);
    type &= 0x3F;                                                       // `movsx ecx,al ; cmp ecx,0xFF ; je` is never taken
    uint32_t eax = (last & 0xFFFFFF00u) | type;
    if (type == 8) {
        eax = h2::callThis<uint32_t>(0x005C1430, r);
        h2::wr<uint32_t>(t, 0x1E2, eax);
    } else {
        h2::wr<uint32_t>(t, 0x1E2, 0u);
    }
    h2::wr<uint32_t>(t, 0x1E6, 0u);
    h2::wr<uint32_t>(t, 0x2A4, 0u);

    CElevatorHouse_Init_tgt = h2::resolveCall(0x004206E0);
    const uint32_t file = (uint32_t)(uintptr_t)h2::gaddr(0x0068B6AC);
    uint32_t sys = h2::g<uint32_t>(0x006A8C64);                        // call 1: EAX = the type test's leftover
    eax = CElevatorHouse_Init_Call06E0(h2::rdp((void*)(uintptr_t)sys, 0x98), eax, (uint32_t)(uintptr_t)h2::gaddr(0x0068B69C), 0u, file, 0x4Bu);
    h2::wr<uint16_t>(t, 0x296, (uint16_t)eax);
    sys = h2::g<uint32_t>(0x006A8C64);                                  // call 2: `mov eax,[0x006A8C64]`: EAX = the global's value
    eax = CElevatorHouse_Init_Call06E0(h2::rdp((void*)(uintptr_t)sys, 0x98), sys, (uint32_t)(uintptr_t)h2::gaddr(0x0068B688), 0u, file, 0x4Cu);
    h2::wr<uint16_t>(t, 0x298, (uint16_t)eax);
    sys = h2::g<uint32_t>(0x006A8C64);                                  // call 3: EAX = the previous result
    eax = CElevatorHouse_Init_Call06E0(h2::rdp((void*)(uintptr_t)sys, 0x98), eax, (uint32_t)(uintptr_t)h2::gaddr(0x0068B670), 0u, file, 0x4Du);
    h2::wr<uint16_t>(t, 0x29A, (uint16_t)eax);
    sys = h2::g<uint32_t>(0x006A8C64);                                  // call 4: EAX = the previous result
    eax = CElevatorHouse_Init_Call06E0(h2::rdp((void*)(uintptr_t)sys, 0x98), eax, (uint32_t)(uintptr_t)h2::gaddr(0x0068B65C), 0u, file, 0x4Eu);
    h2::wr<uint16_t>(t, 0x29C, (uint16_t)eax);
    sys = h2::g<uint32_t>(0x006A8C64);                                  // call 5: EAX = the global's value
    eax = CElevatorHouse_Init_Call06E0(h2::rdp((void*)(uintptr_t)sys, 0x98), sys, (uint32_t)(uintptr_t)h2::gaddr(0x00686AC0), 0u, file, 0x4Fu);
    h2::wr<uint16_t>(t, 0x29E, (uint16_t)eax);
    sys = h2::g<uint32_t>(0x006A8C64);                                  // call 6: EAX = the previous result
    eax = CElevatorHouse_Init_Call06E0(h2::rdp((void*)(uintptr_t)sys, 0x98), eax, (uint32_t)(uintptr_t)h2::gaddr(0x0068B650), 0u, file, 0x50u);
    h2::wr<uint16_t>(t, 0x2A2, (uint16_t)eax);
    sys = h2::g<uint32_t>(0x006A8C64);                                  // call 7: EAX = the previous result
    eax = CElevatorHouse_Init_Call06E0(h2::rdp((void*)(uintptr_t)sys, 0x98), eax, (uint32_t)(uintptr_t)h2::gaddr(0x0068B63C), 0u, file, 0x52u);
    h2::wr<uint16_t>(t, 0x2A0, (uint16_t)eax);
    h2::wr<uint8_t>(t, 0x2B8, 1u);
    return eax;
}

} // namespace h2::impl
