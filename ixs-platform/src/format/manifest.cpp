#include "ixs/format.hpp"
#include "ixs/checked_math.hpp"
#include <algorithm>
#include <cctype>
#include <charconv>
#include <limits>
#include <set>

namespace ixs {
namespace {
bool valid_utf8(std::string_view text) noexcept {
    const auto* data = reinterpret_cast<const unsigned char*>(text.data());
    std::size_t i = 0;
    while (i < text.size()) {
        const unsigned char c = data[i];
        if (c <= 0x7fU) {
            if (c == 0) return false;
            ++i;
            continue;
        }
        std::uint32_t codepoint = 0;
        std::size_t continuation = 0;
        if (c >= 0xc2U && c <= 0xdfU) { codepoint = c & 0x1fU; continuation = 1; }
        else if (c >= 0xe0U && c <= 0xefU) { codepoint = c & 0x0fU; continuation = 2; }
        else if (c >= 0xf0U && c <= 0xf4U) { codepoint = c & 0x07U; continuation = 3; }
        else return false;
        if (continuation > text.size() - i - 1) return false;
        for (std::size_t j = 1; j <= continuation; ++j) {
            const unsigned char next = data[i + j];
            if ((next & 0xc0U) != 0x80U) return false;
            codepoint = (codepoint << 6U) | (next & 0x3fU);
        }
        if ((continuation == 2 && codepoint < 0x800U) ||
            (continuation == 3 && codepoint < 0x10000U) ||
            (codepoint >= 0xd800U && codepoint <= 0xdfffU) ||
            codepoint > 0x10ffffU) return false;
        i += continuation + 1;
    }
    return true;
}

std::string trim(std::string s) {
    auto ws=[](unsigned char c){return std::isspace(c)!=0;};
    while(!s.empty()&&ws(static_cast<unsigned char>(s.front()))) s.erase(s.begin());
    while(!s.empty()&&ws(static_cast<unsigned char>(s.back()))) s.pop_back();
    return s;
}
}
std::string Manifest::get(const std::string& key) const {
    for(const auto& item:entries) if(item.first==key) return item.second;
    return {};
}

bool Manifest::contains(const std::string& key) const {
    return std::any_of(entries.begin(),entries.end(),[&](const auto& item){return item.first==key;});
}

Result<std::uint64_t> Manifest::get_u64(const std::string& key) const {
    for(const auto& item:entries) if(item.first==key) {
        std::uint64_t value{};
        const auto* begin=item.second.data();
        const auto* end=begin+item.second.size();
        auto parsed=std::from_chars(begin,end,value,10);
        if(parsed.ec!=std::errc{}||parsed.ptr!=end)
            return make_error(ErrorCode::InvalidManifest,"Manifest value is not an unsigned decimal integer: "+key);
        return value;
    }
    return make_error(ErrorCode::InvalidManifest,"Manifest key not found: "+key);
}

Result<bool> Manifest::get_bool(const std::string& key) const {
    for(const auto& item:entries) if(item.first==key) {
        if(item.second=="true"||item.second=="1")return true;
        if(item.second=="false"||item.second=="0")return false;
        return make_error(ErrorCode::InvalidManifest,"Manifest value is not a boolean: "+key);
    }
    return make_error(ErrorCode::InvalidManifest,"Manifest key not found: "+key);
}

Result<void> Manifest::set(std::string key,std::string value) {
    if(key.empty()||key.size()>256||value.size()>4096||
       !valid_utf8(key)||!valid_utf8(value)||
       key.find_first_of("=\r\n")!=std::string::npos||
       value.find_first_of("\r\n")!=std::string::npos)
        return make_error(ErrorCode::InvalidManifest,"Manifest key or value is invalid");
    for(auto& item:entries)if(item.first==key){item.second=std::move(value);return {};}
    if(entries.size()>=16384)return make_error(ErrorCode::InvalidManifest,"Manifest entry limit exceeded");
    entries.emplace_back(std::move(key),std::move(value));return {};
}

bool Manifest::erase(const std::string& key) {
    const auto old=entries.size();
    entries.erase(std::remove_if(entries.begin(),entries.end(),[&](const auto& item){return item.first==key;}),entries.end());
    return old!=entries.size();
}

Result<std::vector<std::byte>> serialize_manifest(const Manifest& manifest,std::size_t maximum_size) {
    std::string text;
    std::set<std::string> seen;
    for(const auto& item:manifest.entries) {
        if(item.first.empty()||item.first.size()>256||item.second.size()>4096||
           !valid_utf8(item.first)||!valid_utf8(item.second)||
           item.first.find_first_of("=\r\n")!=std::string::npos||
           item.second.find_first_of("\r\n")!=std::string::npos)
            return make_error(ErrorCode::InvalidManifest,"Manifest contains an invalid key or value");
        if(!seen.insert(item.first).second)
            return make_error(ErrorCode::InvalidManifest,"Manifest contains duplicate keys");
        const auto required=item.first.size()+item.second.size()+2;
        if(text.size()>maximum_size||required>maximum_size-text.size())
            return make_error(ErrorCode::PolicyDenied,"Serialized manifest exceeds size limit");
        text+=item.first;text+='=';text+=item.second;text+='\n';
    }
    std::vector<std::byte> bytes;bytes.reserve(text.size());
    for(char character:text)bytes.push_back(static_cast<std::byte>(static_cast<unsigned char>(character)));
    return bytes;
}

Result<Manifest> parse_manifest(std::span<const std::byte> bytes,const Header& h) {
    if(h.manifest_size==0) return Manifest{};
    if(h.manifest_offset<kHeaderSize ||
       !range_inside(h.manifest_offset,h.manifest_size,bytes.size()))
        return make_error(ErrorCode::InvalidRange,"Manifest range is invalid",h.manifest_offset);
    std::string text; text.reserve(h.manifest_size);
    for(auto b:bytes.subspan(h.manifest_offset,h.manifest_size))
        text.push_back(static_cast<char>(std::to_integer<unsigned char>(b)));
    if(!valid_utf8(text))
        return make_error(ErrorCode::InvalidManifest,"Manifest is not valid UTF-8 or contains NUL bytes");
    Manifest m; std::size_t start=0;
    while(start<text.size()) {
        auto end=text.find('\n',start);
        if(end==std::string::npos) end=text.size();
        auto line=trim(text.substr(start,end-start));
        if(!line.empty() && line[0]!='#') {
            auto eq=line.find('=');
            if(eq==std::string::npos)
                return make_error(ErrorCode::InvalidManifest,"Manifest line has no '='",start);
            auto key=trim(line.substr(0,eq)); auto value=trim(line.substr(eq+1));
            if(key.empty()) return make_error(ErrorCode::InvalidManifest,"Empty manifest key",start);
            if(key.size()>256||value.size()>4096)return make_error(ErrorCode::InvalidManifest,"Manifest key or value exceeds its limit",start);
            if(m.entries.size()>=16384)return make_error(ErrorCode::InvalidManifest,"Manifest entry limit exceeded",start);
            if(std::any_of(m.entries.begin(),m.entries.end(),[&](const auto& e){return e.first==key;}))
                return make_error(ErrorCode::InvalidManifest,"Duplicate manifest key: "+key,start);
            m.entries.emplace_back(std::move(key),std::move(value));
        }
        start=end+1;
    }
    return m;
}
}
