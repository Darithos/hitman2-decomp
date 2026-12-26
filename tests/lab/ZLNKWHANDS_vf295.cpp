// Differential test: ZLNKWHANDS_vf295 (0x00484630) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object at +0x98 is only passed on).
// Direct calls mocked: 0x0046FDD0 (__thiscall(this+0x293), zero half the time), 0x00424330 (__thiscall(engine, ref), zero half the time: the original only tests it) and 0x0046FD80
// (__thiscall(this+0x293), returns null, a source block, or this+0x2B8 as the real one does). `this` has a mock vtable with slot 34 (1 stack arg = out) is a naked EAX pass-through (sometimes returns its entry EAX unchanged / writes only AL, like the leaky 0x005AEFC0), so the full EAX proves the thunk's preload of ECX/EDX/EAX; the original returns
// (EAX & ~0xFF) | 1). The out pointer is sometimes inside `this` / the source block so the read/write order of the three dword copies is checked (aliasing).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_vf295.cpp"

namespace {
uint32_t __cdecl HV34(void* ecxv, uint32_t eaxIn, uint32_t edxIn, void* out) {
    lab::rec(34, ecxv, out, edxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX (like 0x005AEFC0 with [this+0x24] == 0): EAX = the entry EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void MV34() {                                                 // __thiscall(ecx, 1 stack arg), RET 4: HV34(ecx, eax, edx, out)
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call HV34
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x00484630, 135, ZLNKWHANDS_vf295) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                       // RET 4
    const Fn original = (Fn)0x00484630;
    alignas(16) uint8_t self[0x500];
    alignas(16) uint8_t src[0x40];
    alignas(16) uint8_t outb[0x40];
    lab::g_retPtrs.assign({(void*)src, (void*)nullptr, (void*)(self + 0x2B8), (void*)(src + 4)});
    lab::CallMocks cm;
    cm.mock(0x0046FDD0, (void*)&lab::MockZ<0x0046FDD0>::fn);
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);
    cm.mock(0x0046FD80, (void*)&lab::MockPtr<0x0046FD80>::fn);
    cm.sites({0x0048463C, 0x00484651, 0x00484681});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt;
    selfVt.set(34, (void*)&MV34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sc.add(outb, sizeof outb);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, outb, sizeof outb);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        uint8_t* out = outb;
        switch (c.rng.below(8)) {
            case 0: out = self + 0x3E9 + 4 * c.rng.below(3) - 4; break;      // overlaps the dwords copied on the first path
            case 1: out = src + 4 * c.rng.below(3); break;                       // overlaps the source of the second path (src + 0 .. src + 8)
            case 2: out = self + 0x2B8 + 4 * c.rng.below(3); break;         // overlaps the real second-path source
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::ZLNKWHANDS_vf295(self, nullptr, out); });
    }
    lab::g_retPtrs.clear();
}
