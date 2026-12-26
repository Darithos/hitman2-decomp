// FUN_005b8e40 -- 0x005B8E40 -- iozip.cpp: move a node of an intrusive doubly linked list to another owner (or the same one) at a given position.
//
//   uint32_t __thiscall FUN_005b8e40(void* this, void* newOwner, int32_t pos);   // RET 8; second parameter = entryEax (a path that never writes EAX returns the CALLER's EAX)
//
//   node fields: owner [this+0x2C], next [this+0x30], prev [this+0x34]; owner fields: head [owner+0x24], tail [owner+0x28].
//   if (owner != 0) unlink this from owner's list (head/tail fixed up), next = prev = 0;
//   owner = newOwner;
//   if (newOwner == 0) { prev = next = 0; return; }
//   if (pos != -1) { n = newOwner.head; walk pos steps along `next` (stopping into the append case on a null); if (n != 0) { insert this BEFORE n; return; } }
//   append at the tail: prev = tail; next = 0; if (tail) tail.next = this; else head = this; tail = this;
//
// EAX at each ret is the original's leftover register, not a result: the found node (insert), the re-read tail (append; 0 for an empty list), and for newOwner == 0 the unlink's last EAX
// (the old next node, or the old owner, or the caller's EAX when the node had no owner). Reproduced exactly (verified). Convention from the asm: ECX read, two stack arguments, `ret 8`.
// Verified in the function lab (tests/lab/FUN_005b8e40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline void* FUN_005b8e40_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall FUN_005b8e40(void* self, uint32_t entryEax, uint32_t newOwner, int32_t pos) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    uint32_t eax = entryEax;
    const uint32_t owner = h2::rd<uint32_t>(self, 0x2C);
    if (owner != 0u) {
        eax = h2::rd<uint32_t>(self, 0x34);
        if (eax != 0u) {
            const uint32_t next = h2::rd<uint32_t>(self, 0x30);
            h2::wr<uint32_t>(FUN_005b8e40_P(eax), 0x30, next);
        } else {
            eax = h2::rd<uint32_t>(self, 0x30);
            h2::wr<uint32_t>(FUN_005b8e40_P(owner), 0x24, eax);
        }
        eax = h2::rd<uint32_t>(self, 0x30);
        const uint32_t prev = h2::rd<uint32_t>(self, 0x34);
        if (eax != 0u) {
            h2::wr<uint32_t>(FUN_005b8e40_P(eax), 0x34, prev);
        } else {
            eax = h2::rd<uint32_t>(self, 0x2C);
            h2::wr<uint32_t>(FUN_005b8e40_P(eax), 0x28, prev);
        }
        h2::wr<uint32_t>(self, 0x30, 0u);
        h2::wr<uint32_t>(self, 0x34, 0u);
    }
    h2::wr<uint32_t>(self, 0x2C, newOwner);
    if (newOwner == 0u) {
        h2::wr<uint32_t>(self, 0x34, 0u);
        h2::wr<uint32_t>(self, 0x30, 0u);
        return eax;
    }
    void* const own = FUN_005b8e40_P(newOwner);
    bool append = (pos == -1);
    if (!append) {
        int32_t k = pos;
        eax = h2::rd<uint32_t>(own, 0x24);
        if (k != 0) {
            for (;;) {
                --k;
                if (eax == 0u) { append = true; break; }
                const bool last = (k == 0);
                eax = h2::rd<uint32_t>(FUN_005b8e40_P(eax), 0x30);
                if (last) break;
            }
        }
        if (!append && eax == 0u) append = true;
    }
    if (!append) {
        const uint32_t node = eax;
        const uint32_t prev = h2::rd<uint32_t>(FUN_005b8e40_P(node), 0x34);
        h2::wr<uint32_t>(self, 0x34, prev);
        h2::wr<uint32_t>(self, 0x30, node);
        if (prev != 0u) {
            h2::wr<uint32_t>(FUN_005b8e40_P(prev), 0x30, me);
            h2::wr<uint32_t>(FUN_005b8e40_P(node), 0x34, me);
        } else {
            h2::wr<uint32_t>(own, 0x24, me);
            h2::wr<uint32_t>(FUN_005b8e40_P(node), 0x34, me);
        }
        return node;
    }
    eax = h2::rd<uint32_t>(own, 0x28);
    h2::wr<uint32_t>(self, 0x34, eax);
    h2::wr<uint32_t>(self, 0x30, 0u);
    eax = h2::rd<uint32_t>(own, 0x28);
    if (eax == 0u) {
        h2::wr<uint32_t>(own, 0x24, me);
        h2::wr<uint32_t>(own, 0x28, me);
        return eax;
    }
    h2::wr<uint32_t>(FUN_005b8e40_P(eax), 0x30, me);
    h2::wr<uint32_t>(own, 0x28, me);
    return eax;
}

} // namespace h2::impl
