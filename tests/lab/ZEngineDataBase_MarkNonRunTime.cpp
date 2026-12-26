// Differential test: ZEngineDataBase_MarkNonRunTime (0x0041FD00) against the original code. The tail jump 0x0041FD18 -> 0x00427EE0 (`mov [ecx+0x24],0 ; ret`: never writes EAX) is mocked by a
// naked pass-through that logs ECX and returns its ENTRY EAX unchanged. The original is called through lab::EaxThunk with a random entry EAX (entryEax of ours); the full EAX is
// (entry & 0xFFFFFF00) | al on every path, so the preload thunk of the reimplementation is required.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_MarkNonRunTime.cpp"

namespace {
uint32_t __cdecl H427EE0(void* ecxv) {
    lab::rec(0x00427EE0, ecxv);
    return 0;
}
__declspec(naked) void M427EE0() {          // __thiscall, no stack args, RET: logs ecx, returns EAX exactly as it was at entry
    __asm {
        push eax
        push ecx
        call H427EE0
        add  esp, 4
        pop  eax
        ret
    }
}
} // namespace

LAB_TEST(0x0041FD00, 30, ZEngineDataBase_MarkNonRunTime) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0041FD00);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00427EE0, (void*)&M427EE0);
    cm.sites({0x0041FD18});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(3)) {                                  // flag byte: 0 a third of the time, else a random non-zero value
            case 0: self[0xBAC] = 0; break;
            default: self[0xBAC] = (uint8_t)(c.rng.u32() | 1); break;
        }
        if (c.rng.below(4) == 0) lab::put32(self, 0x4, 0);          // sub-object null a quarter of the time
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_MarkNonRunTime(self, k); });
    }
}
