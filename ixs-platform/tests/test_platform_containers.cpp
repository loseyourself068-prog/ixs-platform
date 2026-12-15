#include "ixs/platform_sync.hpp"
#include "ixs/native_containers.hpp"
#include "ixs/arch_x86_64.hpp"
#include "ixs/arch_arm64.hpp"
#include "ixs/arch_riscv64.hpp"
#include "ixs/format.hpp"
#include "izs64/platform_sync.h"
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
using namespace ixs;
static void be16(std::vector<std::byte>&b,std::uint16_t v){b.push_back(std::byte(v>>8));b.push_back(std::byte(v));}
static void be32(std::vector<std::byte>&b,std::uint32_t v){for(int i=3;i>=0;--i)b.push_back(std::byte(v>>(i*8)));}
static void be64(std::vector<std::byte>&b,std::uint64_t v){for(int i=7;i>=0;--i)b.push_back(std::byte(v>>(i*8)));}
int main(){
 static_assert(x86_64::architecture_id==1 && arm64::architecture_id==2 && riscv64::architecture_id==3);
 static_assert(x86_64::minimum_page_alignment==4096 && arm64::minimum_page_alignment==4096 && riscv64::minimum_page_alignment==4096);
 platform::Snapshot s; s.form_factor=platform::FormFactor::Foldable;s.architecture=2;s.runtime_abi=3;s.capabilities=platform::Touch|platform::Keyboard|platform::MultiDisplay;s.platform_id="test-fold";s.displays={{1768,2208,120000,1000,0},{832,2268,120000,1000,0}};
 assert(platform::validate_snapshot(s));auto a=platform::recommend_adaptation(s);assert(a.layout==platform::LayoutClass::Medium&&a.input==platform::InputProfile::Hybrid&&a.multi_window);
 platform::TargetPolicy p;p.allowed_form_factors=1ull<<(static_cast<unsigned>(platform::FormFactor::Foldable)-1);p.minimum_abi=2;p.maximum_abi=4;assert(platform::validate_target(s,p).compatible);p.denied_capabilities=platform::Camera;assert(platform::validate_target(s,p).compatible);p.denied_capabilities=platform::Touch;assert(!platform::validate_target(s,p).compatible);
 std::vector<std::byte> b;for(char c:std::array<char,8>{'I','C','Z','P','K','G','1',0})b.push_back(std::byte(c));be16(b,1);be16(b,1);be32(b,1);be64(b,2);be64(b,3);b.insert(b.end(),{std::byte{'{'},std::byte{'}'},std::byte{1},std::byte{2},std::byte{3}});
 auto env=containers::inspect_envelope(b,containers::Kind::Icz);assert(env&&env.value().manifest.size()==2&&env.value().payload.size()==3);
 auto bad=b;bad[31]=std::byte{9};assert(!containers::inspect_envelope(bad,containers::Kind::Icz));assert(!containers::inspect_envelope(b,containers::Kind::Iys));
 b.pop_back();assert(!containers::inspect_envelope(b,containers::Kind::Icz));
 // Public IZS64 bridge: provider publishes a validated platform snapshot.
 izs_platform_context_t ctx=0;assert(izs_platform_context_create(&ctx)==IZS_PLATFORM_OK);
 izs_platform_info pi{};pi.struct_size=sizeof(pi);pi.version=1;pi.runtime_abi=3;pi.form_factor=IZS_PLATFORM_FOLDABLE;pi.architecture=2;pi.display_count=2;pi.capability_bits=platform::Touch|platform::Keyboard|platform::MultiDisplay;std::memcpy(pi.platform_id,"test-fold",10);
 izs_display_info di[2]{};for(unsigned i=0;i<2;++i)di[i].struct_size=sizeof(izs_display_info);di[0].display_index=0;di[0].width_px=1768;di[0].height_px=2208;di[0].refresh_millihz=120000;di[0].scale_milli=1000;di[1]=di[0];di[1].display_index=1;di[1].width_px=832;di[1].height_px=2268;
 assert(izs_platform_context_update_snapshot(ctx,&pi,di,2)==IZS_PLATFORM_OK);
 izs_platform_adaptation ia{};ia.struct_size=sizeof(ia);assert(izs_platform_sync(ctx,&ia)==IZS_PLATFORM_OK);assert(ia.form_factor==IZS_PLATFORM_FOLDABLE&&ia.input_profile==3&&ia.window_mode==2);
 uint8_t compatible=0;assert(izs_platform_validate_target(ctx,nullptr,&compatible)==IZS_PLATFORM_OK&&compatible==1);
 izs_data_buffer report{};assert(izs_platform_get_compatibility_report(ctx,nullptr,&report)==IZS_PLATFORM_OK);assert(report.size>0&&std::string(static_cast<const char*>(report.data),report.size).find("compatible")!=std::string::npos);izs_data_buffer_release(&report);assert(report.data==nullptr&&report.size==0);
 izs_platform_info detected{};detected.struct_size=sizeof(detected);assert(izs_platform_detect(ctx,&detected)==IZS_PLATFORM_OK&&detected.runtime_abi==3&&detected.form_factor==IZS_PLATFORM_FOLDABLE);
 assert(izs_platform_context_destroy(ctx)==IZS_PLATFORM_OK);
 // End-to-end native container validation using minimal canonical manifests.
 const std::string empty_sha="e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855";
 auto write_fixture=[&](const std::string& path,const std::string& magic,uint16_t mode,uint32_t count,const std::string& manifest){std::vector<std::byte> bytes;for(char c:magic)bytes.push_back(std::byte(static_cast<unsigned char>(c)));be16(bytes,1);be16(bytes,mode);be32(bytes,count);be64(bytes,manifest.size());be64(bytes,0);for(char c:manifest)bytes.push_back(std::byte(static_cast<unsigned char>(c)));std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(bytes.data()),static_cast<std::streamsize>(bytes.size()));};
 const auto temp=std::filesystem::temp_directory_path();const auto icz=temp/"ixs-native-test.icz";const auto iys=temp/"ixs-native-test.iys";
 write_fixture(icz.string(),std::string("ICZPKG1\0",8),1,1,"{\"format\":\"ICZ\",\"version\":1,\"mode\":\"LUFC\",\"chunk_size\":65536,\"entries\":[{\"path\":\"empty.bin\",\"kind\":\"file\",\"size\":0,\"sha256\":\""+empty_sha+"\",\"chunks\":[]}]}");
 assert(containers::verify_file(icz,containers::Kind::Icz));
 write_fixture(iys.string(),std::string("IYSAPP1\0",8),0,1,"{\"format\":\"IYS\",\"version\":1,\"application\":{\"id\":\"org.test.app\",\"name\":\"Test\",\"version\":\"1.0\",\"entry\":\"main\"},\"architectures\":[\"x86_64\"],\"dependencies\":[],\"metadata\":{},\"sections\":[{\"kind\":\"code\",\"architecture\":\"x86_64\",\"name\":\"main\",\"blob\":{\"offset\":0,\"stored\":0,\"size\":0,\"codec\":\"raw\",\"sha256\":\""+empty_sha+"\"}}]}");
 assert(containers::verify_file(iys,containers::Kind::Iys));std::filesystem::remove(icz);std::filesystem::remove(iys);
 const auto work=temp/"ixs-native-pack-test";std::filesystem::remove_all(work);std::filesystem::create_directories(work/"src"/"nested");
 {std::ofstream f(work/"src"/"nested"/"one.txt",std::ios::binary);f<<"native ICZ writer\n";}
 {std::ofstream f(work/"code.bin",std::ios::binary);f<<"native IYS code";}
 {std::ofstream f(work/"icon.dat",std::ios::binary);f<<"resource-data";}
 const auto packed=work/"packed.icz";assert(containers::pack_icz_directory(work/"src",packed,containers::IczMode::Ncom));assert(containers::verify_file(packed,containers::Kind::Icz));assert(containers::extract_file(packed,containers::Kind::Icz,work/"icz-out"));const auto packed_lufc=work/"packed-lufc.icz";assert(containers::pack_icz_directory(work/"src",packed_lufc,containers::IczMode::Lufc));assert(containers::verify_file(packed_lufc,containers::Kind::Icz));
 containers::IysBuildSpec spec;spec.application_id="org.test.native";spec.name="Native Test";spec.version="1.0";spec.slices={{"x86_64",work/"code.bin"},{"arm64",work/"code.bin"}};spec.resources={{"assets/icon.dat",work/"icon.dat"}};const auto app=work/"app.iys";assert(containers::pack_iys(spec,app));assert(containers::verify_file(app,containers::Kind::Iys));auto selected=containers::select_iys_code_slice(app,"arm64");assert(selected&&selected.value().size()==15);assert(!containers::select_iys_code_slice(app,"riscv32"));assert(containers::extract_file(app,containers::Kind::Iys,work/"iys-out"));
 assert(std::filesystem::file_size(work/"icz-out"/"nested"/"one.txt")==18);assert(std::filesystem::file_size(work/"iys-out"/"assets"/"icon.dat")==13);
#if !defined(_WIN32)
 // A pre-planted directory symlink must never redirect extracted files outside the destination.
 std::filesystem::create_directories(work/"outside");
 std::filesystem::create_directories(work/"symlink-out");
 std::filesystem::create_directory_symlink(work/"outside",work/"symlink-out"/"assets");
 assert(!containers::extract_file(app,containers::Kind::Iys,work/"symlink-out"));
 assert(!std::filesystem::exists(work/"outside"/"icon.dat"));
#endif
 std::filesystem::remove_all(work);

}
