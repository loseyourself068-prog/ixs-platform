#include <izs64/izs64.h>

int main(void) {
    izs_data_value value = {0};
    value.type = IZS_DATA_INT64;
    value.as.int64_value = 64;
    return value.as.int64_value == 64 ? 0 : 1;
}
