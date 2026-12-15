#include "ixs/builder.hpp"
#include "ixs/checked_math.hpp"
#include "ixs/imports.hpp"
#include "ixs/runtime.hpp"
#include "ixs/relocation.hpp"
#include "ixs/mapped_image.hpp"
#include "ixs/file_io.hpp"
#include "ixs/inspect.hpp"
#include "ixs/terminal.hpp"
#include "ixs/policy.hpp"
#include <filesystem>
#include "ixs/security.hpp"
#include "ixs/widget.hpp"
#include "ixs/widget_runtime.hpp"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>
#include <string_view>
using namespace ixs;
static void terminal_escape_test(){
    const std::string hostile = "safe\x1B[2J\x07\r\n\t\x7F\xC2\x9B\\tail";
    const auto escaped = escape_terminal(hostile);
    assert(escaped.find("\\x1B") != std::string::npos);
    assert(escaped.find("\\x07") != std::string::npos);
    assert(escaped.find("\\x0D\\x0A\\x09") != std::string::npos);
    assert(escaped.find("\\x7F") != std::string::npos);
    assert(escaped.find("\\xC2\\x9B") != std::string::npos);
    assert(escaped.find("\\\\tail") != std::string::npos);
    for (const unsigned char byte : escaped) assert(byte >= 0x20U && byte <= 0x7EU);
}
static BuildSpec sample_spec(){BuildSpec s;s.architecture=Architecture::RISCV64;s.entry=0x1000;s.image_base=0x1000;s.build_id=42;s.manifest="name=Sample\nversion=1.0\n";BuildSection t;t.name=".text";t.type=1;t.flags=bits(SectionFlag::Read)|bits(SectionFlag::Execute);t.virtual_address=0x1000;t.memory_size=4;t.data={std::byte{0x13},std::byte{0},std::byte{0},std::byte{0}};s.sections.push_back(t);return s;}
static void io_test(){
    const auto path=std::filesystem::temp_directory_path()/"ixs-io-test.bin";
    const std::vector<std::byte> content{std::byte{1},std::byte{2},std::byte{3}};
    auto written=write_binary_file(path,content,true); assert(written);
    auto loaded=read_binary_file(path); assert(loaded&&loaded.value()==content);
    assert(!write_binary_file(path,content,false));
    FileLimits tiny; tiny.maximum_bytes=2; assert(!read_binary_file(path,tiny));
    std::error_code ec; std::filesystem::remove(path,ec);
    const auto empty=std::filesystem::temp_directory_path()/"ixs-io-empty.bin";
    assert(write_binary_file(empty,{},true)); assert(!read_binary_file(empty));
    FileLimits allow; allow.allow_empty=true; auto zero=read_binary_file(empty,allow); assert(zero&&zero.value().empty());
    std::filesystem::remove(empty,ec);
}
static void imports_test(){
    SymbolResolver resolver;
    assert(resolver.add({"paint",0x1000,7,1}));
    assert(resolver.add({"paint",0x2000,7,3}));
    assert(!resolver.add({"paint",0x2000,7,3}));
    assert(resolver.size()==2);
    auto best=resolver.resolve(fnv1a64("paint"),7,2); assert(best&&best->address==0x2000);
    std::vector<Import> imports{
        {fnv1a64("paint"),7,bits(ImportFlag::Required),2},
        {fnv1a64("optional"),7,bits(ImportFlag::Optional),1},
        {fnv1a64("weak"),7,bits(ImportFlag::Weak),1}};
    auto resolved=resolve_imports(imports,resolver); assert(resolved&&resolved.value().size()==3);
    assert(resolved.value()[0].resolved&&resolved.value()[0].address==0x2000);
    assert(!resolved.value()[1].resolved&&resolved.value()[1].address==0);
    assert(!resolved.value()[2].resolved&&resolved.value()[2].weak);
    imports[0].name_hash=fnv1a64("missing"); assert(!resolve_imports(imports,resolver));
    imports[0].flags=bits(ImportFlag::Required)|bits(ImportFlag::Weak);
    assert(!resolve_imports(imports,resolver));
    resolver.clear(); assert(resolver.size()==0);
}
static void manifest_test(){
    Manifest m; assert(m.set("version","2")); assert(m.set("enabled","true"));
    assert(m.set("name","IXS")); assert(m.contains("name"));
    assert(m.get_u64("version").value()==2); assert(m.get_bool("enabled").value());
    assert(!m.get_u64("name")); assert(!m.get_bool("missing"));
    assert(m.set("version","3")); assert(m.get_u64("version").value()==3);
    auto bytes=serialize_manifest(m); assert(bytes);
    Header h; h.manifest_offset=0; h.manifest_size=static_cast<std::uint32_t>(bytes.value().size());
    // Parsing uses a real image-relative offset, so prepend the fixed header area.
    std::vector<std::byte> file(kHeaderSize,std::byte{0}); file.insert(file.end(),bytes.value().begin(),bytes.value().end());
    h.manifest_offset=kHeaderSize; auto parsed=parse_manifest(file,h); assert(parsed&&parsed.value().get("name")=="IXS");
    assert(m.erase("name")&&!m.contains("name")); assert(!m.erase("absent"));
    assert(!m.set("bad=key","value")); assert(!m.set("key","line\nbreak"));
    assert(!serialize_manifest(m,2));
    Manifest duplicate; duplicate.entries={{"x","1"},{"x","2"}}; assert(!serialize_manifest(duplicate));
}
static void format_test(){
    auto s=sample_spec();s.imports.push_back({fnv1a64("display"),1,bits(ImportFlag::Required),2});
    auto built=build_image(s);assert(built);
    auto p=parse_image(built.value());assert(p&&p.value().header.architecture==Architecture::RISCV64&&p.value().imports.size()==1);
    assert(p.value().header.build_id==s.build_id);
    ByteReader header_reader(built.value());
    assert(header_reader.u32(76).value()==0);
    assert(header_reader.u64(80).value()==s.build_id);
    for(std::size_t i=88;i<kHeaderSize;++i)assert(header_reader.u8(i).value()==0);
    auto bad_reserved=built.value();bad_reserved[76]=std::byte{1};assert(!parse_image(bad_reserved));
    bad_reserved=built.value();bad_reserved[88]=std::byte{1};assert(!parse_image(bad_reserved));
    auto bad_crc=built.value();bad_crc[72]^=std::byte{1};
    assert(parse_image(bad_crc));assert(!verify_image(bad_crc));
    assert(fnv1a64("hello")!=0);assert(checked_add(10,20).value()==30);assert(!checked_add(UINT64_MAX,1));assert(range_inside(4,4,8)&&!range_inside(7,2,8));
    s.imports.push_back(s.imports.front());assert(!build_image(s));s.imports.clear();s.imports.push_back({fnv1a64("bad"),1,0,1});assert(!build_image(s));
}
static void builder_test(){auto s=sample_spec();auto b=build_image(s);assert(b&&b.value().size()>kHeaderSize);auto p=parse_image(b.value());assert(p&&p.value().sections.size()==1);s.sections[0].flags|=bits(SectionFlag::Write);assert(!build_image(s));}
static void security_test(){auto b=build_image(sample_spec());assert(b);auto key=ed25519_generate_keypair();assert(key);auto wrong=ed25519_generate_keypair();assert(wrong);assert(!sign_image(b.value(),key.value().private_key,wrong.value().public_key));auto signed_b=sign_image(b.value(),key.value().private_key,key.value().public_key);assert(signed_b);std::vector<std::array<std::byte,32>> trusted{key.value().public_key};auto report=verify_image(signed_b.value(),trusted);assert(report&&report.value().signature_trusted);auto tampered=signed_b.value();tampered.back()^=std::byte{1};auto bad=verify_image(tampered,trusted);assert(bad&&!bad.value().signature_trusted);}
static void widget_test(){auto m=parse_widget_manifest("id=clock.widget\nname=Clock\nversion=1.0\nentry=main.ixs\nmemory=1024\npermission=ui\n");assert(m);WidgetPolicy p;p.allowed_permissions={"ui"};p.max_memory_bytes=2048;assert(validate_widget_policy(m.value(),p));WidgetRegistry r(p);assert(r.add(m.value())&&r.find("clock.widget")&&r.remove("clock.widget"));assert(!parse_widget_manifest("id=bad\nname=Bad\nversion=1\nentry=../escape\n"));p.max_memory_bytes=512;assert(!validate_widget_policy(m.value(),p));widget::EventQueue q(1);assert(q.push({1,1,0,0,0}));assert(!q.push({2,1,0,0,0}));widget::Event e;assert(q.pop(e)&&e.type==1);widget::Canvas c(32,32);assert(c.clear({0,0,0,255}));assert(c.fill({2,2,8,8},{1,2,3,255}));assert(c.outline({1,1,10,10},{255,255,255,255}));assert(c.pixels().size()==4096);std::vector<widget::Node> nodes{{1,{0,0,10,10},"button","OK",true},{2,{2,2,4,4},"button","Top",true},{3,{20,20,5,5},"label","Text",false}};assert(widget::validate_tree(nodes));assert(widget::hit_test(nodes,3,3).value()==2);assert(widget::hit_test(nodes,1,1).value()==1);assert(!widget::hit_test(nodes,15,15));auto order=widget::focus_order(nodes);assert(order.size()==2&&order[0]==1&&order[1]==2);assert(widget::next_focus(nodes,1,1).value()==2);assert(widget::next_focus(nodes,1,-1).value()==2);assert(widget::next_focus(nodes,999,1).value()==1);assert(!widget::next_focus(nodes,1,0));auto horizontal=widget::distribute({0,0,101,20},std::array<widget::LayoutItem,2>{{{10,1},{11,2}}},widget::Axis::Horizontal,1);assert(horizontal&&horizontal.value().size()==2);assert(horizontal.value()[0].width+horizontal.value()[1].width+1==101);auto vertical=widget::distribute({0,0,20,60},std::array<widget::LayoutItem,3>{{{1,1},{2,1},{3,1}}},widget::Axis::Vertical,2);assert(vertical&&vertical.value()[2].y+vertical.value()[2].height==60);assert(!widget::distribute({0,0,10,10},std::array<widget::LayoutItem,2>{{{1,1},{2,1}}},widget::Axis::Horizontal,20));widget::Storage store(12);assert(store.set("a",{std::byte{1},std::byte{2}}));assert(store.used()==3);assert(store.get("a")->size()==2);assert(!store.set("large",std::vector<std::byte>(20)));assert(store.set("a",{std::byte{3}}));assert(store.used()==2);assert(store.erase("a")&&store.used()==0);assert(!store.erase("a"));widget::ResourceBundle resources;assert(resources.add("icon.bin",{std::byte{1},std::byte{2}}));assert(resources.add("font.bin",{std::byte{3}}));assert(!resources.add("../escape",{}));auto packed=resources.serialize();assert(packed);auto unpacked=widget::ResourceBundle::parse(packed.value());assert(unpacked&&unpacked.value().size()==2);assert(unpacked.value().find("icon.bin")->size()==2);auto corrupt=packed.value();corrupt[9]^=std::byte{1};assert(!widget::ResourceBundle::parse(corrupt));assert(!resources.serialize(10));nodes.push_back(nodes[0]);assert(!widget::validate_tree(nodes));nodes.pop_back();nodes[0].bounds.x=INT32_MAX;nodes[0].bounds.width=10;assert(!widget::validate_tree(nodes));}
static void runtime_test(){
    auto spec=sample_spec();spec.flags=0;
    auto bytes=build_image(spec).value();
    auto p=parse_image(bytes);assert(p);
    auto verification=verify_image(bytes);assert(verification);
    ImagePolicy policy;
    assert(validate_image_policy(p.value(),&verification.value(),policy));
    policy.maximum_memory_size=1;
    assert(!validate_image_policy(p.value(),&verification.value(),policy));
    policy.maximum_memory_size=1024;policy.require_pie=true;
    assert(!validate_image_policy(p.value(),&verification.value(),policy));
    policy.require_pie=false;policy.require_signature=true;
    assert(!validate_image_policy(p.value(),&verification.value(),policy));
    policy.require_signature=false;policy.require_trusted_signature=true;
    assert(!validate_image_policy(p.value(),&verification.value(),policy));
    policy.require_trusted_signature=false;policy.allowed_architectures={Architecture::ARM64};
    assert(!validate_image_policy(p.value(),&verification.value(),policy));
    HostCapabilities host{Architecture::RISCV64,1,1,true,false};
    assert(check_compatibility(p.value().header,host).compatible);
    host.architecture=Architecture::X86_64;
    assert(!check_compatibility(p.value().header,host).compatible);

    PrepareOptions options;
    options.host.architecture=Architecture::RISCV64;
    auto prepared=prepare_image(bytes,options);
    assert(prepared);
    assert(prepared.value().verification.structure_ok);
    assert(prepared.value().compatibility.compatible);
    assert(prepared.value().mapped.entry==0x1000);
    options.host.architecture=Architecture::ARM64;
    assert(!prepare_image(bytes,options));
    options.host.architecture=Architecture::RISCV64;
    options.policy.require_signature=true;
    assert(!prepare_image(bytes,options));
    options.policy.require_signature=false;
    options.mapping.maximum_image_size=4096;
    assert(!prepare_image(bytes,options));
}
static void relocation_test(){
    std::vector<Relocation> relocs{{8,0x1234,RelocationKind::Absolute64,0},
                                   {24,40,RelocationKind::Relative32,0}};
    auto encoded=serialize_relocations(relocs); assert(encoded&&encoded.value().size()==2*kRelocationRecordSize);
    auto parsed=parse_relocations(encoded.value(),0,2,64); assert(parsed&&parsed.value().size()==2);
    std::vector<std::byte> image(64);
    assert(apply_relocations(image,parsed.value(),0x500000,0x400000,Architecture::X86_64));
    ByteReader reader(image);
    assert(reader.u64(8).value()==0x501234);
    assert(reader.u32(24).value()==16);
    auto overlap=relocs; overlap[1].offset=12; assert(!serialize_relocations(overlap));
    auto bad=parse_relocations(encoded.value(),0,2,25); assert(!bad);
    std::vector<Relocation> overflow{{0,INT64_MAX,RelocationKind::Absolute32,0}};
    assert(!apply_relocations(image,overflow,UINT64_MAX,0,Architecture::ARM64));
    std::vector<Relocation> unsupported{{0,1,static_cast<RelocationKind>(99),0}};
    assert(!apply_relocations(image,unsupported,0,0,Architecture::RISCV64));
    // The generic data-relocation subset has identical byte semantics on all
    // declared architectures. This does not imply instruction-relocation ABI.
    for (const auto architecture : {Architecture::X86_64, Architecture::ARM64,
                                    Architecture::RISCV64}) {
        std::vector<std::byte> target(64);
        assert(apply_relocations(target, relocs, 0x500000, 0x400000, architecture));
        ByteReader check(target);
        assert(check.u64(8).value() == 0x501234);
        assert(check.u32(24).value() == 16);
    }
    auto unchanged = image;
    std::vector<Relocation> late_overflow{{0, 1, RelocationKind::Absolute64, 0},
        {16, INT64_MAX, RelocationKind::Absolute32, 0}};
    assert(!apply_relocations(image, late_overflow, UINT64_MAX, 0, Architecture::X86_64));
    assert(image == unchanged); // failure is atomic
    auto spec=sample_spec(); auto file=build_image(spec); assert(file);
    auto parsed_image=parse_image(file.value()); assert(parsed_image);
    auto json=describe_image_json(parsed_image.value()); assert(json.find("\"architecture\":\"riscv64\"")!=std::string::npos);
    VerificationReport report; report.structure_ok=true; report.notes={"safe\nmessage"};
    auto report_json=describe_report_json(report); assert(report_json.find("safe\\nmessage")!=std::string::npos);
    auto mapped=materialize_image(file.value(),parsed_image.value()); assert(mapped);
    assert(mapped.value().entry==0x1000 && mapped.value().bytes.size()==8192);
    MappingLimits tiny; tiny.maximum_image_size=4096;
    assert(!materialize_image(file.value(),parsed_image.value(),tiny));
    spec.sections[0].flags|=bits(SectionFlag::Write);
    auto writable_exec=build_image(spec); assert(!writable_exec);
}
static void malformed_test(){auto b=build_image(sample_spec());assert(b);auto bad=b.value();bad[0]=std::byte{'X'};assert(!parse_image(bad));bad=b.value();bad[72]^=std::byte{1};auto report=verify_image(bad);assert(!report);bad=b.value();bad[96+12]=std::byte{7};assert(!parse_image(bad));bad=b.value();bad[96+16]=std::byte{96};assert(!parse_image(bad));auto s=sample_spec();s.manifest="dup=one\ndup=two\n";assert(!build_image(s));}
int main(int argc,char** argv){if(argc!=2)return 2;const std::string_view t=argv[1];if(t=="terminal")terminal_escape_test();else if(t=="io")io_test();else if(t=="manifest")manifest_test();else if(t=="imports")imports_test();else if(t=="format")format_test();else if(t=="builder")builder_test();else if(t=="security")security_test();else if(t=="widget")widget_test();else if(t=="runtime")runtime_test();else if(t=="malformed")malformed_test();else if(t=="relocation")relocation_test();else return 2;std::cout<<t<<" tests passed\n";}
