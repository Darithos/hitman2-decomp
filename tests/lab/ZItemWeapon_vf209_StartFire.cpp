// Differential test: ZItemWeapon_vf209_StartFire (0x00477E50) against the original code. Globals: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object, whose +0x1C4B is the
// scene COM: the real 0x00422270 (`lea eax,[ecx+0x1C4B]`) runs and the COM object has a mock vtable with slot 34 = 0x88). Mocked: the direct RegisterZMsg 0x004206E0 (RET 0x10, 4 args) and
//   this:       slot 203 (0x32C, returns the object o1: oA, whose address ends in 0x00, or oB, ending in 0x80), slot 180 (0x2D0: the FIRST call returns 0 in some scenarios, later calls
//               the object o2), slot 71 (0x11C, RET 0xC, 3 args: logs the value behind the third argument, the "allowed" byte of the original's frame, and may overwrite it),
//               slot 204 (0x330, no args: AL zero / non-zero, random upper bits);
//   o1:         slot 195 (0x30C): a NAKED mock that, like the leaky real targets, sometimes returns EAX untouched (EAX = the object pointer: the reimplementation must preload ECX = EAX = o1
//               and EDX = its vtable pointer; with oA the pass-through gives AL = 0, with oB AL != 0) and otherwise AL zero / non-zero with random upper bits;
//   o2:         slot 115 (0x1CC, 1 arg) and slot 257 (0x404: 1, 0, 2, 0x101 (low byte 1 but not 1), 0x80000001, random);
//   the COM:    slot 34 (logs the out-parameter's initial value, which must be 0, and writes a random one).
// The scenario is scripted per case by the test, so the test KNOWS the path. On the four early exits (`mov al,1` after vf195 with its EAX bits, r2 == 0, vf257 == 1) the FULL EAX is
// compared. On the last path the original returns (vf204 result with AL replaced) AND a dword at its frame whose upper three bytes it never writes (stack garbage): only AL is
// defined there, so that path is compared with the mask 0xFF (AL = (vf204 AL != 0) ? byte : 0, with the byte possibly overwritten through the pointer given to slot 71).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemWeapon_vf209_StartFire.cpp"

namespace {
struct Scn {
    int kind30c = 0;            // 0: AL=0 pass-through (needs oA), 1: AL=0 random upper, 2: AL!=0 random upper, 3: AL!=0 pass-through (needs oB)
    bool first0 = false;        // the first slot-180 call returns 0
    bool s115 = false;          // slot 115 returns AL != 0
    uint32_t s257 = 1;
    bool al204 = false;         // slot 204 returns AL != 0
    int byteWrite = -1;         // slot 71 stores this into its third argument's byte (-1: leaves it)
    int cnt180 = 0;
    void* o1 = nullptr;
    void* o2 = nullptr;
} g_s;

uint32_t __fastcall M203(void* self, void*) { lab::rec(203, self); return (uint32_t)(uintptr_t)g_s.o1; }
uint32_t __fastcall M180(void* self, void*) {
    lab::rec(180, self);
    const int i = g_s.cnt180++;
    return (i == 0 && g_s.first0) ? 0u : (uint32_t)(uintptr_t)g_s.o2;
}
uint32_t __fastcall M115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    return (lab::ret32() & 0xFFFFFF00u) | (g_s.s115 ? ((lab::ret32() & 0xFEu) | 1u) : 0u);
}
uint32_t __fastcall M257(void* self, void*) {
    lab::rec(257, self);
    return g_s.s257;
}
uint32_t __fastcall M204(void* self, void*) {
    lab::rec(204, self);
    return (lab::ret32() & 0xFFFFFF00u) | (g_s.al204 ? ((lab::ret32() & 0xFEu) | 1u) : 0u);
}
uint32_t __fastcall M71(void* self, void*, uint32_t a, uint32_t b, uint8_t* p) {
    lab::rec(71, self, a, b, *p);
    if (g_s.byteWrite >= 0) *p = (uint8_t)g_s.byteWrite;
    return lab::ret32();
}
uint32_t __fastcall M88(void* self, void*, uint32_t a1, uint32_t* out) {            // COM slot 34 (RET 8): (name, &out)
    lab::rec(34, self, a1, *out);                                                    // *out must still be 0 here
    *out = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M4206E0(void* self, void*, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(0x4206E0, self, a, b, c2, d);
    return lab::ret32();
}
uint32_t __cdecl H195(void* ecxv, uint32_t eaxIn, void* edxv) {
    lab::rec(195, ecxv);
    lab::rec(0x1195, edxv, (void*)(uintptr_t)lab::get32(ecxv, 0));                   // EDX at the call = the vtable pointer
    switch (g_s.kind30c) {
        case 0: case 3: return eaxIn;
        case 1: return lab::ret32() & 0xFFFFFF00u;
        default: return (lab::ret32() & 0xFFFFFF00u) | ((lab::ret32() & 0xFEu) | 1u);
    }
}
__declspec(naked) void M195() {                                                      // __thiscall, no stack args, RET 0: H195(ecx, eax, edx)
    __asm {
        push edx
        push eax
        push ecx
        call H195
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x00477E50, 247, ZItemWeapon_vf209_StartFire) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00477E50;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x00477F1A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtO1, vtO2, comVT;
    vtSelf.set(203, (void*)&M203);
    vtSelf.set(180, (void*)&M180);
    vtSelf.set(71, (void*)&M71);
    vtSelf.set(204, (void*)&M204);
    vtO1.set(195, (void*)&M195);
    vtO2.set(115, (void*)&M115);
    vtO2.set(257, (void*)&M257);
    comVT.set(34, (void*)&M88);
    alignas(16) uint8_t self[0x100];
    static alignas(256) uint8_t big[0x200];                                                  // oA = big (address ends in 0x00), oB = big + 0x80
    alignas(16) uint8_t o2[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(big, sizeof big);
    sc.add(o2, sizeof o2);
    sys.declare(sc);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, big, sizeof big);
        lab::fill(c.rng, o2, sizeof o2);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(big, 0, vtO1.slot);
        lab::putp(big, 0x80, vtO1.slot);
        lab::putp(o2, 0, vtO2.slot);
        lab::putp(sys.engine, 0x1C4B, comVT.slot);                                   // the scene COM object (engine + 0x1C4B): its dword 0 is the mock vtable
        g_s.kind30c = (int)c.rng.below(4);
        g_s.o1 = g_s.kind30c == 0 ? (void*)big : g_s.kind30c == 3 ? (void*)(big + 0x80) : (c.rng.coin() ? (void*)big : (void*)(big + 0x80));
        g_s.o2 = o2;
        g_s.first0 = c.rng.below(3) == 0;
        g_s.s115 = c.rng.coin();
        static const uint32_t k257[] = {1u, 1u, 0u, 2u, 0x101u, 0x80000001u, 0xFFFFFFFFu};
        g_s.s257 = c.rng.below(8) == 7 ? c.rng.u32() : k257[c.rng.below(7)];
        g_s.al204 = c.rng.coin();
        const uint32_t bw = c.rng.below(5);
        g_s.byteWrite = bw == 0 ? 0 : bw == 1 ? 1 : bw == 2 ? 0x80 : bw == 3 ? (int)(c.rng.u32() & 0xFF) : -1;
        const bool vf195AlNonZero = g_s.kind30c >= 2;
        const bool finalPath = vf195AlNonZero && !g_s.first0 && !(g_s.s115 && g_s.s257 == 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { g_s.cnt180 = 0; return original(self); }, [&] { g_s.cnt180 = 0; return h2::impl::ZItemWeapon_vf209_StartFire(self, nullptr); },
                  finalPath ? 0xFFu : 0xFFFFFFFFu);
    }
}
