// Differential test: ZPianoWirePart_ctor (0x00504EC0) against the original code. Lab v2 + global fixture (g_pSysInterface 0x006A8C64, tests/lab/sysif.h). Direct calls mocked (callmock.h):
//  * 0x00455100 (ZSTDOBJ_ctor, thiscall, 3 stack args): fills the first 0x40 bytes of the object with scripted bytes, so every store of ours must overwrite them;
//  * 0x004206E0 (thiscall on the engine object, 4 stack args, RET 16): logs ECX and the four arguments (the addresses of the globals 0x0068DA28 / 0x0068DA10 / 0x0068D954 are passed as
//    plain pointers) and returns a random full EAX (only AX is stored). On each call it also SWAPS the field sysif+0x98 between the engine block and a second block, so the original's
//    re-read of the global and of the field (`mov ecx,[0x6A8C64]; mov ecx,[ecx+0x98]` before the second call) is visible in the logged ECX of the second call. The re-read of the GLOBAL
//    itself cannot be made visible (a mock may not rewrite a declared global), only the field re-read can.
// EAX = this. The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZPianoWirePart_ctor.cpp"

namespace {
lab::SysIf* g_sys = nullptr;
uint8_t* g_alt = nullptr;
uint32_t __fastcall M455100(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00455100, self, a1, a2, a3);
    memset(self, static_cast<int>((lab::ret32() & 0x7F) | 0x80), 0x40);
    return lab::ret32();
}
uint32_t __fastcall M4206E0(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x004206E0, self, a, b, c, d);
    lab::putp(g_sys->blk, 0x98, self == static_cast<void*>(g_sys->engine) ? static_cast<void*>(g_alt) : static_cast<void*>(g_sys->engine));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00504EC0, 171, ZPianoWirePart_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00504EC0;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&M455100);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x00504EEE, 0x00504F28, 0x00504F4E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t alt[0x100];
    lab::SysIf sys;
    g_sys = &sys;
    g_alt = alt;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(alt, sizeof alt);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alt, sizeof alt);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZPianoWirePart_ctor(self, nullptr, a1, a2, a3); });
    }
}
