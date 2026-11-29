#include "rift_xml.hpp"
#include <sstream>

namespace rift::xml {

std::string escape_xml(const std::string& raw) {
    std::string out;
    out.reserve(raw.size() + 16);
    for (char c : raw) {
        switch (c) {
            case '&':  out += "&amp;"; break;
            case '<':  out += "&lt;"; break;
            case '>':  out += "&gt;"; break;
            case '"':  out += "&quot;"; break;
            case '\'': out += "&apos;"; break;
            default:   out.push_back(c); break;
        }
    }
    return out;
}

std::string build_xml_report(const XmlReportData& d) {
    std::ostringstream oss;
    oss << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        << "<riftHashReport tag=\"" << escape_xml(d.tag) << "\" company=\"" << escape_xml(d.company) << "\">\n"
        << "  <source>" << escape_xml(d.source) << "</source>\n"
        << "  <bytes>" << d.bytes << "</bytes>\n"
        << "  <crc32>" << escape_xml(d.crc32) << "</crc32>\n"
        << "  <fnv1a_64>" << escape_xml(d.fnv1a_64) << "</fnv1a_64>\n"
        << "  <djb2>" << escape_xml(d.djb2) << "</djb2>\n"
        << "  <riftDigest>" << escape_xml(d.digest) << "</riftDigest>\n"
        << "  <elapsedMs>" << d.elapsed_ms << "</elapsedMs>\n"
        << "</riftHashReport>\n";
    return oss.str();
}

} // namespace rift::xml
