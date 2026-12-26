// Differential test: ZScrollArea_vf206 (0x004C1C80) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, pointer; lab::SysIf: [[g]+0x98]+0xAD8 is a random dword).
// Lab v2:
//   * `this` has a mock vtable: slot 170 (+0x2A8, no args: returns the root object), slot 210 (+0x348, 1 arg: NAKED mock that logs its entry EAX and sometimes returns it unchanged, like
//     the real 0x004C1E10 does for a zero argument). The root object holds at +0x68 an object whose vtable slot 105 (+0x1A4, 5 args) returns 0 or a random value.
//   * ZString helpers are call mocks: 0x005B2980 (ctor from char*, returns this, writes the whole 0x80-byte object), 0x005B2DA0 (concatenation, __thiscall(lhs; dst, rhs) RET 8: logs
//     hashes of lhs and rhs, writes all of dst, returns dst), 0x005B28D0 (destructor: logs a hash of the object). The ZString locals are stack objects: the mocks log hashes of their bytes,
//     never their addresses. 0x005B3060 (c_str, `mov eax,[ecx]; ret`) runs for real on the object the second concatenation wrote.
//   * Re-read checks: the second constructor mock changes this[4] (the original reads it after the constructor), the fifth destructor mock changes this[0xA8] AND swaps this's vtable
//     (the original re-reads both after the destructors).
// EAX (full) is compared: this[0xA8] on the early path, else the vf210 result (sometimes its entry EAX = the vtable pointer).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZScrollArea_vf206.cpp"

namespace {
alignas(16) uint8_t g_self[0x200];
alignas(16) uint8_t g_root[0x100];
alignas(16) uint8_t g_edi[0x40];
alignas(16) uint8_t g_str[0x40];
lab::MockVT g_vt, g_vt2, g_vtEdi;
int g_ctor = 0, g_dtor = 0;

uint32_t hash80(const void* p) {
    uint32_t h = 2166136261u;
    for (int i = 0; i < 0x80; ++i) { h ^= static_cast<const uint8_t*>(p)[i]; h *= 16777619u; }
    return h;
}
uint32_t __fastcall S170(void* self, void*) {
    lab::rec(170, self);
    return (uint32_t)(uintptr_t)g_root;
}
uint32_t __cdecl H210(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(210, ecxv, arg);
    lab::g_env.log.push_back(eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M210() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H210
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall S105(void* self, void*, uint32_t w, uint32_t z0, uint32_t cs, uint32_t z1, uint32_t z2) {
    lab::rec(105, self, w, z0, cs, z1, z2);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : lab::ret32();
}
uint32_t __fastcall M5B2980(void* self, void*, uint32_t s) {
    lab::rec(0x005B2980, nullptr, s);
    if (g_ctor == 1) lab::put32(g_self, 4, (lab::ret32() & 1) ? 0u : (uint32_t)(uintptr_t)g_str);     // the original reads this[4] AFTER the second constructor
    ++g_ctor;
    for (uint32_t off = 0; off < 0x80; off += 4) lab::put32(self, off, lab::ret32());
    return (uint32_t)(uintptr_t)self;
}
uint32_t __fastcall M5B2DA0(void* self, void*, void* dst, const void* rhs) {
    lab::rec(0x005B2DA0, nullptr);
    lab::g_env.log.push_back(hash80(self));
    lab::g_env.log.push_back(hash80(rhs));
    for (uint32_t off = 0; off < 0x80; off += 4) lab::put32(dst, off, lab::ret32());
    return (uint32_t)(uintptr_t)dst;
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    lab::g_env.log.push_back(hash80(self));
    if (g_dtor == 4) {                                                // the last destructor: the original re-reads this[0xA8] and the vtable afterwards
        lab::put32(g_self, 0xA8, lab::ret32() & 1 ? 0u : lab::ret32());
        if (lab::ret32() & 1) lab::putp(g_self, 0, g_vt2.slot);
    }
    ++g_dtor;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C1C80, 388, ZScrollArea_vf206) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C1C80;
    g_vt.set(170, (void*)&S170);
    g_vt.set(210, (void*)&M210);
    g_vt2.set(170, (void*)&S170);
    g_vt2.set(210, (void*)&M210);
    g_vtEdi.set(105, (void*)&S105);
    lab::SysIf sys;
    lab::CallMocks cm;
    cm.mock(0x005B2980, (void*)&M5B2980);
    cm.mock(0x005B2DA0, (void*)&M5B2DA0);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x004C1CC5, 0x004C1CDE, 0x004C1CFF, 0x004C1D1B, 0x004C1D3A, 0x004C1D86, 0x004C1D9A, 0x004C1DAE, 0x004C1DBF, 0x004C1DD6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_root, sizeof g_root);
    sc.add(g_edi, sizeof g_edi);
    sc.add(g_str, sizeof g_str);
    sys.declare(sc);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_root, sizeof g_root);
        lab::fill(c.rng, g_edi, sizeof g_edi);
        lab::fill(c.rng, g_str, sizeof g_str);
        sys.fill(c.rng);
        lab::putp(g_self, 0, g_vt.slot);
        lab::putp(g_root, 0x68, g_edi);
        lab::putp(g_edi, 0, g_vtEdi.slot);
        lab::put32(g_self, 0xA8, c.rng.below(7) == 0 ? c.rng.u32() | 1u : 0u);
        lab::put32(g_self, 4, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)g_str);
        lab::Both(c, sc, c.rng.u32(), [&] { g_ctor = g_dtor = 0; return original(g_self); },
                  [&] { g_ctor = g_dtor = 0; return h2::impl::ZScrollArea_vf206(g_self, nullptr); });
    }
}
