// Differential test: FUN_005fb160 (0x005FB160, RET 4). Callees mocked at their sites: 0x005FAF00 (__thiscall, one stack argument = the name, RET 4; it is NOT allowed to be skipped: the log
// shows ECX and the argument) and 0x005A1C68 (__cdecl, two arguments: this+0x182 and the ADDRESS 0x00683520, passed by address and never read: nothing to declare; the mock logs both
// pointers). EAX = the second callee's result, stored at +0x28E as well; both compared (full EAX and post-state).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005fb160.cpp"

namespace {
uint32_t __cdecl MOpen(void* name, void* mode) {
    lab::rec(0x005A1C68, nullptr, name, mode);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005FB160, 43, FUN_005fb160) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005FB160;
    lab::CallMocks cm;
    cm.mock(0x005FAF00, (void*)&lab::MockU32<0x005FAF00, const char*>::fn);   // __thiscall, RET 4
    cm.mock(0x005A1C68, (void*)&MOpen);                                       // __cdecl, two arguments
    cm.sites({0x005FB168, 0x005FB179});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const char* name = reinterpret_cast<const char*>(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::FUN_005fb160(self, nullptr, name); });
    }
}
