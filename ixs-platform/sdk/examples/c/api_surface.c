#include <izs64/izs64.h>

/* Header/ABI-surface example only. The declared service functions are not
 * implemented by this host toolkit, so this example intentionally does not
 * call them or imply that an IZS64 runtime is available. */
int main(void) {
    izs_data_value value = {0};
    value.type = IZS_DATA_UINT64;
    value.as.uint64_value = 42;
    return value.as.uint64_value == 42 ? 0 : 1;
}
