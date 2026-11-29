#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

#if defined(_WIN32) || defined(__CYGWIN__)
  #ifdef RIFT_CRYPTO_BUILD_DLL
    #define RIFT_CRYPTO_API __declspec(dllexport)
  #else
    #define RIFT_CRYPTO_API __declspec(dllimport)
  #endif
#else
  #define RIFT_CRYPTO_API
#endif

namespace rift::crypto {

RIFT_CRYPTO_API std::string make_digest_hex(uint32_t crc32, uint64_t fnv1a, uint32_t djb2);
RIFT_CRYPTO_API bool verify_hex_equal(const std::string& actual_hex, const std::string& expected_hex);

} // namespace rift::crypto
