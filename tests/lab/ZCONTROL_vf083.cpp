// Differential test: ZCONTROL_vf083 (0x004BF300) against the original code. Lab v2: every direct callee and every virtual slot is mocked.
//   0x0043E670  __thiscall(this)       base update: logs this->0x54 as it is at the call, then REWRITES this->0x54 (null / a node / garbage), so the node
//                                      pointer must be read after the call
//   0x004347F0  __thiscall(node)       full EAX tested: 0 for non-nodes (null/garbage), else zero or non-zero (also non-zero with AL == 0)
//   0x005BDB40  __thiscall(node, 0x20002C), RET 4: only AL is tested (AL == 0 with junk upper bits happens)
//   0x005BB070  __thiscall(node)       returns the next node (a node pointer or null)
//   vtable slots 48 (arg), 175, 176 (no args) rewrite this->0x6C / 0x70 (so the later byte tests and the 0x70 read must come after them); slot 180 (arg)
//   returns the scripted EAX of the whole function and logs this->0x70 at the call (must already be 0).
// Nodes are 0x60 bytes with a pointer at +0x54 to a sub-block whose dword at +0x24 is OR-ed into this->0x74 (once the sub-block is the control itself).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZCONTROL_vf083.cpp"

namespace {
const int kNodes = 5;
uint8_t g_nodes[kNodes][0x60];
uint8_t g_subs[4][0x30];

bool isNode(const void* p) {
    for (int i = 0; i < kNodes; ++i) if (p == g_nodes[i]) return true;
    return false;
}
uint32_t __fastcall M43E670(void* self, void*) {
    lab::rec(0x0043E670, self);
    lab::g_env.log.push_back(lab::get32(self, 0x54));
    const uint32_t r = lab::ret32();
    switch (r % 8) {
        case 0: lab::putp(self, 0x54, nullptr); break;
        case 1: lab::put32(self, 0x54, lab::ret32()); break;                       // garbage: 0x004347F0 says "not a node"
        default: lab::putp(self, 0x54, g_nodes[(r >> 8) % kNodes]); break;
    }
    return lab::ret32();
}
uint32_t __fastcall M4347F0(void* node, void*) {
    lab::rec(0x004347F0, node);
    if (!isNode(node)) return 0;
    const uint32_t sel = lab::ret32();
    if ((sel & 3u) == 0) return 0;
    return (sel & 0x10u) ? ((sel >> 8) | 0x100u) & 0xFFFFFF00u : ((sel >> 8) | 1u);   // non-zero; half the time with AL == 0
}
uint32_t __fastcall M5BDB40(void* node, void*, uint32_t flag) {
    lab::rec(0x005BDB40, node, flag);
    const uint32_t r = lab::ret32();
    return (lab::ret32() & 0xFFFFFF00u) | ((r & 1u) ? 0u : (((r >> 1) & 0xFFu) | 1u));
}
void* __fastcall M5BB070(void* node, void*) {
    lab::rec(0x005BB070, node);
    const uint32_t r = lab::ret32();
    return (r & 7u) == 0 ? nullptr : static_cast<void*>(g_nodes[(r >> 3) % kNodes]);
}
void __fastcall Scribble(void* self) {                                               // some virtual methods change the control's flags
    const uint32_t r = lab::ret32();
    if (r & 1u) lab::put32(self, 0x6C, lab::ret32());
    if (r & 2u) lab::put32(self, 0x70, lab::ret32());
}
uint32_t __fastcall V48(void* self, void*, uint32_t a)  { lab::rec(48, self, a); Scribble(self); return lab::ret32(); }
uint32_t __fastcall V175(void* self, void*)             { lab::rec(175, self); Scribble(self); return lab::ret32(); }
uint32_t __fastcall V176(void* self, void*)             { lab::rec(176, self); Scribble(self); return lab::ret32(); }
uint32_t __fastcall V180(void* self, void*, uint32_t a) { lab::rec(180, self, a); lab::g_env.log.push_back(lab::get32(self, 0x70)); return lab::ret32(); }
}

LAB_TEST(0x004BF300, 148, ZCONTROL_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);                                        // plain RET
    const Fn original = (Fn)0x004BF300;
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&M43E670);
    cm.mock(0x004347F0, (void*)&M4347F0);
    cm.mock(0x005BDB40, (void*)&M5BDB40);
    cm.mock(0x005BB070, (void*)&M5BB070);
    cm.sites({0x004BF304, 0x004BF30E, 0x004BF31E, 0x004BF332, 0x004BF33B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(48, (void*)&V48);
    vt.set(175, (void*)&V175);
    vt.set(176, (void*)&V176);
    vt.set(180, (void*)&V180);
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : g_nodes) sc.add(n, sizeof n);
    for (auto& s : g_subs) sc.add(s, sizeof s);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& s : g_subs) lab::fill(c.rng, s, sizeof s);
        for (auto& n : g_nodes) {
            lab::fill(c.rng, n, sizeof n);
            // the sub-block pointer of a node: one of the sub-blocks, or (rarely) the control itself
            lab::putp(n, 0x54, c.rng.below(10) == 0 ? static_cast<void*>(self) : static_cast<void*>(g_subs[c.rng.below(4)]));
        }
        lab::putp(self, 0, vt.slot);
        switch (c.rng.below(8)) {                                                    // the initial this->0x54 (the base-update mock replaces it anyway)
            case 0: lab::putp(self, 0x54, nullptr); break;
            case 1: break;
            default: lab::putp(self, 0x54, g_nodes[c.rng.below(kNodes)]); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::ZCONTROL_vf083(self, nullptr); });
    }
}
