// Differential test: ZTemplate_vf111 (0x00442280) against the original code. The direct call 0x0043F960 (thiscall on `this` = the untouched ECX at entry, 1 stack arg;
// it is a `mov [esp+4],eax; jmp 0x43C870` thunk, so RET 4) is mocked (callmock.h); the argument object's virtual slot 115 is a vtable mock whose result is EAX of the function.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZTemplate_vf111.cpp"

static lab::MockVT* g_vtB = nullptr;

// Base-class part: the mock swaps the argument object's vtable pointer half of the time; the original loads it only after the call returned.
static uint32_t __fastcall M0043F960(void* self, void*, void* obj) {
    lab::rec(0x0043F960, self, obj);
    if (lab::ret32() & 1) lab::putp(obj, 0, g_vtB->slot);
    return lab::ret32();
}

LAB_TEST(0x00442280, 30, ZTemplate_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00442280;
    lab::MockVT vtA, vtB;
    g_vtB = &vtB;
    vtA.set(115, (void*)&lab::MockU32<115, uint32_t>::fn);                       // obj.vf115(0x1000E9): 1 stack arg
    vtB.set(115, (void*)&lab::MockU32<0x173, uint32_t>::fn);                     // the other vtable logs a different slot id
    lab::CallMocks cm;
    cm.mock(0x0043F960, (void*)&M0043F960);
    cm.sites({0x00442286});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); },
                  [&] { return h2::impl::ZTemplate_vf111(self, nullptr, obj); });
    }
}
