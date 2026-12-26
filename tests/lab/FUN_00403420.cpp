// Differential test: FUN_00403420 (0x00403420, __thiscall without stack argument, plain RET) against the original code. The lab maps the exe with unresolved imports, so the test patches the two IAT
// slots (0x0063B00C RegOpenKeyExA, 0x0063B008 RegQueryValueExA) with logging __stdcall mocks and restores them (the real registry is never touched): RegOpenKeyExA logs its 5 arguments except the
// out-handle pointer (a stack address; the handle it writes is logged as arg 1 of the next call), returns 0 about 3/4 of the time (drives all four depths); RegQueryValueExA logs hkey / name / reserved
// and the *type / *cb the caller set, then overwrites the buffer with a NUL-terminated scripted string and *cb. 0x005B2980 (__thiscall RET 4, mocked at site 0x004034D4) logs ECX and the string it is
// given (up to the NUL, at most 1024 bytes). The default string at the global 0x00680D4C is randomised (declared 0x40 bytes with a NUL forced inside). EAX = this.
// LIMIT: the real registry API and the real string-assign callee are not run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00403420.cpp"

namespace {
uint32_t __stdcall k3420_Open(uint32_t hk, uint32_t name, uint32_t reserved, uint32_t sam, uint32_t* phk) {
    lab::rec(0x0063B00Cu, nullptr, hk, name, reserved, sam);
    *phk = lab::ret32();
    const uint32_t v = lab::ret32();
    return (v & 3) == 0 ? (v | 1u) : 0u;
}
uint32_t __stdcall k3420_Query(uint32_t hk, uint32_t name, uint32_t reserved, uint32_t* ptype, uint8_t* buf, uint32_t* pcb) {
    lab::rec(0x0063B008u, nullptr, hk, name, reserved, *ptype, *pcb);
    const uint32_t k = lab::ret32() % 1024u;
    for (uint32_t i = 0; i < k; ++i) buf[i] = (uint8_t)(1u + lab::ret32() % 255u);
    buf[k] = 0;
    *pcb = k + 1;
    *ptype = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall k3420_Assign(void* self, void*, uint32_t str) {
    lab::rec(0x005B2980, self);
    const uint8_t* s = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(str));
    for (unsigned i = 0; i < 1024; ++i) { lab::g_env.log.push_back(s[i]); if (s[i] == 0) break; }
    return lab::ret32();
}
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x00403420, 196, FUN_00403420) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x00403420;
    IatPatch p1(0x0063B00C, (void*)&k3420_Open);
    IatPatch p2(0x0063B008, (void*)&k3420_Query);
    lab::CallMocks cm;
    cm.mock(0x005B2980, (void*)&k3420_Assign);
    cm.sites({0x004034D4});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x00680D4C, 0x40);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint8_t>(0x00680D4C + c.rng.below(0x40), 0);               // the default string ends somewhere inside the declared bytes
        if (c.rng.below(8) == 0) sc.setG<uint8_t>(0x00680D4C, 0);          // the empty string
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr); }, [&] { return h2::impl::FUN_00403420(self, nullptr); });
    }
}
