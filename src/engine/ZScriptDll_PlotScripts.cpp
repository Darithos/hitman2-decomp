// ZScriptDll_PlotScripts -- 0x005D5450 -- scriptdll.cpp: walk the list of plot-script entries of the script table [[this+0xC]+4] (0x005DC5C0 enumerates them by index: it stores the entry
// object in a local and returns non-zero while there is one) and count the entries for which the lookup of the name fails.
//
//   uint32_t __thiscall ZScriptDll_PlotScripts(void* this, void* key);    // RET 4; EAX = the number of entries whose check returned 0 (a full register: the counter EBX starts at 0)
//
//   n = 0;  i = 1;
//   if (enumerate(table = [[this+0xC]+4], 0, &entry)) {          // 0x005DC5C0: thiscall on the table, 2 stack arguments (index, &out), RET 8
//       do {
//           if (entry != 0) {
//               a = 0x005B3060(key);                         // thiscall on `key`, no stack argument (3 bytes)
//               b = 0x005E79C0(entry);                       // thiscall on the entry, no stack argument
//               ok = 0x005B2020(ecx = b, edx = a);           // thiscall with EDX as a register input; its result is only tested (nz = counted as present)
//               if (ok != 0) goto next;
//           }
//           ++n;                                             // entry == 0 or the check failed
//       next: } while (enumerate([[this+0xC]+4], i++, &entry));
//   }
//   return n;
//
// The local `entry` is a 4-byte stack slot (`push ecx` in the original: 0x005DC5C0 writes one dword through &entry; the slot is read only after a successful enumeration). Callee-EAX rule: the
// result of 0x005B2020 only feeds a test, but a callee that leaves EAX untouched would make the original test its EAX at the call (= the result of 0x005E79C0): the call goes through a naked
// preload thunk (ECX = that result, EDX = the 0x005B3060 result, EAX = ECX) and the lab mock is a naked pass-through. The table pointer is re-read from [this+0xC] before every enumeration.
// Convention from the asm: ECX read first (`mov edi,ecx`), one stack argument, `ret 4`; no direct caller checked. No global. Size 111.
// Verified in the function lab (tests/lab/ZScriptDll_PlotScripts.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl PlotScripts_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// ECX = a, EDX = b, EAX = a at the call of 0x005B2020 (the original's EAX = the 0x005E79C0 result = ECX): `mov edx,ebp ; mov ecx,eax ; call 0x005B2020`.
__declspec(naked) uint32_t __stdcall PlotScripts_Call2020(uint32_t /*ecx*/, uint32_t /*edx*/) {
    __asm {
        push esi
        push 0x005B2020
        call PlotScripts_Resolve
        add  esp, 4
        mov  esi, eax
        mov  ecx, dword ptr [esp + 8]
        mov  edx, dword ptr [esp + 12]
        mov  eax, ecx
        call esi
        pop  esi
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZScriptDll_PlotScripts(void* self, void* /*edx*/, void* key) {
    uint32_t entry;
    uint32_t n = 0;
    uint32_t i = 1;
    void* table = h2::rdp(h2::rdp(self, 0xC), 4);
    if (h2::callThis<uint32_t>(0x005DC5C0, table, 0u, &entry) != 0) {
        do {
            if (entry != 0) {
                const uint32_t a = h2::callThis<uint32_t>(0x005B3060, key);
                const uint32_t b = h2::callThis<uint32_t>(0x005E79C0, reinterpret_cast<void*>(static_cast<uintptr_t>(entry)));
                if (PlotScripts_Call2020(b, a) != 0u) goto next;
            }
            ++n;
        next:
            table = h2::rdp(h2::rdp(self, 0xC), 4);
        } while (h2::callThis<uint32_t>(0x005DC5C0, table, i++, &entry) != 0);
    }
    return n;
}

} // namespace h2::impl
