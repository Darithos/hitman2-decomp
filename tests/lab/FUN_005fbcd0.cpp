// Differential test: FUN_005fbcd0 (0x005FBCD0) against the original code, a TRUE REGISTER CONVENTION function: __fastcall(ECX = COM object, EDX = property id), plain RET.
// The object's slot 5 (QuerySupport-like, __stdcall, FOUR stack arguments, RET 0x10; ECX = this is left over and logged) is a __fastcall mock that logs ECX, the four arguments and the
// value of the out dword BEFORE the call (the original zeroes it), writes the whole out dword (the original's frame has exactly that much room: `push ecx`) and returns a scripted
// HRESULT (negative about half of the time). The support bits are driven through every value of (bits & 3).
#include "lab.h"
#include "../../src/engine/FUN_005fbcd0.cpp"

namespace {
uint32_t __fastcall M5(void* ecx, void* /*edx*/, void* obj, const void* guid, uint32_t id, uint32_t* out) {
    lab::rec(5, ecx, obj, guid, id, *out);
    const uint32_t r = lab::ret32();
    switch ((r >> 8) & 3) {
        case 0: *out = r; break;                                    // random dword
        case 1: *out = (r & ~3u) | 3u; break;                       // both bits
        case 2: *out = (r & ~3u) | (1u + ((r >> 12) & 1u)); break;  // exactly one bit
        default: *out = r & ~3u; break;                             // neither
    }
    if ((r >> 20) & 1) *out ^= (r & 0xFFFFFF00u);                   // vary the upper bytes too (only the low byte is read)
    const uint32_t hr = lab::ret32();
    return (hr & 1) ? (hr | 0x80000000u) : (hr & 0x7FFFFFFFu);
}
} // namespace

LAB_TEST(0x005FBCD0, 51, FUN_005fbcd0) {
    typedef uint32_t(__fastcall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005FBCD0;
    lab::MockVT vt;
    vt.set(5, (void*)&M5);
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        const uint32_t id = (i % 5 == 0) ? 1u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, id); }, [&] { return h2::impl::FUN_005fbcd0(obj, id); });
    }
}
