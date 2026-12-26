// FUN_005d7460 -- 0x005D7460 -- scriptengine.cpp: clear() of a red-black tree container. [this] = head node, [this+4] = element count. Node layout: colour +0, parent +1, left +5, right +9
// (unaligned dword fields), the value object pointer at +0x19. Head: +1 root, +5 leftmost, +9 rightmost (empty tree: +5 = +9 = head, +1 = 0).
//
//   uint32_t __thiscall FUN_005d7460(void* this);   // ECX = this (`mov ebx,ecx`), plain RET, no stack argument
//
//   // 1. in-order walk from the leftmost node to the head: for each node with a value object o = [node+0x19] != 0:  0x005D7520(ECX = o) (plain RET) ; 0x005F4400(o) (cdecl, 1 arg)
//   // 2. if count != 0: destroy the nodes along the LEFT chain of the root:  for (n = root; n; n = left) { 0x005DE030(ECX = this; [n+9]) (RET 4) ; 0x005D6260(ECX = n+0xD) (plain RET) ;
//   //                                                                         0x005C93B0(ECX = this; n, 0x1D) (RET 8) }   then head+5 = head, head+1 = 0, head+9 = head, count = 0
//
// EAX at the RET: 0 when the count was 0 (`mov eax,[ebx+4]` returned 0), else the head pointer [this] (the last `mov eax,[ebx]`): every path writes the full EAX.
// The original carries two alignment fillers inside its size: `mov edi,edi` at 0x005D746E (2 bytes, executed) and `lea ebx,[ebx]` at 0x005D74AA (6 bytes, executed on the climb path):
// pad 0x005D746E(2 bytes, skipped here) 0x005D74AA(6 bytes, skipped here). 0x005C93B0 reads no ECX itself but the original loads ECX = this: kept (callThis), so the mock log shows the receiver.
// Verified in the function lab (tests/lab/FUN_005d7460.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d7460(void* self, void* /*edx*/) {
    using h2::rdp;
    void* head = rdp(self, 0);
    void* node = rdp(head, 5);
    if (node != head) {
        for (;;) {
            void* const obj = rdp(node, 0x19);
            if (obj != nullptr) {
                h2::callThis<uint32_t>(0x005D7520, obj);
                h2::callCdecl<uint32_t>(0x005F4400, (uint32_t)(uintptr_t)obj);
            }
            void* next = rdp(node, 9);
            if (next != nullptr) {                       // successor = leftmost node of the right subtree
                node = next;
                for (void* l = rdp(node, 5); l != nullptr; l = rdp(node, 5)) node = l;
            } else {                                     // climb while we are a right child
                void* par = rdp(node, 1);
                if (node == rdp(par, 9)) {
                    do {
                        node = par;
                        par = rdp(par, 1);
                    } while (node == rdp(par, 9));
                }
                if (rdp(node, 9) != par) node = par;
            }
            if (node == rdp(self, 0)) break;
        }
    }
    if (h2::rd<uint32_t>(self, 4) == 0) return 0u;
    void* n = rdp(rdp(self, 0), 1);
    if (n != nullptr) {
        for (;;) {
            h2::callThis<uint32_t>(0x005DE030, self, h2::rd<uint32_t>(n, 9));
            void* const left = rdp(n, 5);
            h2::callThis<uint32_t>(0x005D6260, static_cast<uint8_t*>(n) + 0xD);
            h2::callThis<uint32_t>(0x005C93B0, self, (uint32_t)(uintptr_t)n, 0x1Du);
            n = left;
            if (n == nullptr) break;
        }
    }
    void* h = rdp(self, 0);
    h2::wr<uint32_t>(h, 5, (uint32_t)(uintptr_t)h);
    h = rdp(self, 0);
    h2::wr<uint32_t>(h, 1, 0);
    h = rdp(self, 0);
    h2::wr<uint32_t>(h, 9, (uint32_t)(uintptr_t)h);
    h2::wr<uint32_t>(self, 4, 0);
    return (uint32_t)(uintptr_t)h;
}

} // namespace h2::impl
