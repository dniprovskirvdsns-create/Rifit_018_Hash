#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

#if defined(_WIN32) || defined(__CYGWIN__)
  #ifdef RIFT_B64_BUILD_DLL
    #define RIFT_B64_API __declspec(dllexport)
  #else
    #define RIFT_B64_API __declspec(dllimport)
  #endif
#else
  #define RIFT_B64_API
#endif

namespace rift::b64 {

RIFT_B64_API std::string encode_base64(const uint8_t* data, size_t len);
RIFT_B64_API std::string decode_base64_text(const std::string& b64_str);

} // namespace rift::b64
