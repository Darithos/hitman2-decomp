// FUN_005e2bf0 -- 0x005E2BF0 -- opaquetype_usertype.cpp: insert with a position hint into a red-black tree (an MSVC 6 std::map-style _Tree with
// packed nodes: +0 colour byte, +1 parent, +5 left, +9 right, +0xD the value; this[+0] = the head node (head+1 root, head+5 leftmost, head+9 rightmost),
// this[+4] = the size):
//   if (hint == leftmost) {
//       if (size != 0 && less(v, hint.key)) { node = new(v) as the left child of hint (hint == head: the root and the head's rightmost too;
//                                             hint == leftmost of the head: the new leftmost); goto fix; }     (a null hint: see the page-0 note below)
//   } else if (hint == head) {
//       if (less(rightmost.key, v)) { node = new(v) as the right child of the rightmost (or the left child when the rightmost is the head or v is not
//                                     greater than it: the code's own test order kept); goto fix; }
//       goto plain;
//   } else { prev = hint; --prev (0x005DD610); if (less(prev.key, v) && less(v, hint.key)) { *out = _Insert(prev.right ? (hint, hint) : (0, prev), v);
//            return out; } goto plain; }
//   (the leftmost path that does not insert directly) walk down from the root (less(v, key) left, else right), then the classic _Tree::insert(v) tail:
//   when the walk ended going left: begin() (0x005E3200) == y -> *out = _Insert(0, y, v) wrapped in a pair (0x005E3210) with true; else --j (0x005DD610);
//   less(j.key, v) ? *out = pair(_Insert(0, y, v), true).first : *out = pair(j, false).first
//   plain: *out = insert(v).first (0x005E3060)
//   fix:   node.left = node.right = 0; rebalance (0x005DD660: ECX = node, EDX = &head->parent); ++size; *out = node
//
//   uint32_t* __thiscall FUN_005e2bf0(void* this, uint32_t* out, uint8_t* hint, const void* v);   // RET 12; EAX = out on every path.
//
// Callees (from their asm): less 0x005DE070 = __fastcall(ECX = key a, EDX = key b) -> AL (only AL is tested); new node 0x005E31E0 = thiscall RET 4 (it
// reads no ECX itself but hands this on to the allocator 0x005C9380: called with ECX = this like the original); begin 0x005E3200 thiscall RET 4 (writes *arg,
// EAX = arg); _Insert 0x005E2EC0 thiscall RET 16 (ret, x, y, v; EAX = ret); pair 0x005E3210 thiscall RET 8 (ECX = pair, it*, bool*; EAX = pair); --it
// 0x005DD610 thiscall (ECX = iterator*), plain RET; rebalance 0x005DD660 __fastcall(node, &root), plain RET; insert 0x005E3060 thiscall RET 8 (pair*, v;
// EAX = pair*). The register-convention callees (0x005DE070, 0x005DD660) take no stack argument, so they are called through C++ __fastcall pointers.
// The original's nested call `push &flag ... call 0x005E2EC0 ; push eax ; call 0x005E3210` (the first push is consumed by the second call: a
// direct nested call, both RET n fixed) is a nested C++ call. The flag bytes the original keeps in its own argument slots (hint slot = 1, value slot's low
// byte = 0) and the iterator it decrements in the hint slot are locals here (writes own arg slot in the original, callee-pop RET 12: invisible to callers).
// Page 0: with a null hint equal to the leftmost the original compares against address 0xD and stores to address 9 (0x005E2C41, constant-folded [hint+9]);
// kept as written (the same stores through the null hint), never driven in the lab (cov_waiver).
// Verified in the function lab (tests/lab/FUN_005e2bf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint8_t* FUN_005e2bf0_P(const void* p, int off) { return reinterpret_cast<uint8_t*>(h2::rdp(p, off)); }
bool FUN_005e2bf0_Less(const void* a, const void* b) {
    return static_cast<uint8_t>(reinterpret_cast<uint32_t(__fastcall*)(const void*, const void*)>(h2::resolveCall(0x005DE070))(a, b)) != 0;
}
uint8_t* FUN_005e2bf0_NewNode(void* tree, const void* v) { return h2::callThis<uint8_t*>(0x005E31E0, tree, v); }
// node.left = node.right = 0; rebalance; ++size; *out = node.
uint32_t* FUN_005e2bf0_Fix(void* tree, uint8_t* node, uint32_t* out) {
    h2::wr<uint32_t>(node, 0x5, 0u);
    h2::wr<uint32_t>(node, 0x9, 0u);
    reinterpret_cast<void(__fastcall*)(void*, void*)>(h2::resolveCall(0x005DD660))(node, FUN_005e2bf0_P(tree, 0) + 1);
    h2::wr<uint32_t>(tree, 0x4, h2::rd<uint32_t>(tree, 0x4) + 1);
    *out = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node));
    return out;
}
} // namespace

uint32_t* __fastcall FUN_005e2bf0(void* self, void* /*edx*/, uint32_t* out, uint8_t* hint, const void* v) {
    uint8_t* head = FUN_005e2bf0_P(self, 0);
    if (hint == FUN_005e2bf0_P(head, 0x5)) {                                            // hint == begin()
        if (h2::rd<uint32_t>(self, 0x4) != 0 && FUN_005e2bf0_Less(v, hint + 0xD)) {
            if (hint == FUN_005e2bf0_P(self, 0) || hint != nullptr || FUN_005e2bf0_Less(v, hint + 0xD)) {
                uint8_t* node = FUN_005e2bf0_NewNode(self, v);
                h2::wr<uint8_t*>(hint, 0x5, node);                                       // hint.left = node
                head = FUN_005e2bf0_P(self, 0);
                if (hint == head) {
                    h2::wr<uint8_t*>(head, 0x1, node);                                   // root
                    h2::wr<uint8_t*>(FUN_005e2bf0_P(self, 0), 0x9, node);                // rightmost
                } else if (hint == FUN_005e2bf0_P(head, 0x5)) {
                    h2::wr<uint8_t*>(head, 0x5, node);                                   // leftmost
                }
                h2::wr<uint8_t*>(node, 0x1, hint);
                return FUN_005e2bf0_Fix(self, node, out);
            }
            uint8_t* node = FUN_005e2bf0_NewNode(self, v);                               // only with a null hint: page-0 stores like the original
            h2::wr<uint8_t*>(hint, 0x9, node);
            head = FUN_005e2bf0_P(self, 0);
            if (FUN_005e2bf0_P(head, 0x9) == nullptr) h2::wr<uint8_t*>(head, 0x9, node);
            h2::wr<uint8_t*>(node, 0x1, hint);
            return FUN_005e2bf0_Fix(self, node, out);
        }
        // walk down from the root
        uint8_t* y = FUN_005e2bf0_P(self, 0);
        uint8_t* x = FUN_005e2bf0_P(y, 0x1);
        bool left = true;
        while (x != nullptr) {
            y = x;
            left = FUN_005e2bf0_Less(v, x + 0xD);
            x = left ? FUN_005e2bf0_P(x, 0x5) : FUN_005e2bf0_P(x, 0x9);
        }
        uint32_t j = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(y));
        uint8_t pair[8];
        if (left) {
            uint8_t beginBuf[8];
            const uint32_t* b = h2::callThis<uint32_t*>(0x005E3200, self, beginBuf);
            if (j == *b) {
                uint8_t itBuf[8];
                uint8_t flag = 1;
                h2::callThis<uint32_t>(0x005E3210, pair, h2::callThis<void*>(0x005E2EC0, self, itBuf, x, y, v), &flag);
                *out = h2::rd<uint32_t>(pair, 0);
                return out;
            }
            h2::callThis<uint32_t>(0x005DD610, &j);                                     // --j
        }
        if (FUN_005e2bf0_Less(reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(j)) + 0xD, v)) {
            uint8_t itBuf[8];
            uint8_t flag = 1;
            h2::callThis<uint32_t>(0x005E3210, pair, h2::callThis<void*>(0x005E2EC0, self, itBuf, x, y, v), &flag);
        } else {
            uint8_t flag = 0;
            h2::callThis<uint32_t>(0x005E3210, pair, &j, &flag);
        }
        *out = h2::rd<uint32_t>(pair, 0);
        return out;
    }
    if (hint == head) {                                                                  // hint == end()
        if (FUN_005e2bf0_Less(FUN_005e2bf0_P(head, 0x9) + 0xD, v)) {
            head = FUN_005e2bf0_P(self, 0);
            uint8_t* r = FUN_005e2bf0_P(head, 0x9);                                      // rightmost
            uint8_t* node;
            if (r != head && !FUN_005e2bf0_Less(v, r + 0xD)) {
                node = FUN_005e2bf0_NewNode(self, v);
                h2::wr<uint8_t*>(r, 0x9, node);                                          // r.right = node
                head = FUN_005e2bf0_P(self, 0);
                if (r == FUN_005e2bf0_P(head, 0x9)) h2::wr<uint8_t*>(head, 0x9, node);
            } else {
                node = FUN_005e2bf0_NewNode(self, v);
                h2::wr<uint8_t*>(r, 0x5, node);                                          // r.left = node
                head = FUN_005e2bf0_P(self, 0);
                if (r == head) {
                    h2::wr<uint8_t*>(head, 0x1, node);
                    h2::wr<uint8_t*>(FUN_005e2bf0_P(self, 0), 0x9, node);
                } else if (r == FUN_005e2bf0_P(head, 0x5)) {
                    h2::wr<uint8_t*>(head, 0x5, node);
                }
            }
            h2::wr<uint8_t*>(node, 0x1, r);
            return FUN_005e2bf0_Fix(self, node, out);
        }
    } else {
        uint32_t prev = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(hint));
        h2::callThis<uint32_t>(0x005DD610, &prev);                                       // --prev
        uint8_t* p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(prev));
        if (FUN_005e2bf0_Less(p + 0xD, v) && FUN_005e2bf0_Less(v, hint + 0xD)) {
            if (FUN_005e2bf0_P(p, 0x9) == nullptr) h2::callThis<uint32_t>(0x005E2EC0, self, out, static_cast<uint8_t*>(nullptr), p, v);
            else h2::callThis<uint32_t>(0x005E2EC0, self, out, hint, hint, v);
            return out;
        }
    }
    uint8_t pair[8];
    const uint32_t* r = h2::callThis<uint32_t*>(0x005E3060, self, pair, v);              // plain insert
    *out = *r;
    return out;
}

} // namespace h2::impl
