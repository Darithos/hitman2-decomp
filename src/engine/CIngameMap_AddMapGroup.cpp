// CIngameMap_AddMapGroup -- 0x00541CE0 -- CIngameMap::AddMapGroup(ref, name, count) (ingamemap.cpp; PS2: AddMapGroup(uint, char const*, uint)): register a map group in the REFTAB
// that is embedded at this+0x18E.
//
//   uint32_t __thiscall CIngameMap_AddMapGroup(void* this, uint32_t ref, const char* name, uint32_t count);   // RET 12
//
//   if (_strcmpi(name, "REFERENCE") == 0) { this[0x18A] = ref; return 0; }          // EAX = 0 (the compare result, `test eax,eax ; jnz` not taken)
//   ebx = this[0x1AA]; this[0x1AA] = ebx + 1;                                        // read-modify-write of the counter (stored BEFORE the search)
//   tab = this + 0x18E;                                                              // never 0 in practice; the original tests it (`test esi,esi ; jz`), so do we
//   if (tab) {
//       tab->vf18(&iter);                                                            // [vt+0x48], one arg = 12-byte iterator buffer (sub esp,0xC)
//       for (e = tab->vf21(&iter); e; e = tab->vf21(&iter))                          // [vt+0x54], one arg = the same buffer
//           if (e[4] == ref) { ebx = e[0xC]; this[0x1AA]--; break; }                 // RMW dec
//   }
//   GeomRefToPtr([g_pSysInterface + 0x98], ref);                                     // 0x00424330 __thiscall, one arg (tail-jumps to 0x00428470, RET 4); result discarded
//   r = tab->vf1(count) - 4;                                                         // [vt+4], one arg; result is a pointer (dereferenced below)
//   r[4] = ref; r[0xC] = ebx; r[8] = name;                                           // stores of the slot returned by Add()
//   return r;                                                                        // EAX = vf1 result - 4 (full EAX, used as a pointer)
//
// Convention from the asm: `mov edi,ecx` (this), three stack arguments, `ret 0xC`. 0x00619070 is the CRT __strcmpi (cdecl, plain RET, two args). The vtable at this+0x18E is the REFTAB's;
// the three slots are not in the receiver-pop candidate list, the pushes before each call are popped by that same call (1 dword each). Global read: g_pSysInterface (0x006A8C64), once, unchecked.
// EDX is not live across any call (it is loaded fresh before each use). Verified in the function lab (tests/lab/CIngameMap_AddMapGroup.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CIngameMap_AddMapGroup(void* self, void* /*edx*/, uint32_t ref, const char* name, uint32_t count) {
    if (h2::callCdecl<int>(0x00619070, name, reinterpret_cast<const char*>(0x00691CF8)) == 0) {
        h2::wr<uint32_t>(self, 0x18A, ref);
        return 0u;
    }
    uint32_t ebx = h2::rd<uint32_t>(self, 0x1AA);
    h2::wr<uint32_t>(self, 0x1AA, ebx + 1u);
    uint8_t* const tab = static_cast<uint8_t*>(self) + 0x18E;
    uint32_t iter[3];                                       // 12 bytes: the original's `sub esp,0xC` local
    if (tab != nullptr) {
        h2::vcall<uint32_t>(tab, 0x48 / 4, static_cast<void*>(iter));
        void* e = h2::vcall<void*>(tab, 0x54 / 4, static_cast<void*>(iter));
        while (e != nullptr) {
            if (h2::rd<uint32_t>(e, 4) == ref) {
                ebx = h2::rd<uint32_t>(e, 0xC);
                h2::wr<uint32_t>(self, 0x1AA, h2::rd<uint32_t>(self, 0x1AA) - 1u);
                break;
            }
            e = h2::vcall<void*>(tab, 0x54 / 4, static_cast<void*>(iter));
        }
    }
    void* const eng = h2::gp(0x006A8C64);
    h2::callThis<uint32_t>(0x00424330, h2::rdp(eng, 0x98), ref);
    uint8_t* const r = static_cast<uint8_t*>(h2::vcall<void*>(tab, 0x04 / 4, count)) - 4;
    h2::wr<uint32_t>(r, 4, ref);
    h2::wr<uint32_t>(r, 0xC, ebx);
    h2::wr<uint32_t>(r, 8, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name)));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r));
}

} // namespace h2::impl
