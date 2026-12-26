// Typed access to fields of game objects by byte offset. hitman2.exe packs its structs (fields sit at odd offsets such as +0x23), so the
// accesses go through memcpy: it compiles to a plain unaligned mov on x86 and is well defined for any offset.
#pragma once
#include <cstdint>
#include <cstring>

namespace h2 {

template <class T> inline T rd(const void* base, uintptr_t off) {
    T v;
    std::memcpy(&v, static_cast<const uint8_t*>(base) + off, sizeof v);
    return v;
}

template <class T> inline void wr(void* base, uintptr_t off, T v) {
    std::memcpy(static_cast<uint8_t*>(base) + off, &v, sizeof v);
}

// A 32-bit pointer stored in a game object (hitman2.exe is x86: pointers are 4 bytes).
inline void* rdp(const void* base, uintptr_t off) { return reinterpret_cast<void*>(static_cast<uintptr_t>(rd<uint32_t>(base, off))); }

// The original loads and stores floats with FLD / FST. Loading a signalling NaN with FLD yields the quiet NaN (bit 22 set), so a float copied
// that way is not always bit-identical to its source. Returns the bits a FLD m32 / FST m32 round trip produces.
inline uint32_t x87QuietF32(uint32_t bits) {
    return ((bits & 0x7F800000u) == 0x7F800000u && (bits & 0x007FFFFFu) != 0) ? (bits | 0x00400000u) : bits;
}

} // namespace h2
