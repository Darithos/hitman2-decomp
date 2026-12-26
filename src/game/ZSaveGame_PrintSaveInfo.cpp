// ZSaveGame::PrintSaveInfo -- 0x0042B220 -- drain the collection at this->0x20: repeatedly pick the element with the largest key, hand it to the collection, then delete it.
//
//   uint32_t __thiscall ZSaveGame_PrintSaveInfo(ZSaveGame* this);            // RET; EAX: the caller's EAX if this->0x20 is null on entry, else the result of the vf0(1) call (0 if it is skipped)
//
//   set = this->0x20;  if (set) {
//       if (set.vf5()) do {                                          // "has more"
//           set = this->0x20;  best = null;  bestKey = -1;
//           if (set) { set.vf18(&cookie);  while ((e = this->0x20.vf21(&cookie)) != 0) if (bestKey < e->0x4 (signed)) { bestKey = e->0x4; best = e; }
//                      if (best) this->0x20.vf8(best); }
//       } while (this->0x20.vf5());
//       if (this->0x20) this->0x20.vf0(1);                           // destroy
//   }
// `cookie` is a 12-byte local of the original (only its address is passed; the callees write it). this->0x20 is re-read before every call, exactly
// like the original.
//
// EAX AT THE RET (it was `void` until 2026-10-11; the audit hint said call + leftover):
//   * this->0x20 == 0 on entry: the original never writes EAX (SUB ESP; PUSH ESI; MOV ESI,ECX; MOV ECX,[ESI+0x20]; TEST; JZ ret) -> it returns the CALLER's EAX unchanged:
//     the second parameter is `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX for it) and that path returns entryEax.
//   * otherwise EAX is 0 whenever control reaches 0x0042B297 (it is the TEST EAX,EAX==0 result of the last vf5 call, on both ways in). There: this->0x20 re-read; if it is 0 the
//     function returns with EAX = 0; if not, vf0(1) is called and ITS EAX is what the caller gets. The destructor is not known (the collection class is unknown), so the call goes
//     through a small naked thunk that, like the original, has EAX = 0 when it calls (a callee that returns without writing EAX hands that 0 back).
// Verified in the function lab (tests/lab/ZSaveGame_PrintSaveInfo.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, set ; mov edx, [ecx] ; xor eax, eax ; push 1 ; call [edx]   -- vf0(1) with EAX = 0 at the call, as in the original (EAX is the 0 of the vf5 test there).
__declspec(naked) uint32_t __stdcall ZSaveGame_PrintSaveInfo_Vf0Eax0(void* set) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        xor  eax, eax
        push 1
        call dword ptr [edx]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZSaveGame_PrintSaveInfo(void* self, uint32_t entryEax) {
    void* set = rdp(self, 0x20);
    if (set == nullptr) return entryEax;                                    // the original returns without writing EAX
    if (h2::vcall<uint32_t>(set, 5) != 0) {
        do {
            uint32_t cookie[3];
            void* best = nullptr;
            int32_t bestKey = -1;
            set = rdp(self, 0x20);
            if (set != nullptr) {
                h2::vcall<void>(set, 18, &cookie[0]);
                set = rdp(self, 0x20);
                void* e = h2::vcall<void*>(set, 21, &cookie[0]);
                while (e != nullptr) {
                    const int32_t key = rd<int32_t>(e, 4);
                    if (bestKey < key) {
                        bestKey = key;
                        best = e;
                    }
                    set = rdp(self, 0x20);
                    e = h2::vcall<void*>(set, 21, &cookie[0]);
                }
                if (best != nullptr) {
                    set = rdp(self, 0x20);
                    h2::vcall<void>(set, 8, best);
                }
            }
            set = rdp(self, 0x20);
        } while (h2::vcall<uint32_t>(set, 5) != 0);
    }
    set = rdp(self, 0x20);
    if (set == nullptr) return 0u;                                          // EAX is still the 0 of the last vf5 test
    return ZSaveGame_PrintSaveInfo_Vf0Eax0(set);                            // EAX = the result of vf0(1)
}

} // namespace h2::impl
