#pragma once
#include <string>

#if defined(_WIN32) || defined(__CYGWIN__)
  #ifdef RIFT_AUDIT_BUILD_DLL
    #define RIFT_AUDIT_API __declspec(dllexport)
  #else
    #define RIFT_AUDIT_API __declspec(dllimport)
  #endif
#else
  #define RIFT_AUDIT_API
#endif

namespace rift::audit {

RIFT_AUDIT_API bool write_audit_line(const std::string& log_path, const std::string& entry);

} // namespace rift::audit
