// FUN_005f9720 -- 0x005F9720 -- soundgraph.cpp: LOAD a list from a stream: read a count from the stream B, then `count` times read one dword from B and chain it with 0x005F9610(this, previous, value).
//
//   uint32_t __thiscall FUN_005f9720(void* this, void* stream);       // RET 4; ECX read (EDI = this); EBX = stream (the argument)
//
//   rd = *(fn*)0x00664448 (EBP, loaded once at entry; .rdata pointer, pristine 0x0042BDE0 = __thiscall(stream, uint32_t* out) RET 4, stream->vf4(out, 4), returns the stream)
//   head = 0 ; rd(stream, &count) ;                      // the out pointer is the caller's OWN argument slot [esp+0x18] (the original overwrites its stack argument): a local here
//   while (count != 0) { local = 0 ; rd(stream, &local) ; head = 0x005F9610(this, head, local) ; --count }     // __thiscall, two stack arguments (pushed: local, then head), RET 8
//   return head ;                                        // EAX = head (mov eax,esi): 0 when the count is 0; the result of the last 0x005F9610 in full
//
// EAX AT THE RET: head (full): either 0 (xor esi,esi) or the callee 0x005F9610's EAX, which that function writes on all of its paths. The reader's result is ignored. No virtual call.
// The count loop is `dec dword ptr [esp+0x18] ; jnz`: it runs for the unsigned count (0 skips the loop). The function pointer is read from the .rdata dword and called through h2::callThis (lab-resolvable).
// Verified in the function lab (tests/lab/FUN_005f9720.cpp; the .rdata dword 0x00664448 is patched to a logging mock for the test and restored). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9720(void* self, void* /*edx*/, void* stream) {
    const uintptr_t reader = h2::g<uint32_t>(0x00664448);
    uint32_t head = 0;
    uint32_t count = 0;                                          // the original reuses its stack argument slot
    h2::callThis<uint32_t>(reader, stream, &count);
    if (count != 0) {
        uint32_t local;
        do {
            local = 0;
            h2::callThis<uint32_t>(reader, stream, &local);
            head = h2::callThis<uint32_t>(0x005F9610, self, head, local);
            --count;
        } while (count != 0);
    }
    return head;
}

} // namespace h2::impl
