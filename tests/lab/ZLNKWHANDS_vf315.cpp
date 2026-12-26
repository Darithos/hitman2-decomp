// Differential test: ZLNKWHANDS_vf315 (0x004810E0) against the original code, with mock vtables for this and the object vf308 returns. The full EAX is compared:
//   vf308 returns null -> EAX = 0;   else EAX = the result of r.vf171(a, 0).
// The real vf171 implementations can return without writing all of EAX (byte writes), and the original enters vf171 with EAX = r (the pointer vf308 returned). The mock of
// slot 171 is a naked pass-through that sees the entry EAX: in about half of the cases it returns (entry EAX & 0xFFFFFF00) | AL, else a full random EAX. Only a reimplementation
// that enters vf171 with EAX = r (naked thunk) gets the upper 24 bits right.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf315.cpp"

namespace {
uint32_t __cdecl H171(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b) {
    lab::rec(171, ecxv, a, b);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);          // only AL written: the upper 24 bits are the entry EAX
    return lab::ret32();
}
__declspec(naked) void M171() {                                                // __thiscall, two stack arguments, RET 8: H171(eax, ecx, a, b)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call H171
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x004810E0, 32, ZLNKWHANDS_vf315) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // EAX: 0 when vf308 returns null, else the result of r.vf171(a, 0)
    const Fn original = (Fn)0x004810E0;
    lab::MockVT vtThis, vtObj;
    vtThis.set(308, (void*)&lab::MockPtr<308>::fn);
    vtObj.set(171, (void*)&M171);
    alignas(16) uint8_t self[0x40], obj[0x40], obj2[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(obj2, sizeof obj2);
    lab::g_retPtrs = {nullptr, obj, obj2};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, obj2, sizeof obj2);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        lab::putp(obj2, 0, vtObj.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZLNKWHANDS_vf315(self, nullptr, a); });
    }
}
