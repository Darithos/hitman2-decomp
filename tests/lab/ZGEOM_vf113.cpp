// Differential test: ZGEOM_vf113 (0x0043C550) against the original code. Virtual slot 112 (+0x1C0, args (tmp string, flag)) is a mock that WRITES the whole 0x80-byte temporary string
// (like the real method would) and logs a hash of it. Direct calls mocked (callmock.h):
//  * 0x005B2900 (ZString(), thiscall, no args): writes the WHOLE 0x80-byte local with scripted dwords (R2: the original's frame has exactly that room);
//  * 0x005B2A60 (copy ctor, thiscall, 1 arg = the source string): logs a HASH OF THE SOURCE BYTES (the stack frames differ) and stores it into the destination (the caller's `out` block);
//  * 0x005B28D0 (~ZString): logs the hash, returns a scripted value (NOT the function's EAX: that is `out`).
// The MSVC 6 exception frame of the original is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf113.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
uint32_t hashObj(const void* p, size_t n = 0x80) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const size_t room = static_cast<const uint8_t*>(t->StackBase) - static_cast<const uint8_t*>(p);
    if (room < n) n = room;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    return h;
}
void logObj(const void* p) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(hashObj(p));
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }
uint32_t __fastcall M5B2900(void* self, void*) {
    lab::rec(0x005B2900, nullptr);
    fillObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B2A60(void* self, void*, void* src) {
    lab::rec(0x005B2A60, self);
    logObj(src);
    lab::put32(self, 0, hashObj(src));
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
uint32_t __fastcall M112(void* self, void*, void* str, uint32_t flag) {
    lab::rec(112, self, flag);
    logObj(str);
    fillObj(str, 0x80);                                         // the real method fills the string
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043C550, 151, ZGEOM_vf113) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x0043C550;
    lab::CallMocks cm;
    cm.mock(0x005B2900, (void*)&M5B2900);
    cm.mock(0x005B2A60, (void*)&M5B2A60);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0043C57A, 0x0043C5AF, 0x0043C5C8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vt;
    vt.set(112, (void*)&M112);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t out[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0, vt.slot);
        const uint32_t flag = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out, flag); }, [&] { return h2::impl::ZGEOM_vf113(self, nullptr, out, flag); });
    }
}
