// Differential test: ZScrollbar_vf205 (0x004C01C0) against the original code. EAX is compared in full.
//
//  * 0x0040D7D0 (__thiscall, ecx = handle, plain RET): MockPtr: returns null (EAX = 0, the early exit) or the scratch object.
//  * 0x005BCC70 (__thiscall, one stack arg = the address of the 12-byte stack vector, RET 4): the mock writes THREE scripted floats into the vector (the real one copies 3 dwords from ecx+0x24).
//  * slot 29 of the object: NAKED EAX pass-through. It logs the vector by value (the three floats the original/reimplementation computed: the x87 FILD / FSUBR / FSTP into v[this+0xA4] is checked
//    bit for bit) and sometimes returns its entry EAX unchanged -- in the original that is `lea eax,[esp+8]`, THE ADDRESS OF THE LOCAL VECTOR (a stack address, different in each run: the test
//    replaces it by a tag) --, sometimes only AL changed, sometimes a full random EAX.
// The axis index at +0xA4 is 0, 1 or 2 (the only values that stay inside the original's 12-byte local; the game stores 0 / 1).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollbar_vf205.cpp"

namespace {
uint32_t g_vSeen = 0;                                                // address of the vector in this run (a stack address)
int g_vKind = -1;                                                    // what the slot-29 mock did: 0 = returned EAX unchanged, 1 = wrote only AL, 2 = wrote a full EAX
uint32_t tag(uint32_t r) {
    if (g_vSeen == 0) return r;
    if (g_vKind == 0 && r == g_vSeen) return 0xB0F0B0F0u;            // the caller's EAX (= &v) came back unchanged
    if (g_vKind == 1 && (r & 0xFFFFFF00u) == (g_vSeen & 0xFFFFFF00u)) return 0xB0F0B000u | (r & 0xFFu);          // &v with only AL replaced
    return r;
}
uint32_t __cdecl H29(void* self, uint32_t eaxIn, const uint32_t* a) {
    const uint32_t* v = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(a[0]));
    g_vSeen = a[0];
    lab::rec(29, self, v[0], v[1], v[2]);
    const uint32_t r = lab::ret32();
    g_vKind = static_cast<int>(r % 3);
    switch (g_vKind) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M29() {              // __thiscall, ONE stack argument (RET 4); calls H29(ecx, eax, &args) and returns its result in EAX
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H29
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall M5BCC70(void* self, void*, uint32_t* dst) {
    lab::rec(0x005BCC70, self);
    for (int k = 0; k < 3; ++k) dst[k] = (lab::ret32() & 3) ? lab::specialF32(lab::g_env.ret) : lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C01C0, 77, ZScrollbar_vf205) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C01C0;
    lab::MockVT vtO;
    vtO.set(29, (void*)&M29);
    lab::CallMocks cm;
    cm.mock(0x0040D7D0, (void*)&lab::MockPtr<0x0040D7D0>::fn);
    cm.mock(0x005BCC70, (void*)&M5BCC70);
    cm.sites({0x004C01CD, 0x004C01E0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0], obj[0x40];
    lab::g_retPtrs = {nullptr, obj, obj};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vtO.slot);
        lab::put32(self, 0xA4, c.rng.below(3));
        lab::put32(self, 0xBC, (c.rng.below(3) == 0) ? lab::specialF32(c.rng) : lab::specialF32q(c.rng));
        const uint32_t m = c.rng.below(4);
        lab::put32(self, 0xC4, (m == 0) ? c.rng.u32() : (m == 1) ? 0u : c.rng.below(100000));
        lab::Both(c, sc, c.rng.u32(), [&] { g_vSeen = 0; g_vKind = -1; return tag(original(self)); },
                  [&] { g_vSeen = 0; g_vKind = -1; return tag(h2::impl::ZScrollbar_vf205(self, nullptr)); });
    }
    lab::g_retPtrs.clear();
}
