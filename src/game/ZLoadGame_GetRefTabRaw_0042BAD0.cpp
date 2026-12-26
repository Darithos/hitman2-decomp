// ZLoadGame::GetRefTabRaw(REFTAB*) -- 0x0042BAD0 -- read a counted table of fixed-size records from the load stream and append each record to a ref-tab object.
//
//   uint32_t __thiscall ZLoadGame_GetRefTabRaw_0042BAD0(ZLoadGame* this, void* tab);     // RET 4; EAX = the record count A (see below)
//
// 1. tab->vf3()                              (slot 3 = +0x0C, no stack args; result ignored)
// 2. this->vf5(&A)                           (slot 5 = +0x14, ONE stack arg: read a dword = the number of records)
// 3. this->vf5(&B)                           (the original passes the address of its own ARGUMENT SLOT ([esp+0x18]); B = dwords per record)
//    B = B * 4                               (stored back into that slot: the record size in bytes)
// 4. for (C = 0; A != 0; ) { do {            (the loop body runs at least once, only when A != 0; A is RE-READ from memory at the loop end, C is kept in a frame slot too)
//        this->vf4(&D, B)                    (slot 4 = +0x10 = ZLoadGame::GetPtrAndSkip, TWO stack args (void** out, uint32 n): D = pointer into the load buffer; B re-read from its slot)
//        r = tab->vf1(0)                     (slot 1 = +0x04, ONE stack arg 0; EAX = pointer to the new record + 4)
//        copy B bytes from D to r - 4        (rep movsd with B >> 2 dwords, then rep movsb with B & 3 bytes; B*4 has no low bits so the byte part is always empty; forward copies,
//                                             explicit volatile loops so an overlapping D / r-4 behaves as the string instruction; B and D are re-read after the vf1 call)
//        ++C } while (C != A);
//    return A;
//
// EAX AT THE RET: `inc eax` of the loop counter followed by `cmp eax,ecx` with ecx = A re-read from memory: EAX == A when the loop exits; on the empty path `mov eax,[A]; test eax,eax`
// leaves EAX = A = 0. So EAX = A in full (the results of the virtual calls and of the string instructions are overwritten, no callee-EAX concern).
// Frame of the original (T = entry ESP = the return address): C = T-0xC (mov dword ptr [esp+8],0), A = T-8, D = T-4 (rooms: &A has 8 bytes before the return address, &D 4), return
// address at T, B = T+4 (the caller's ARGUMENT slot, which the original uses as a variable). The local array reproduces that layout (loc[0]=C, loc[1]=A, loc[2]=D, loc[3]=placeholder for the
// return address, loc[4]=B). The original destroys its caller's argument slot, a dead slot after the call (callee pops it); the reimplementation keeps B in a local instead (NOT observable
// by a caller that follows the calling convention).
// Register assumptions the lab cannot see: EBX/EBP/ESI/EDI are saved and restored by the original, ECX/EDX are scratch, the direction flag is assumed clear (rep movs goes forward).
// Not driven: A or B so large that the loop would not terminate / B*4 wraps (the stream would not hold the data either).
// Verified in the function lab (tests/lab/ZLoadGame_GetRefTabRaw_0042BAD0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLoadGame_GetRefTabRaw_0042BAD0(void* self, void* /*edx*/, void* tab) {
    uint32_t loc[5];                           // [0]=C (T-0xC), [1]=A (T-8), [2]=D (T-4), [3]=placeholder for the return address (T), [4]=B (T+4)
    loc[0] = loc[1] = loc[2] = loc[3] = loc[4] = 0;
    h2::vcall<uint32_t>(tab, 3);
    h2::vcall<uint32_t>(self, 5, &loc[1]);
    h2::vcall<uint32_t>(self, 5, &loc[4]);
    loc[4] = loc[4] * 4u;
    loc[0] = 0;
    uint32_t eax = loc[1];
    if (eax != 0) {
        do {
            h2::vcall<uint32_t>(self, 4, &loc[2], loc[4]);
            const uint32_t r = h2::vcall<uint32_t>(tab, 1, 0u);
            const uint32_t n = loc[4];
            const uint8_t* s = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(loc[2]));
            uint8_t* d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r - 4u));
            for (uint32_t k = n >> 2; k != 0; --k) {                               // rep movsd
                const uint32_t v = *reinterpret_cast<const volatile uint32_t*>(s);
                *reinterpret_cast<volatile uint32_t*>(d) = v;
                s += 4;
                d += 4;
            }
            for (uint32_t k = n & 3u; k != 0; --k) {                               // rep movsb
                const uint8_t v = *reinterpret_cast<const volatile uint8_t*>(s);
                *reinterpret_cast<volatile uint8_t*>(d) = v;
                ++s;
                ++d;
            }
            eax = loc[0] + 1u;
            loc[0] = eax;
            const uint32_t a = loc[1];
            if (eax == a) break;
        } while (true);
    }
    return eax;
}

} // namespace h2::impl
