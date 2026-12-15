#include <icz/icz.h>
#include <iys/iys.h>

int main(void) {
    icz_package_info package_info = {0};
    iys_file_info application_info = {0};
    package_info.struct_size = (uint32_t)sizeof(package_info);
    package_info.mode = ICZ_MODE_LUFC;
    application_info.struct_size = (uint32_t)sizeof(application_info);
    application_info.format_version = IYS_FORMAT_VERSION;
    return (package_info.mode == ICZ_MODE_LUFC &&
            application_info.format_version == IYS_FORMAT_VERSION) ? 0 : 1;
}
