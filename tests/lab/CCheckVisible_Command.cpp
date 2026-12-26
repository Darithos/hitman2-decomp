// Differential test: CCheckVisible_Command (0x0048DC40, __thiscall, command word + argument, RET 8) against the original code. The handler table (record stride 10: random dword,
// id word at +4, handler pointer at +6) lives in its own block; the table pointer is at this+0x72 and the SIGNED count at this+0x76. Driven: count 0, negative counts (INT_MIN, -1,
// random: the table pointer is garbage there and must not be touched), 1, up to 23 records with ids from a small pool (duplicates: the FIRST match wins), a match in the last record,
// no match, high bits of the command argument random (only the low word is compared).
// The handler is a naked __thiscall mock (one stack argument, RET 4) that logs ECX, the entry EAX and the argument and, like a real handler may, sometimes returns WITHOUT writing EAX
// (the entry EAX = index*5 comes back), sometimes writes only AL, sometimes all of EAX: the full EAX of the function is compared, so the reimplementation has to preload EAX = index*5.
#include "lab.h"
#include "../../src/game/CCheckVisible_Command.cpp"

namespace {
uint32_t __cdecl H(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(0x0000C0DEu, self, eaxIn, a1);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M() {                // __thiscall (one argument), RET 4: calls H(ecx, eax, arg) and returns its result in EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0048DC40, 62, CCheckVisible_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0048DC40;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t tbl[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tbl, sizeof tbl);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tbl, sizeof tbl);
        int32_t count;
        switch (c.rng.below(8)) {
            case 0: count = 0; break;
            case 1: { static const int32_t neg[] = {-1, (int32_t)0x80000000, -22, (int32_t)0xFFFF0000}; count = neg[c.rng.below(4)]; break; }
            case 2: count = 1; break;
            case 3: count = 23; break;
            default: count = 1 + (int32_t)c.rng.below(23); break;
        }
        lab::put32(self, 0x76, (uint32_t)count);
        if (count > 0) lab::putp(self, 0x72, tbl);                              // else the table pointer stays random garbage: it must not be read
        for (uint32_t e = 0; e < 23; ++e) {
            const uint16_t id = (uint16_t)c.rng.below(10);
            memcpy(tbl + e * 10 + 4, &id, 2);
            lab::putp(tbl, e * 10 + 6, (const void*)&M);
        }
        uint32_t cmd = (c.rng.u32() & 0xFFFF0000u);
        const uint32_t pick = c.rng.below(5);
        if (count > 0 && pick < 3) {
            const uint32_t j = (pick == 0) ? 0u : (pick == 1) ? (uint32_t)count - 1u : c.rng.below((uint32_t)count);   // first, last or random record
            uint16_t w; memcpy(&w, tbl + j * 10 + 4, 2);
            cmd |= w;
        } else {
            cmd |= (pick == 3) ? (10u + c.rng.below(100)) : (c.rng.u32() & 0xFFFFu);   // no such id (pool ids are 0..9) or any word
        }
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, arg); }, [&] { return h2::impl::CCheckVisible_Command(self, nullptr, cmd, arg); });
    }
}
