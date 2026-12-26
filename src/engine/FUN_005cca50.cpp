// FUN_005cca50 -- 0x005CCA50 -- red-black tree insert of `node` (zrunmatposanim.cpp): links the node in with 0x005CC740
// (__thiscall, RET 4: the plain binary-tree insert), colours it red and runs the usual rebalance loop with rotations.
// Tree object: this->0x04 = root, this->0x08 = nil sentinel. Node: +0x00 parent, +0x04 left, +0x08 right, +0x0C key,
// +0x10 colour byte (1 = red, 0 = black).
//
//   uint32_t __thiscall FUN_005cca50(Tree* this, Node* node);                                 // RET 4
//
// EAX at return (R1, three exits):
//   node is the root after the insert: the result of 0x005CC740 (that callee writes all of EAX on every path: its first
//   instruction is `mov eax,[ecx+8]` and every later write is a full `mov eax`);
//   the loop stops on a black parent: that parent;   the loop reaches the root: the root.
// Alignment filler `lea ecx,[ecx]` at 0x005CCA6D (3 bytes, before the loop head) is executed in the original only.
// Verified in the function lab (tests/lab/FUN_005cca50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint8_t* NodeAt(const void* p, size_t off) { return (uint8_t*)h2::rdp(p, off); }
inline void SetPtr(void* p, size_t off, const void* v) { h2::wr<uint32_t>(p, off, (uint32_t)(uintptr_t)v); }
inline uint8_t Colour(const void* n) { return h2::rd<uint8_t>(n, 0x10); }
inline void SetColour(void* n, uint8_t c) { h2::wr<uint8_t>(n, 0x10, c); }
} // namespace

uint32_t __fastcall FUN_005cca50(void* self, void* /*edx*/, void* node) {
    const uint32_t r = h2::callThis<uint32_t>(0x005CC740u, self, node);
    uint8_t* x = (uint8_t*)node;
    SetColour(x, 1);
    if (x == NodeAt(self, 0x04)) {
        SetColour(NodeAt(self, 0x04), 0);
        return r;
    }
    uint8_t* root;
    do {
        uint8_t* p = NodeAt(x, 0x00);
        if (Colour(p) != 1) {
            SetColour(NodeAt(self, 0x04), 0);
            return (uint32_t)(uintptr_t)p;
        }
        uint8_t* g = NodeAt(p, 0x00);
        uint8_t* y = NodeAt(g, 0x04);
        const bool leftCase = (p == y);                     // parent is the grandparent's left child
        if (leftCase) y = NodeAt(g, 0x08);                  // uncle: the other child
        const bool recolour = Colour(y) == 1;
        if (recolour) {
            SetColour(p, 0);
            SetColour(y, 0);
            SetColour(NodeAt(NodeAt(x, 0x00), 0x00), 1);
            x = NodeAt(NodeAt(x, 0x00), 0x00);
        } else if (leftCase) {
            if (x == NodeAt(p, 0x08)) {                     // rotate left at the parent
                x = p;
                uint8_t* a = NodeAt(x, 0x08);
                SetPtr(x, 0x08, NodeAt(a, 0x04));
                uint8_t* c = NodeAt(a, 0x04);
                if (c != NodeAt(self, 0x08)) SetPtr(c, 0x00, x);
                SetPtr(a, 0x00, NodeAt(x, 0x00));
                c = NodeAt(x, 0x00);
                if (c == NodeAt(self, 0x08)) SetPtr(self, 0x04, a);
                else if (x == NodeAt(c, 0x04)) SetPtr(c, 0x04, a);
                else SetPtr(c, 0x08, a);
                SetPtr(a, 0x04, x);
                SetPtr(x, 0x00, a);
            }
            SetColour(NodeAt(x, 0x00), 0);
            SetColour(NodeAt(NodeAt(x, 0x00), 0x00), 1);
            uint8_t* gg = NodeAt(NodeAt(x, 0x00), 0x00);    // rotate right at the grandparent
            uint8_t* c = NodeAt(gg, 0x04);
            SetPtr(gg, 0x04, NodeAt(c, 0x08));
            uint8_t* d = NodeAt(c, 0x08);
            if (d != NodeAt(self, 0x08)) SetPtr(d, 0x00, gg);
            SetPtr(c, 0x00, NodeAt(gg, 0x00));
            d = NodeAt(gg, 0x00);
            if (d == NodeAt(self, 0x08)) SetPtr(self, 0x04, c);
            else if (gg == NodeAt(d, 0x08)) SetPtr(d, 0x08, c);
            else SetPtr(d, 0x04, c);
            SetPtr(c, 0x08, gg);
            SetPtr(gg, 0x00, c);
        } else {
            if (x == NodeAt(p, 0x04)) {                     // rotate right at the parent
                x = p;
                uint8_t* a = NodeAt(x, 0x04);
                SetPtr(x, 0x04, NodeAt(a, 0x08));
                uint8_t* c = NodeAt(a, 0x08);
                if (c != NodeAt(self, 0x08)) SetPtr(c, 0x00, x);
                SetPtr(a, 0x00, NodeAt(x, 0x00));
                c = NodeAt(x, 0x00);
                if (c == NodeAt(self, 0x08)) SetPtr(self, 0x04, a);
                else if (x == NodeAt(c, 0x08)) SetPtr(c, 0x08, a);
                else SetPtr(c, 0x04, a);
                SetPtr(a, 0x08, x);
                SetPtr(x, 0x00, a);
            }
            SetColour(NodeAt(x, 0x00), 0);
            SetColour(NodeAt(NodeAt(x, 0x00), 0x00), 1);
            uint8_t* gg = NodeAt(NodeAt(x, 0x00), 0x00);    // rotate left at the grandparent
            uint8_t* c = NodeAt(gg, 0x08);
            SetPtr(gg, 0x08, NodeAt(c, 0x04));
            uint8_t* d = NodeAt(c, 0x04);
            if (d != NodeAt(self, 0x08)) SetPtr(d, 0x00, gg);
            SetPtr(c, 0x00, NodeAt(gg, 0x00));
            d = NodeAt(gg, 0x00);
            if (d == NodeAt(self, 0x08)) SetPtr(self, 0x04, c);
            else if (gg == NodeAt(d, 0x04)) SetPtr(d, 0x04, c);
            else SetPtr(d, 0x08, c);
            SetPtr(c, 0x04, gg);
            SetPtr(gg, 0x00, c);
        }
        root = NodeAt(self, 0x04);
    } while (x != root);
    SetColour(root, 0);
    return (uint32_t)(uintptr_t)root;
}

} // namespace h2::impl
