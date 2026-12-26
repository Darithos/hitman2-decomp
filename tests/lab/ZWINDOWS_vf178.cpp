// Differential test: ZWINDOWS_vf178 (0x004BD270) against the original code (only AL of the result is compared), with scripted entry lists; slot 71 sometimes ends the loop early.
#include "lab.h"
#include "../../src/ui/ZWINDOWS_vf178.cpp"

namespace {
uint8_t (*g_E)[0x20] = nullptr;
uint32_t g_n = 0, g_pos = 0;
uint8_t* g_msg = nullptr;
void __fastcall Slot18(void* self, void*, uint32_t*) { lab::rec(18, self); g_pos = 0; }
void* __fastcall Slot21(void* self, void*, uint32_t*) { lab::rec(21, self); return (g_pos < g_n) ? (void*)g_E[g_pos++] : nullptr; }
// slot 71: logs the record's first dword, the constant and the message, and now and then raises the message's byte 0x10 (which ends the loop)
void __fastcall Slot71(void* self, void*, uint32_t a, uint32_t b, void* msg) {
    lab::rec(71, self, a, b, msg);
    if ((lab::ret32() & 3) == 0) static_cast<uint8_t*>(msg)[0x10] = 1;
}
} // namespace

LAB_TEST(0x004BD270, 229, ZWINDOWS_vf178) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BD270;
    lab::MockVT vtThis, vtList;
    vtThis.set(71, (void*)&Slot71);
    vtList.set(18, (void*)&Slot18);
    vtList.set(21, (void*)&Slot21);
    alignas(16) uint8_t self[0xB0], msg[0x20], E[6][0x20];
    g_E = E;
    g_msg = msg;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(msg, sizeof msg);
    sc.add(E, sizeof E);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, msg, sizeof msg);
        lab::fill(c.rng, E, sizeof E);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(self, 0x98, vtList.slot);                        // the embedded collection starts at this+0x98
        lab::put32(msg, 4, 1u << c.rng.below(4));                  // small masks / flag sets, so most of the entries match some of the time
        lab::put32(msg, 8, c.rng.below(3));
        if (c.rng.below(2) == 0) msg[0x10] = 0;
        for (auto& e : E) {
            lab::put32(e, 8, c.rng.below(16));
            lab::put32(e, 0xC, c.rng.below(3));
            if (c.rng.below(2) == 0) e[0x10] = 0;
        }
        g_n = c.rng.below(7);
        auto run = [&](auto&& f) { g_pos = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(self, msg); }); }, [&] { return run([&] { return (uint32_t)h2::impl::ZWINDOWS_vf178(self, nullptr, msg); }); }, 0xFFu);
    }
}
