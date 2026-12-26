// ZEngineDataBase::CreateGeomClassInfoData -- 0x00422B70 -- for every node of the list at g_pSysInterface-independent global 0x006A8C6C (head), clear node+8 and,
// when node+4 is zero and node+0x2B is non-zero, search the list for an entry whose +0 string matches node+0x2B with __strcmpi (0x00619070): the first match is stored in node+0xC.
//
//   void __thiscall CreateGeomClassInfoData(ZEngineDataBase* this);     // RET; `this` is not used; EAX is LEFT, see below
//
// The function never sets EAX deliberately: EAX at the ret is whatever the last instruction executed left. Reproduced here with a running `eax`:
//   * head = g_head (global, read once at entry: EAX untouched). If head == 0 the function returns the caller's EAX (entryEax).
//   * outer loop over nodes (edi): eax = edi->+4; edi->+8 = 0; if (eax == 0) { eax = edi->+0x2B; if (eax != 0) { esi = g_head (re-read);
//       if (esi != 0) { inner loop: eax = esi->+4; if (eax == 0) { eax = esi->+0; eax = __strcmpi(edi->+0x2B, eax) (cdecl, 2 args, full EAX);
//           if (eax == 0) { edi->+0xC = esi; break; } }  esi = esi->+0x14; if (esi == 0) break; } } }  edi = edi->+0x14 until 0.
//   * return eax.
// The callee __strcmpi writes the full EAX on every path (its EAX never depends on its entry EAX), so no naked thunk is needed for it.
// The ESI == 0 test after the second read of the global is kept as in the original; the lab cannot drive it (the real callee never changes the global).
// Verified in the function lab (tests/lab/ZEngineDataBase_CreateGeomClassInfoData.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_CreateGeomClassInfoData(void* /*ecx*/, uint32_t entryEax) {
    uint32_t eax = entryEax;
    void* edi = h2::gp(0x006A8C6C);
    if (edi == nullptr) return eax;
    do {
        eax = h2::rd<uint32_t>(edi, 0x4);
        h2::wr<uint32_t>(edi, 0x8, 0u);
        if (eax == 0) {
            eax = h2::rd<uint32_t>(edi, 0x2B);
            if (eax != 0) {
                void* esi = h2::gp(0x006A8C6C);
                if (esi != nullptr) {
                    for (;;) {
                        eax = h2::rd<uint32_t>(esi, 0x4);
                        if (eax == 0) {
                            eax = h2::rd<uint32_t>(esi, 0x0);
                            eax = h2::callCdecl<uint32_t>(0x00619070, h2::rd<uint32_t>(edi, 0x2B), eax);
                            if (eax == 0) {
                                h2::wr<uint32_t>(edi, 0xC, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(esi)));
                                break;
                            }
                        }
                        esi = h2::rdp(esi, 0x14);
                        if (esi == nullptr) break;
                    }
                }
            }
        }
        edi = h2::rdp(edi, 0x14);
    } while (edi != nullptr);
    return eax;
}

} // namespace h2::impl
