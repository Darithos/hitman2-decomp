// Differential test: ZTreeGroup_vf219 (0x005C9000) against the original code.
// The tree is one 4 KB block: dword 0 = offset of the element array, header at +0x14 (word 0 = count<<3 | junk, word 2 = number of nodes, word 4 = first element),
// then 6-byte nodes after the header. fn (a __thiscall function taking no stack arguments) is a naked EAX pass-through mock that logs `this` and, like a real fn that
// returns early or writes only AL, sometimes hands back the EAX it was entered with (count on the first call, the previous result later): the full EAX and the stored
// elements are compared, which is only right when the reimplementation preloads EAX the way the original has it at `call [esp+0x14]` (thunk ZTreeGroup_vf219_CallEax0).
// The visitor 0x005C8540 (__thiscall, one stack argument = the address of the caller's 12-byte frame area {hdr, data, fn}) is a mock that logs `this` and the three
// dwords the argument points at, and then OVERWRITES all three (the real callee only reads them): an undersized or misplaced context buffer would corrupt something
// or log different values. EAX is compared in full (0 / last fn result / 0x8000).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf219.cpp"

namespace {
// fn: __thiscall, no stack arguments, naked EAX pass-through. The real fn can return WITHOUT writing EAX (a bare `ret`, or `mov al,x`), which hands back the EAX it was entered
// with; in the original that is `count` on the first call (the `and eax,0xfff` result) and the previous fn result on every later one, and the stored element then shows it.
// About a third of the calls return the entry EAX unchanged, a third write only AL (upper bytes of the entry EAX survive), the rest write a full random EAX.
uint32_t __cdecl HFn(uint32_t tag, void* self, uint32_t eaxIn, uint32_t mask) {
    lab::rec(tag, self);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32() & mask;                                   // full EAX written
    }
}
__declspec(naked) void FnMock() {           // full random EAX (when written)
    __asm {
        push 0xFFFFFFFF
        push eax
        push ecx
        push 0xF00DF00D
        call HFn
        add  esp, 16
        ret
    }
}
// Same, but the upper 16 bits of a written result are 0..7: used when the element array overlaps the header (fn results are stored into it), where the dword that
// replaces header words 0 and 2 would otherwise make the node count up to 65535 and send the node walk far outside the test block. (The pass-through results are
// built from `count` (<= 0xFFF) and earlier results of this mock, so they stay in range too.)
__declspec(naked) void FnMockSmall() {
    __asm {
        push 0x0007FFFF
        push eax
        push ecx
        push 0xF00DF00E
        call HFn
        add  esp, 16
        ret
    }
}
uint32_t __fastcall VisitMock(void* self, void*, uint32_t* ctx) {    // 0x005C8540: this = node, [ctx] = {hdr, data, fn}
    lab::rec(0x005C8540, self, ctx[0], ctx[1], ctx[2]);
    ctx[0] = lab::ret32();                                           // scribble the whole 12-byte region (the real callee only reads it)
    ctx[1] = lab::ret32();
    ctx[2] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005C9000, 149, ZTreeGroup_vf219) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005C9000;
    lab::CallMocks cm;
    cm.mock(0x005C8540, (void*)&VisitMock);
    cm.sites({0x005C9077});                                          // the `call 0x005c8540` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], tree[0x1000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tree, sizeof tree);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tree, sizeof tree);
        lab::putp(self, 0x14, tree);
        // element array offset (a multiple of 4): half of the cases far from the header, half overlapping the header / the nodes (fn results then overwrite them)
        const bool overlap = c.rng.below(2) != 0;
        const uint32_t idx = c.rng.below(21);
        // overlapping cases: random offset, or (a third of them) exactly the element that covers header words 0 and 2 (fn's result replaces the node count)
        const bool onHdr = overlap && idx <= 1 && c.rng.below(3) == 0;
        const uint32_t d = onHdr ? 0x14u - 16u * idx : overlap ? 4u * c.rng.below(0x24) : 0x100u + 4u * c.rng.below(0x80);
        const uint32_t fn = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(overlap ? &FnMockSmall : &FnMock));
        lab::put32(tree, 0, d);
        const uint32_t kc = c.rng.below(6);
        const uint32_t count = (kc == 0) ? 0u : (kc == 5 ? 1u : 1u + c.rng.below(12));
        const uint32_t kn = c.rng.below(6);
        const uint32_t n = (kn == 0) ? 0u : 1u + c.rng.below(6);
        uint16_t w0 = static_cast<uint16_t>((count << 3) | c.rng.below(8) | (c.rng.below(2) << 15));      // bits 0..2 and bit 15 are ignored
        memcpy(tree + 0x14, &w0, 2);
        const uint16_t w2 = static_cast<uint16_t>(n), w4 = static_cast<uint16_t>(idx);
        memcpy(tree + 0x16, &w2, 2);
        memcpy(tree + 0x18, &w4, 2);
        // node flags (bit 15 of each node's first word): loop ends at the first node with the flag
        const uint32_t kf = c.rng.below(3);
        if (kf != 2) {
            const uint32_t stop = (kf == 0) ? 0u : c.rng.below(5);
            for (uint32_t k = 0; k <= stop; ++k) {
                uint8_t* nd = tree + 0x14 + 6 * n + 6 * k;
                if (k < stop) nd[1] &= 0x7F; else nd[1] |= 0x80;
            }
        }
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self, fn); }, [&] { return h2::impl::ZTreeGroup_vf219(self, nullptr, fn); });
    }
}
