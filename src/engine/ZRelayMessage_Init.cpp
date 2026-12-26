// ZRelayMessage_Init -- 0x004A1310 -- vtable method of ZRelayMessage: read the word at +0x72, the word at +0x74 and the dword at +0x76 from the script-parameter reader.
//
//   uint32_t __thiscall ZRelayMessage_Init(void* this, uint32_t a1 /*unused*/, void* reader);   // RET 8; EAX = the result of the LAST call (0x005C1430), all of EAX
//
//   word [this+0x72] = (uint16_t)reader->0x005C1530();     // `mov ecx,edi ; call 0x005C1530 ; mov [esi+0x72],ax`: only AX is stored (the callee writes AX last, `mov ax,dx`)
//   word [this+0x74] = (uint16_t)reader->0x005C1530();
//   dword[this+0x76] = reader->0x005C1430();                // `call 0x005C1430 ; mov [esi+0x76],eax`
//   return that last result;                                // EAX stays as the call left it (`pop edi ; mov [esi+0x76],eax ; pop esi ; ret 8`)
//
// The first stack argument is never read: the second one (`mov edi,[esp+0x10]` after two pushes) is the reader, passed as ECX to all three callees.
// Callees (read in decomp\lab\005C1530.asm / 005C1430.asm): both __thiscall, no stack arguments, plain RET (RET 0), ECX read first. 0x005C1430 ends every path in `mov eax,edx` (four
// returns, all written in full), so EAX = its result in full and no entry-EAX preload is needed; 0x005C1530 writes only AX on its paths, which is why only the low word is stored.
// Convention: vtable data slot only (0x0064D240), asm-derived. Verified in the function lab (tests/lab/ZRelayMessage_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall ZRelayMessage_Init(void* self, void* /*edx*/, uint32_t /*a1*/, void* reader) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x005C1530, reader);
    wr<uint16_t>(self, 0x72, static_cast<uint16_t>(r1));
    const uint32_t r2 = h2::callThis<uint32_t>(0x005C1530, reader);
    wr<uint16_t>(self, 0x74, static_cast<uint16_t>(r2));
    const uint32_t r3 = h2::callThis<uint32_t>(0x005C1430, reader);
    wr<uint32_t>(self, 0x76, r3);
    return r3;
}

} // namespace h2::impl
