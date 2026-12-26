// ZActionArbiter vtable slot 110 -- 0x00462450 -- (re)initialises the arbiter from a record object a1: base init, a block of default fields, three conditional record calls, an
// "invalidate every sprite entry" pass over the list at this+0x18 (through its virtual iterator) and the allocation of a 10-entry table of 0x14-byte slots.
//
//   uint32_t __thiscall ZActionArbiter_vf110(ZActionArbiter* this, uint32_t a1);    // RET 4; EAX = the allocated table (or 0)
//
//   0x00445090(this, a1);                                                   // thiscall, RET 4 (ZLIST_vf110), result dead
//   [+0xF1]=4.0f(0x40800000) [+0xED]=1 [+0xF5]=8.0f(0x41000000) [+0x38]=0 [+0x3C]=0 [+0xF9]=10.0f(0x41200000)
//   if (this+0x101 != &a1) [+0x101] = 0xFFFFFC00;                           // sic: `lea eax,[esi+0x101]; lea edx,[esp+0x1c]; cmp eax,edx; jz` compares with the ADDRESS OF THE ARGUMENT SLOT
//   [+0x105]=5.0f(0x40A00000) [+0xFD]=0
//   if (this+0x10D != &a1) [+0x10D] = 0xFFFFFC00;                           // (same compare; an alias is impossible for a heap/global object, see below)
//   [+0x1A9]=0 [+0x111]=0
//   if (a1->0x005BF8E0() == 2)    a1->0x005C0150(this+0xF9, 1);             // 0x005BF8E0: thiscall, RET 0, result in AL only (compared as a byte: `cmp al,2`); 0x005C0150: thiscall RET 8
//   if (a1->0x005BF8E0() == 2)    a1->0x005C0150(this+0x105, 1);
//   if (a1->0x005BF8E0() == 0x0B) a1->0x005C0240(this+0xFD, 1);             // 0x005C0240 = `jmp 0x005C0460` (RET 8)
//   a1->0x005BF900();                                                       // thiscall RET 0, result dead
//   list = [this+0x18];  if (list) {                                        // the sprite list (a ZWINOBJSPRITEHOLDER built by 0x005ADE50)
//       list->vf18(&it);                                                    // +0x48, ONE stack arg = pointer to a 12-byte local iterator, result dead
//       e = [this+0x18]->vf20(&it);                                         // +0x50 (re-read of this+0x18 each time), pointer to the same local
//       while (it[0] != 0) {                                                // `mov ecx,[esp+0xC]; test ecx,ecx`
//           s = (this+0x40)->vf1(e);                                        // +0x04 on the sub-object at this+0x40 (also a ZWINOBJSPRITEHOLDER), ONE stack arg
//           if (s) { [s] = -1; [s+4] = -1; }
//           e = [this+0x18]->vf20(&it);
//       }
//   }
//   t = cdecl 0x004DFA10(0xC8);                                             // allocator through g_pSysMem; the caller pops the argument
//   if (t) for (k = 0; k < 10; ++k) { [t+0x14k] = 0; [t+0x14k+4] = -1; }
//   [this+0x34] = t (0 if the allocation failed);  return t;
//
// EAX AT THE RET: the allocation result (0x004DFA10 is not leaky: both its paths write EAX) or 0. The three virtual targets (ZWINOBJSPRITEHOLDER slots 18 = 0x005AE270, 20 = 0x005AE2D0, 1 =
// 0x005ADEC0; all RET 4, all not leaky; no descendant classes) always write EAX, so the pushed `e` and the tested `s` are the real results and plain vcalls are exact (no preload thunks).
// R2: the iterator `it` is 12 bytes, exactly the original's `sub esp,0xC` frame region at `esp+0xC` (the callees may write all of it): `uint32_t it[3]`.
// The compare with &a1: the original cannot see equality unless this+0x101 / this+0x10D lies at the argument's stack slot (impossible for a heap/global object); it is reproduced with the address of
// the parameter and is NOT driven by the lab (the equal path is untestable: the object would have to sit on the stack at that address).
// Unchecked by the lab: all callees are mocks. The MSVC 6 SEH frame is not needed (the original has none here).
// Verified in the function lab (tests/lab/ZActionArbiter_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

// __declspec(safebuffers) (r1225 repair, audit 2): without it /GS gives the address-taken parameter a1 a local shadow copy and `&a1` is that local, not the
// caller's argument slot as in the original (checked in the compiled object: the LEA now addresses the slot). The original has no cookie either.
__declspec(safebuffers)
uint32_t __fastcall ZActionArbiter_vf110(void* self, void* /*edx*/, uint32_t a1) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    const void* const rec = reinterpret_cast<const void*>(static_cast<uintptr_t>(a1));
    const uint32_t meA = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uintptr_t argSlot = reinterpret_cast<uintptr_t>(&a1);

    h2::callThis<uint32_t>(0x00445090, self, a1);

    h2::wr<uint32_t>(me, 0xF1, 0x40800000u);
    h2::wr<uint32_t>(me, 0xED, 1u);
    h2::wr<uint32_t>(me, 0xF5, 0x41000000u);
    h2::wr<uint32_t>(me, 0x38, 0u);
    h2::wr<uint32_t>(me, 0x3C, 0u);
    h2::wr<uint32_t>(me, 0xF9, 0x41200000u);
    if (reinterpret_cast<uintptr_t>(me + 0x101) != argSlot) h2::wr<uint32_t>(me, 0x101, 0xFFFFFC00u);
    h2::wr<uint32_t>(me, 0x105, 0x40A00000u);
    h2::wr<uint32_t>(me, 0xFD, 0u);
    if (reinterpret_cast<uintptr_t>(me + 0x10D) != argSlot) h2::wr<uint32_t>(me, 0x10D, 0xFFFFFC00u);
    h2::wr<uint32_t>(me, 0x1A9, 0u);
    h2::wr<uint32_t>(me, 0x111, 0u);

    if ((h2::callThis<uint32_t>(0x005BF8E0, rec) & 0xFFu) == 0x02u) h2::callThis<uint32_t>(0x005C0150, rec, meA + 0xF9u, 1u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, rec) & 0xFFu) == 0x02u) h2::callThis<uint32_t>(0x005C0150, rec, meA + 0x105u, 1u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, rec) & 0xFFu) == 0x0Bu) h2::callThis<uint32_t>(0x005C0240, rec, meA + 0xFDu, 1u);
    h2::callThis<uint32_t>(0x005BF900, rec);

    void* list = h2::rdp(me, 0x18);
    if (list != nullptr) {
        volatile uint32_t it[3];                                   // the 12-byte local region (R2); volatile: the callees write it behind the compiler's back
        const uint32_t itA = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&it[0]));
        h2::vcall<uint32_t>(list, 18, itA);
        uint32_t e = h2::vcall<uint32_t>(h2::rdp(me, 0x18), 20, itA);
        while (it[0] != 0u) {
            void* const sub = me + 0x40;
            void* const s = h2::vcall<void*>(sub, 1, e);
            if (s != nullptr) {
                h2::wr<uint32_t>(s, 0, 0xFFFFFFFFu);
                h2::wr<uint32_t>(s, 4, 0xFFFFFFFFu);
            }
            e = h2::vcall<uint32_t>(h2::rdp(me, 0x18), 20, itA);
        }
    }

    const uint32_t t = h2::callCdecl<uint32_t>(0x004DFA10, 0xC8u);
    if (t != 0u) {
        uint8_t* const p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(t));
        for (unsigned k = 0; k < 10u; ++k) {
            h2::wr<uint32_t>(p, k * 0x14u, 0u);
            h2::wr<uint32_t>(p, k * 0x14u + 4u, 0xFFFFFFFFu);
        }
        h2::wr<uint32_t>(me, 0x34, t);
        return t;
    }
    h2::wr<uint32_t>(me, 0x34, 0u);
    return 0u;
}

} // namespace h2::impl
