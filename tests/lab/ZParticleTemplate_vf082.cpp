// Differential test: ZParticleTemplate_vf082 (0x00446600) against the original code. Direct calls mocked (callmock.h):
//  * 0x00455290 (thiscall, no args): result dead; logs ECX (this);
//  * 0x005B2980 (ZString constructor, thiscall, 1 arg = the name pointer): writes the WHOLE 0x80-byte string local with scripted dwords (R2: the frame of the original has that room);
//  * 0x00445E90 (lookup, thiscall on the local string, no args) and 0x005B28D0 (destructor): log a HASH OF THE STRING'S BYTES instead of its (stack) address, so passing the wrong object
//    shows up; both return a scripted full EAX (the lookup result is stored at +0x40, the destructor result is the function's EAX on that path: both are compared in full).
// The name pointer at +0x48 points at a test block whose first byte is zero / non-zero; +0x40 is zero about half of the time and +0x48 is zero sometimes, so all four paths run.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleTemplate_vf082.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
// log a pointer: a stack address is replaced by a marker and a hash of the object's bytes (the frames of the original and of ours differ)
void logObj(const void* p, size_t n = 0x80) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const size_t room = static_cast<const uint8_t*>(t->StackBase) - static_cast<const uint8_t*>(p);
    if (room < n) n = room;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }
uint32_t __fastcall M5B2980(void* self, void*, uint32_t arg) {
    lab::rec(0x005B2980, nullptr, arg);
    fillObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M445E90(void* self, void*) {
    lab::rec(0x00445E90, nullptr);
    logObj(self);
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00446600, 129, ZParticleTemplate_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00446600;
    lab::CallMocks cm;
    cm.mock(0x00455290, (void*)&lab::MockU32<0x00455290>::fn);
    cm.mock(0x005B2980, (void*)&M5B2980);
    cm.mock(0x00445E90, (void*)&M445E90);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0044661E, 0x0044663B, 0x0044664F, 0x00446666});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x60];                           // the template (a second block is a guard)
    alignas(16) uint8_t name[16];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(name, sizeof name);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, name, sizeof name);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t k = c.rng.u32();
        if (k & 1) lab::put32(self, 0x40, 0);                        // not cached yet: resolve
        if ((k & 6) == 0) lab::put32(self, 0x48, 0);                 // no name
        else lab::putp(self, 0x48, name);
        if (k & 8) name[0] = 0;                                      // empty name
        else if (name[0] == 0) name[0] = 'a';
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZParticleTemplate_vf082(self, nullptr); });
    }
}
