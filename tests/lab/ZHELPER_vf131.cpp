// Differential test: ZHELPER_vf131 (0x00441C80) against the original code. Lab v2: direct callees 0x004029D0 (free, cdecl), 0x004DFA10 (alloc, cdecl: returns a test block),
// 0x005C2BE0 (matrix init, writes all 36 bytes of the caller's local frame) and 0x00404C80 (bare RET) are mocked; vtable slot 30 (RET 8) is a naked mock that sometimes
// returns its ENTRY EAX unchanged (the original calls with EAX = arg1, so the reimplementation must preload EAX) and logs the 36 matrix bytes it receives.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHELPER_vf131.cpp"

namespace {
alignas(16) uint8_t g_alloc[2][256];
int g_allocSel = 0;
uint32_t __cdecl M4029D0(uint32_t p) { lab::rec(0x4029D0, nullptr, p); return lab::ret32(); }
uint32_t __cdecl M4DFA10(uint32_t n) { lab::rec(0x4DFA10, nullptr, n); return (uint32_t)(uintptr_t)g_alloc[g_allocSel]; }
uint32_t __fastcall M5C2BE0(void* buf, void*) {                    // __thiscall, no stack args: fills the whole 36-byte local
    lab::rec(0x5C2BE0, nullptr);
    uint32_t* d = static_cast<uint32_t*>(buf);
    for (int i = 0; i < 9; ++i) d[i] = lab::ret32();
    return lab::ret32();
}
void __cdecl H404C80(void* self) { lab::rec(0x404C80, self); }
__declspec(naked) void M404C80() {                                 // the real callee is a bare RET: EAX (the result of vf30) must survive it
    __asm {
        push eax
        push ecx
        call H404C80
        add  esp, 4
        pop  eax
        ret
    }
}
uint32_t __cdecl HV30(void* ecxv, uint32_t eaxIn, const uint8_t* buf, uint32_t arg1) {
    lab::rec(30, ecxv, arg1);
    for (int i = 0; i < 36; ++i) lab::g_env.log.push_back(buf[i]);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MV30() {                                    // __thiscall(ecx, buf, arg1), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call HV30
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00441C80, 115, ZHELPER_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const char*, uint32_t);
    const Fn original = (Fn)0x00441C80;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.mock(0x00404C80, (void*)&M404C80);
    cm.sites({0x00441C95, 0x00441CAF, 0x00441CCE, 0x00441CE7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) char name[200];
    lab::MockVT vt;
    vt.set(30, (void*)&MV30);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_alloc[0], sizeof g_alloc[0]);
    sc.add(g_alloc[1], sizeof g_alloc[1]);
    sc.add(name, sizeof name);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_alloc[0], sizeof g_alloc[0]);
        lab::fill(c.rng, g_alloc[1], sizeof g_alloc[1]);
        lab::fill(c.rng, name, sizeof name);
        const uint32_t len = c.rng.below(5) == 0 ? 0u : c.rng.below(150);          // string length (0 = empty string)
        name[len] = 0;
        for (uint32_t k = 0; k < len; ++k) if (name[k] == 0) name[k] = 'a';
        g_allocSel = (int)c.rng.below(2);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x44, 0);                          // no old name: the free call is skipped
        const uint32_t arg1 = c.rng.u32(), value = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg1, name, value); }, [&] { return h2::impl::ZHELPER_vf131(self, nullptr, arg1, name, value); });
    }
}
