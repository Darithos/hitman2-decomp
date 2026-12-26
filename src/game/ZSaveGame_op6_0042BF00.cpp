// ZSaveGame::operator<<(char*) -- 0x0042BF00 -- write a C string (length-prefixed) through virtual slot 4 of the save object.
//
//   ZSaveGame* __thiscall ZSaveGame_op6_0042BF00(ZSaveGame* this, const char* str);   // RET 4; EAX = this on both paths
//
// str == NULL:  vcall(this, 4, &zero(4 bytes holding 0), 4)
// else:         len = strlen(str) + 1  (`repne scasb`: ecx = ~(-1 - len));  the original stores len in its OWN ARGUMENT SLOT and passes that slot's address:
//                 vcall(this, 4, &lenslot, 4);   cnt = lenslot (RE-READ from the slot after the call: the callee could write through the pointer);  vcall(this, 4, str, cnt)
// The vtable is read again for the second call. Verified in the function lab (tests/lab/ZSaveGame_op6_0042BF00.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZSaveGame_op6_0042BF00(void* self, void* /*edx*/, const char* str) {
    uint32_t slot = 0;                                                     // the original's argument slot (only these 4 bytes belong to this call)
    if (str == nullptr) {
        h2::vcall<uint32_t>(self, 4, &slot, 4u);
        return self;
    }
    uint32_t ecx = 0xFFFFFFFFu;                                            // repne scasb with al = 0, ecx = -1; then not ecx = strlen + 1
    {
        const volatile uint8_t* p = reinterpret_cast<const volatile uint8_t*>(str);
        for (;;) {
            const uint8_t b = *p++;
            --ecx;
            if (b == 0) break;
        }
    }
    slot = ~ecx;
    h2::vcall<uint32_t>(self, 4, &slot, 4u);
    const uint32_t cnt = *static_cast<volatile uint32_t*>(&slot);          // re-read after the call
    h2::vcall<uint32_t>(self, 4, str, cnt);
    return self;
}

} // namespace h2::impl
