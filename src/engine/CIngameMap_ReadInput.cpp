// CIngameMap_ReadInput -- 0x0053F9C0 -- ingamemap.cpp: CIngameMap::ReadInput(DBREAD& in): reads the map's setup from the stream `in` (arg a1).
// Fourteen dwords (0x005C1430, thiscall on in, no argument) into this[0x8A], [0x7A], [0x7E], [0x82], [0x8E], [0x92], [0x96], [0x9A], [0x9E], [0x86],
// [0xA2], [0xA6], [0xAA], [0xAE]; 0x005C10C0(in, this+0xBA) (thiscall RET 4: reads a string into the object); one dword skipped; this[0xB6],
// this[0x16A]; this[0x166] = 0, this[0x172] = -1, this[0x16E] = 0x00691C90 (an address in .data); one dword skipped; this[0xB2]; this[0x18A] = 0.
// Then the object's id in the class database D = [0x006A8C58]: D->vf7(this) (+0x1C) != 0 -> id 0; else (D re-read) when D[8] (a function pointer)
// is set and D[0xC] <= this < D[0x10]: id = D[8](this) (`call eax`, ECX = this, no stack argument); else, when this[-4] == 0, D->vf41(this) (+0xA4)
// assigns one, and id = this[-4]. G = 0x00422270(engine) (engine = [g_pSysInterface+0x98]); G->vf24(0x0068DF98, id, 4) (+0x60, three arguments);
// bit 4 of byte this[0x2EE] cleared; this[0x1AA] = 0.
//
//   uint32_t __thiscall CIngameMap_ReadInput(void* this, DBREAD* in);   // RET 4
//   EAX AT THE RET: bits 8..31 = the G->vf24 result, AL = the new byte this[0x2EE] (`mov al,[..]; and al,0xEF`). vf24 is a virtual call through a
//   loaded pointer whose entry EAX is G: called through the naked preload thunk CIngameMap_ReadInput_Vf24 (EAX = G, callee-EAX rule).
// `call eax`: the target is a function pointer from the database; the caller pushes nothing for it and keeps no leftover, so it is called as a
// __thiscall without stack arguments (its RET n cannot be read statically: limits in the report).
// Globals: 0x006A8C58 (read once, then once more on the else path), 0x006A8C64 (read once). Written in C++ (no x87, no SEH, no EDX input).
// Verified in the function lab (tests/lab/CIngameMap_ReadInput.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __fastcall(G, edx, a, b, c): enters G->vf24 (+0x60) with ECX = G and EAX = G (the original's EAX at that call), stack arguments as pushed.
__declspec(naked) uint32_t __fastcall CIngameMap_ReadInput_Vf24(void* /*g*/, void* /*edx*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  eax, ecx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x60]
        ret  12
    }
}
typedef uint32_t(__thiscall* CIngameMap_IdFn)(void*);
} // namespace

uint32_t __fastcall CIngameMap_ReadInput(void* self, void* /*edx*/, void* in) {
    auto rdU = [in]() { return h2::callThis<uint32_t>(0x005C1430, in); };
    static const uint16_t kFields[14] = {0x8A, 0x7A, 0x7E, 0x82, 0x8E, 0x92, 0x96, 0x9A, 0x9E, 0x86, 0xA2, 0xA6, 0xAA, 0xAE};
    for (uint16_t off : kFields) h2::wr<uint32_t>(self, off, rdU());
    h2::callThis<uint32_t>(0x005C10C0, in, static_cast<uint8_t*>(self) + 0xBA);
    rdU();
    h2::wr<uint32_t>(self, 0xB6, rdU());
    h2::wr<uint32_t>(self, 0x16A, rdU());
    h2::wr<uint32_t>(self, 0x166, 0u);
    h2::wr<uint32_t>(self, 0x172, 0xFFFFFFFFu);
    h2::wr<uint32_t>(self, 0x16E, 0x00691C90u);
    rdU();
    h2::wr<uint32_t>(self, 0xB2, rdU());
    h2::wr<uint32_t>(self, 0x18A, 0u);

    uint32_t id;
    if (h2::vcall<uint32_t>(h2::gp(0x006A8C58), 7, self) != 0) {
        id = 0;
    } else {
        void* d = h2::gp(0x006A8C58);
        const uint32_t fn = h2::rd<uint32_t>(d, 0x8);
        const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
        if (fn != 0 && h2::rd<uint32_t>(d, 0xC) <= me && me < h2::rd<uint32_t>(d, 0x10)) {
            id = reinterpret_cast<CIngameMap_IdFn>(static_cast<uintptr_t>(fn))(self);
        } else {
            uint8_t* hdr = static_cast<uint8_t*>(self) - 4;
            if (h2::rd<uint32_t>(hdr, 0) == 0) h2::vcall<uint32_t>(d, 41, self);
            id = h2::rd<uint32_t>(hdr, 0);
        }
    }
    void* g = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    const uint32_t r = CIngameMap_ReadInput_Vf24(g, nullptr, 0x0068DF98u, id, 4u);
    const uint8_t b = static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x2EE) & 0xEF);
    h2::wr<uint8_t>(self, 0x2EE, b);
    h2::wr<uint32_t>(self, 0x1AA, 0u);
    return (r & 0xFFFFFF00u) | b;
}

} // namespace h2::impl
