// Differential test: CIngameMenu_ReadInputs (0x00543BE0; thiscall, one stack argument, RET 4) against the original. Global fixture: g_pSysInterface (lab::SysIf, the engine object at +0x98).
// Direct callees mocked (arity from each callee's RET n): 0x005C1430 (ECX = stream, RET 0, random full EAX = the dword that is stored), 0x005C10C0 (ECX = stream, one stack argument = this+0xB4, RET 4),
// 0x004206E0 (ECX = engine object, FOUR stack arguments, RET 16; returns a random full EAX of which only AX is stored; it sometimes rewrites this+0xAC, which the original reads AFTER these calls),
// 0x00424330 (ECX = engine object, one stack argument, RET 4; returns the geom object or 0). The geom object's vtable slot 48 ([[g]+0xC0], one stack argument) is a NAKED pass-through mock that
// sometimes returns its entry EAX (the original enters with EAX = g) or only AL written: the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/CIngameMenu_ReadInputs.cpp"

namespace {
alignas(16) uint8_t g_self_543be0[0x200];
uint32_t g_out_543be0 = 0;
void* g_geom_543be0 = nullptr;
bool g_scribble_543be0 = false;

uint32_t __fastcall M4206E0_543be0(void* self, void*, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(0x004206E0, self, a, b, c2, d);
    if (g_scribble_543be0 && (lab::ret32() & 3) == 0) lab::put32(g_self_543be0, 0xAC, lab::ret32());
    return lab::ret32();
}
void* __fastcall M424330_543be0(void* self, void*, uint32_t a) {
    lab::rec(0x00424330, self, a);
    return (lab::ret32() & 3) == 0 ? nullptr : g_geom_543be0;
}
void __cdecl H48_543be0(void* ecxIn, uint32_t eaxIn, uint32_t a) {
    lab::rec(48, ecxIn, a);
    switch (lab::ret32() % 3) {
        case 0: g_out_543be0 = eaxIn; break;
        case 1: g_out_543be0 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_543be0 = lab::ret32(); break;
    }
}
__declspec(naked) void M48_543be0() {      // thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H48_543be0
        add  esp, 12
        mov  eax, dword ptr [g_out_543be0]
        ret  4
    }
}
} // namespace

LAB_TEST(0x00543BE0, 265, CIngameMenu_ReadInputs) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00543BE0;
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t geom[0x40];
    lab::MockVT geomvt;
    geomvt.set(48, (void*)&M48_543be0);
    g_geom_543be0 = geom;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self_543be0, sizeof g_self_543be0);
    sc.add(stream, sizeof stream);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C10C0, (void*)&lab::MockU32<0x005C10C0, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&M4206E0_543be0);
    cm.mock(0x00424330, (void*)&M424330_543be0);
    cm.sites({0x00543BEA, 0x00543BF7, 0x00543C04, 0x00543C11, 0x00543C25, 0x00543C2C, 0x00543C39, 0x00543C5E, 0x00543C84, 0x00543CA9, 0x00543CC8});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, g_self_543be0, sizeof g_self_543be0);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, geom, sizeof geom);
        lab::putp(geom, 0, geomvt.slot);
        sys.fill(c.rng);
        g_scribble_543be0 = (i & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_543be0, stream); }, [&] { return h2::impl::CIngameMenu_ReadInputs(g_self_543be0, nullptr, stream); });
    }
}
