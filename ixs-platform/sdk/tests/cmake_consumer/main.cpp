#include <ixs/native_containers.hpp>
#include <izs64/izs64.h>

int main() {
    ixs::containers::IysBuildSpec package{};
    return package.slices.empty() ? 0 : 1;
}
