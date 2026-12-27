#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#ifdef __cplusplus
extern "C" {
#endif

void hookConstructor(void *targetFunc, std::vector<void *> &container);

#ifdef __cplusplus
}
#endif

void patchOffsetClone(const char *libraryName, std::size_t offset, std::string hex, bool enable);
void patchOffsetSymclone(std::uintptr_t address, std::string hex, bool enable);
