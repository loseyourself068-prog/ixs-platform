#include "ixs/widget.hpp"
#include <algorithm>
#include <cctype>
#include <charconv>
#include <set>
namespace ixs {
namespace {
std::string trim_widget(std::string s) {
    auto ws=[](unsigned char c){return std::isspace(c)!=0;};
    while(!s.empty()&&ws(static_cast<unsigned char>(s.front()))) s.erase(s.begin());
    while(!s.empty()&&ws(static_cast<unsigned char>(s.back()))) s.pop_back();
    return s;
}
}
Result<WidgetManifest> parse_widget_manifest(std::string_view text) {
    if(text.size()>64U*1024U)return make_error(ErrorCode::InvalidManifest,"Widget manifest exceeds 64 KiB");
    WidgetManifest out; std::size_t pos=0;std::set<std::string> seen;
    while(pos<text.size()) {
        auto end=text.find('\n',pos); if(end==std::string_view::npos) end=text.size();
        auto line=trim_widget(std::string(text.substr(pos,end-pos)));
        const auto line_pos=pos;pos=end+1;
        if(line.empty() || line[0]=='#') continue;
        auto eq=line.find('=');
        if(eq==std::string::npos)return make_error(ErrorCode::InvalidManifest,"Widget manifest line has no '='",line_pos);
        auto key=trim_widget(line.substr(0,eq));auto value=trim_widget(line.substr(eq+1));
        if(key.empty()||value.empty())return make_error(ErrorCode::InvalidManifest,"Widget manifest keys and values cannot be empty",line_pos);
        if(key!="permission"&&!seen.insert(key).second)return make_error(ErrorCode::InvalidManifest,"Duplicate widget manifest key: "+key,line_pos);
        if(key=="permission")out.permissions.insert(value);
        else if(key=="id")out.id=value;
        else if(key=="name")out.name=value;
        else if(key=="version")out.version=value;
        else if(key=="entry")out.entry=value;
        else if(key=="memory"){
            std::uint64_t amount{};auto first=value.data(),last=value.data()+value.size();auto parsed=std::from_chars(first,last,amount);
            if(parsed.ec!=std::errc{}||parsed.ptr!=last)return make_error(ErrorCode::InvalidManifest,"Widget memory must be a decimal byte count",line_pos);
            out.memory_bytes=amount;
        } else out.metadata.emplace(std::move(key),std::move(value));
    }
    if(out.id.empty() || out.name.empty() || out.version.empty() || out.entry.empty())return make_error(ErrorCode::InvalidManifest,"Widget requires id, name, version and entry");
    if(out.id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")!=std::string::npos)return make_error(ErrorCode::InvalidManifest,"Widget id contains invalid characters");
    if(out.name.size()>256||out.version.size()>64)return make_error(ErrorCode::InvalidManifest,"Widget name or version is too long");
    if(out.entry.size()>240||out.entry.front()=='/'||out.entry.front()=='\\'||out.entry.find("..")!=std::string::npos||out.entry.find(':')!=std::string::npos||out.entry.find('\\')!=std::string::npos)return make_error(ErrorCode::InvalidManifest,"Widget entry path is not a safe relative path");
    for(const auto& permission:out.permissions)if(permission.size()>64||permission.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")!=std::string::npos)return make_error(ErrorCode::InvalidManifest,"Invalid widget permission name");
    return out;
}
}
