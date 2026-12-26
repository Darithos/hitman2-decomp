// Differential test: FUN_0049d640 (0x0049D640) against the original code. __thiscall with one stack argument (a1 = a string pointer, RET 4). The string a1 is copied byte by byte (terminator
// included) to this+0x82, the signed dword this+0x7E is clamped to >= 0 (random dwords: negative half the time, 0 and INT_MIN/-1/1 boundaries driven), then virtual slot 11 (+0x2C, no stack
// argument) is called on this (mocked: logs this). EAX = 0 is compared in full. Source strings: random short strings in a separate block, empty strings, and strings that overlap the destination
// (src inside this+0x82.. before and after the destination), where the byte-wise copy order matters.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0049d640.cpp"

LAB_TEST(0x0049D640, 51, FUN_0049d640) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x0049D640;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t strs[0x100];
    lab::MockVT vt;
    vt.set(11, (void*)&lab::MockU32<11>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strs, sizeof strs);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strs, sizeof strs);
        lab::putp(self, 0, vt.slot);
        switch (c.rng.below(8)) {
            case 0: lab::put32(self, 0x7E, 0u); break;
            case 1: lab::put32(self, 0x7E, 0x80000000u); break;
            case 2: lab::put32(self, 0x7E, 0xFFFFFFFFu); break;
            case 3: lab::put32(self, 0x7E, 1u); break;
            default: break;
        }
        const char* src = nullptr;
        const uint32_t kind = c.rng.below(6);
        if (kind <= 2) {                                         // a string in the separate block: NUL after a random length
            const uint32_t off = c.rng.below(0x40), len = c.rng.below(0x60);
            for (uint32_t j = 0; j < len; ++j) if (strs[off + j] == 0) strs[off + j] = 'a';
            strs[off + len] = 0;
            src = reinterpret_cast<const char*>(strs + off);
        } else if (kind == 3) {                                  // empty string
            const uint32_t off = c.rng.below(0x80);
            strs[off] = 0;
            src = reinterpret_cast<const char*>(strs + off);
        } else if (kind == 4) {                                  // source just BEFORE the destination (dst = src + k), a NUL inside its first k bytes: the forward copy reads bytes it has not written yet
            const uint32_t k = 1 + c.rng.below(8), s = 0x82 - k, p = c.rng.below(k);
            for (uint32_t j = 0; j < k; ++j) if (self[s + j] == 0) self[s + j] = 'q';
            self[s + p] = 0;
            src = reinterpret_cast<const char*>(self + s);
        } else {                                                 // source just AFTER the destination (dst < src): the copy overwrites the bytes it has already read
            const uint32_t s = 0x82 + 1 + c.rng.below(8), len = 0x10 + c.rng.below(0x20);
            for (uint32_t j = 0; j < len; ++j) if (self[s + j] == 0) self[s + j] = 'r';
            self[s + len] = 0;
            src = reinterpret_cast<const char*>(self + s);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); },
                                      [&] { return h2::impl::FUN_0049d640(self, nullptr, src); });
    }
}
