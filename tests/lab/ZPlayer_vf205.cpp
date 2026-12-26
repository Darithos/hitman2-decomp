// Differential test: ZPlayer_vf205 (0x0045C390) against the original code. Lab v2: the direct call 0x00483EE0 (__thiscall, no stack args) is mocked; the array entries are objects whose
// vtable slot 8 is a NAKED mock (no stack args) that logs the object and then either returns a scripted EAX or writes NO EAX at all -- the original then returns the EAX it had at the
// call (`mov eax,[ecx]` = the object's vtable pointer), which the reimplementation must reproduce. Both mocks also rewrite the count and the entries behind the loop cursor:
// the count must NOT be re-read, the entries must be read right before each call. The full EAX is compared (count 0 -> 0, no call made -> the count, else the last slot-8 result).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_vf205.cpp"

namespace {
uint8_t* g_self = nullptr;                                                    // the block both sides work on
uint8_t* g_objs[4] = {};                                                      // the objects the entries can point at
uint32_t g_eaxIn = 0;                                                         // EAX at the entry of the slot-8 mock

void Shuffle(uint32_t k) {                                                    // rewrite the count and/or one entry (never beyond 12 entries / the 0xA40 block)
    if (k & 1) lab::put32(g_self, 0x9B5, lab::ret32() % 13u);
    if (k & 2) {
        const uint32_t idx = 1 + lab::ret32() % 14u;
        const uint32_t w = lab::ret32() % 5u;
        lab::put32(g_self, 0x9B5 + 4 * idx, w == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_objs[w - 1])));
    }
}
uint32_t __cdecl Slot8Body(void* obj) {
    lab::rec(8, obj);
    const uint32_t k = lab::ret32();
    Shuffle(k >> 4);
    if (k & 1) return g_eaxIn;                                                // writes nothing to EAX: the caller's EAX comes back
    return lab::ret32();
}
__declspec(naked) void Slot8() {                                              // __thiscall, no stack args, RET 0; ECX = object
    __asm {
        mov  g_eaxIn, eax
        push ecx
        call Slot8Body
        add  esp, 4
        ret
    }
}
uint32_t __fastcall M483EE0(void* self, void*) {
    lab::rec(0x00483EE0, self);
    Shuffle(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0045C390, 52, ZPlayer_vf205) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045C390;
    lab::MockVT vt;
    vt.set(8, (void*)&Slot8);
    lab::CallMocks cm;
    cm.mock(0x00483EE0, (void*)&M483EE0);
    cm.sites({0x0045C393});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA40];
    alignas(16) uint8_t objs[4][0x20];
    g_self = self;
    for (int k = 0; k < 4; ++k) g_objs[k] = objs[k];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& o : objs) sc.add(o, sizeof o);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& o : objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        const uint32_t n = (c.rng.below(8) == 0) ? 0u : 1u + c.rng.below(12);   // entry count: 0 .. 12
        lab::put32(self, 0x9B5, n);
        for (uint32_t e = 1; e <= 14; ++e) {                                    // entry e sits at 0x9B5 + 4*e: null about one time in five
            const uint32_t w = c.rng.below(5);
            lab::put32(self, 0x9B5 + 4 * e, w == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(objs[w - 1])));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPlayer_vf205(self, nullptr); });
    }
}
