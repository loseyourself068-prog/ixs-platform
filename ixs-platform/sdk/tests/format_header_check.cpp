#include <icz/icz.h>
#include <iys/iys.h>

#include <type_traits>

static_assert(std::is_enum<icz_mode>::value, "ICZ mode must be an enum");
static_assert(std::is_enum<iys_architecture>::value, "IYS architecture must be an enum");

int main() {
    icz_package_info package_info{};
    iys_file_info application_info{};
    package_info.struct_size = static_cast<uint32_t>(sizeof(package_info));
    package_info.mode = ICZ_MODE_NCOM;
    application_info.struct_size = static_cast<uint32_t>(sizeof(application_info));
    application_info.format_version = IYS_FORMAT_VERSION;
    return package_info.mode == ICZ_MODE_NCOM &&
           application_info.format_version == IYS_FORMAT_VERSION ? 0 : 1;
}
