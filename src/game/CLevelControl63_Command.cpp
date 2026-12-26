// CLevelControl63_Command -- 0x005016E0 -- c6_3.cpp: level-control command hook of mission 6_3 (the patient / operation area). Dispatches on the command id a1 (low 16 bits) against the ids
// stored in the object; every handled command returns 0, everything else goes to the base class command 0x005063E0.
//
//   uint32_t __thiscall CLevelControl63_Command(void* this, uint32_t a1, void* a2);      // RET 8; EAX = 0 on every handled command, else the result of 0x005063E0 (EAX preloaded with a1)
//
//   id == w[+0x283]: if (!b[+0x26F]) { b[+0x261] = 1; [+0x262] = a2; 0x00501900(this); }                                     (plain RET, no arguments)
//   id == w[+0x285]: 0x00501AA0(this, 0); b[+0x261] = 0; [+0x262] = 0; [+0x266] = 0;                                        (RET 4)
//   id == w[+0x28B]: [+0x266] = a2[0]; [+0x26A] = a2[1]; b[+0x270] = 0;                                                     (a2 points at two dwords)
//   id == w[+0x287]: [+0x293]->vf70((uint32_t)w[+0x287], [+0x266], 0);                                                      ([[o]+0x118], three arguments)
//   id == w[+0x291]: s = 0x0068D5E0 ("PatientKilled"); [+0x6E]->vf71([+0x262], (uint32_t)w[+0x72], &s); 0x00501AA0(this, 0); b[+0x270] = 1;   ([[o]+0x11C], three arguments)
//   id == w[+0x281]: b[+0x26F] = 1; 0x00501AA0(this, 0);
//   else return 0x005063E0(this, a1, a2);                                                                                   (RET 8)
//
// writes own arg slot: the original stores the string pointer into its own argument slot a2 ([esp+0x10]) and passes the slot's address to vf71; here a local plays that role (the callee only reads
// the pointed-to dword, the lab mock logs the value). RET 8 callee-pop, nothing of the slot survives the call. Callee-EAX: EAX at the final call is a1 (`mov eax,[esp+4]` is still live), and
// 0x005063E0 starts with `mov ax,[esp+4]` (partial writes), so the call goes through a naked thunk that loads ECX / EAX like the original; the lab mock is a naked pass-through.
// Receivers of vf70 / vf71 are the objects stored at [+0x293] / [+0x6E] (class unknown, `receiver unknown slot 70 / 71`; pops 12 from the three pushes).
// Verified in the function lab (tests/lab/CLevelControl63_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,a1 ; push a2 ; push a1 ; call fn
__declspec(naked) uint32_t __stdcall CLC63_CallBase(uintptr_t /*fn*/, void* /*ecx*/, uint32_t /*a1*/, void* /*a2*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        push eax
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall CLevelControl63_Command(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    const uint16_t id = static_cast<uint16_t>(a1);
    if (id == h2::rd<uint16_t>(self, 0x283)) {
        if (h2::rd<uint8_t>(self, 0x26F) == 0) {
            h2::wr<uint8_t>(self, 0x261, 1);
            h2::wr<uint32_t>(self, 0x262, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a2)));
            h2::callThis<uint32_t>(0x00501900, self);
        }
        return 0u;
    }
    if (id == h2::rd<uint16_t>(self, 0x285)) {
        h2::callThis<uint32_t>(0x00501AA0, self, 0u);
        h2::wr<uint8_t>(self, 0x261, 0);
        h2::wr<uint32_t>(self, 0x262, 0);
        h2::wr<uint32_t>(self, 0x266, 0);
        return 0u;
    }
    if (id == h2::rd<uint16_t>(self, 0x28B)) {
        const uint32_t d0 = h2::rd<uint32_t>(a2, 0);
        h2::wr<uint32_t>(self, 0x266, d0);
        const uint32_t d1 = h2::rd<uint32_t>(a2, 4);
        h2::wr<uint32_t>(self, 0x26A, d1);
        h2::wr<uint8_t>(self, 0x270, 0);
        return 0u;
    }
    const uint32_t id287 = h2::rd<uint16_t>(self, 0x287);
    if (id == id287) {
        void* const obj = h2::rdp(self, 0x293);
        const uint32_t v266 = h2::rd<uint32_t>(self, 0x266);
        h2::vcall<uint32_t>(obj, 70, id287, v266, 0u);                     // vtable of the object at [+0x293]: [[o]+0x118]
        return 0u;
    }
    if (id == h2::rd<uint16_t>(self, 0x291)) {
        void* const obj = h2::rdp(self, 0x6E);
        const uint32_t w72 = h2::rd<uint16_t>(self, 0x72);
        uint32_t str = 0x0068D5E0u;                                        // "PatientKilled" (the original uses its own arg slot a2 for this)
        const uint32_t v262 = h2::rd<uint32_t>(self, 0x262);
        h2::vcall<uint32_t>(obj, 71, v262, w72, static_cast<void*>(&str)); // [[o]+0x11C]
        h2::callThis<uint32_t>(0x00501AA0, self, 0u);
        h2::wr<uint8_t>(self, 0x270, 1);
        return 0u;
    }
    if (id == h2::rd<uint16_t>(self, 0x281)) {
        h2::wr<uint8_t>(self, 0x26F, 1);
        h2::callThis<uint32_t>(0x00501AA0, self, 0u);
        return 0u;
    }
    return CLC63_CallBase(h2::resolveCall(0x005063E0), self, a1, a2);
}

} // namespace h2::impl
