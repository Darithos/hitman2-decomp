// CGuiMain_Init -- 0x005354F0 -- reads the GUI main window's layout values from a DBREAD stream into the object and looks up three named things through the manager at
// g_pSysInterface+0x189C.
//
//   uint32_t __thiscall CGuiMain_Init(void* this, void* a1 /*never read*/, void* a2 /*the DBREAD stream*/);   // RET 8; EAX = g_pSysInterface ptr (early exits) or the last vf24 result
//
//   [this+0x72] = 0
//   13 times: r = 0x005C1430(a2)   (DBREAD::operator uint: __thiscall on the stream, no stack args, RET 0, writes EAX on every path)
//   stored in order to [this+]: 0x168, 0xBFC, 0xC04, 0xBF0, 0xC2C, 0x164, 0xC0C, 0xC10, 0xC14, 0x15C, 0x160, 0x158 (12 dwords); the 13th result stays in a register (id)
//   m = [[g_pSysInterface 0x006A8C64] + 0x189C]
//   if (m != 0 && id != 0) {
//       [this+0x12A] = m.vf24(id, 0x00691580) ; (g re-read) [this+0x12E] = m.vf24(id, 0x00691574) ; (g re-read) [this+0x132] = m.vf24(id, 0x00691568)     (slot 0x60/4 = 24, 2 stack args, RET 8)
//   }
//   return EAX
//
// EAX: the g_pSysInterface pointer when m or id is 0 (`mov eax,[0x006A8C64]` is the last EAX write), else the third vf24 result in full. Callee-EAX: vf24 is entered with EAX = the
// g_pSysInterface pointer each time (preload thunk, the results are stored in memory). 0x005C1430 ends `mov eax,edx` on every path (read its asm). receiver unknown slot 24 (the manager
// object behind [g+0x189C]; mocked with the pops of the 2 pushes = 8 bytes). Verified in the function lab (tests/lab/CGuiMain_Init.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; push b ; push a ; call [edx+0x60]       (slot 24, two stack args)
__declspec(naked) uint32_t __stdcall CGuiMain_Init_V24Eax(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x60]
        ret  16
    }
}
} // namespace

uint32_t __fastcall CGuiMain_Init(void* self, void* /*edx*/, void* /*a1*/, void* a2) {
    h2::wr<uint32_t>(self, 0x72, 0u);
    h2::wr<uint32_t>(self, 0x168, h2::callThis<uint32_t>(0x005C1430, a2));
    h2::wr<uint32_t>(self, 0xBFC, h2::callThis<uint32_t>(0x005C1430, a2));
    h2::wr<uint32_t>(self, 0xC04, h2::callThis<uint32_t>(0x005C1430, a2));
    h2::wr<uint32_t>(self, 0xBF0, h2::callThis<uint32_t>(0x005C1430, a2));
    h2::wr<uint32_t>(self, 0xC2C, h2::callThis<uint32_t>(0x005C1430, a2));
    h2::wr<uint32_t>(self, 0x164, h2::callThis<uint32_t>(0x005C1430, a2));
    h2::wr<uint32_t>(self, 0xC0C, h2::callThis<uint32_t>(0x005C1430, a2));
    h2::wr<uint32_t>(self, 0xC10, h2::callThis<uint32_t>(0x005C1430, a2));
    h2::wr<uint32_t>(self, 0xC14, h2::callThis<uint32_t>(0x005C1430, a2));
    h2::wr<uint32_t>(self, 0x15C, h2::callThis<uint32_t>(0x005C1430, a2));
    h2::wr<uint32_t>(self, 0x160, h2::callThis<uint32_t>(0x005C1430, a2));
    h2::wr<uint32_t>(self, 0x158, h2::callThis<uint32_t>(0x005C1430, a2));
    const uint32_t id = h2::callThis<uint32_t>(0x005C1430, a2);
    void* sys = h2::gp(0x006A8C64);
    void* m = h2::rdp(sys, 0x189C);
    if (m == nullptr || id == 0) return (uint32_t)(uintptr_t)sys;
    uint32_t r = CGuiMain_Init_V24Eax(m, (uint32_t)(uintptr_t)sys, id, 0x00691580u);
    h2::wr<uint32_t>(self, 0x12A, r);
    sys = h2::gp(0x006A8C64);
    m = h2::rdp(sys, 0x189C);
    r = CGuiMain_Init_V24Eax(m, (uint32_t)(uintptr_t)sys, id, 0x00691574u);
    h2::wr<uint32_t>(self, 0x12E, r);
    sys = h2::gp(0x006A8C64);
    m = h2::rdp(sys, 0x189C);
    r = CGuiMain_Init_V24Eax(m, (uint32_t)(uintptr_t)sys, id, 0x00691568u);
    h2::wr<uint32_t>(self, 0x132, r);
    return r;
}

} // namespace h2::impl
