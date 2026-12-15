#include <izs64/izs64.h>
#include <type_traits>
static_assert(std::is_standard_layout_v<izs_data_value>);
static_assert(std::is_standard_layout_v<izs_http_request_options>);
static_assert(sizeof(izs_cv_item_t) == sizeof(uint64_t));
static_assert(sizeof(izs_pub_project_t) == sizeof(uint64_t));
static_assert(sizeof(izs_db_database_t) == sizeof(uint64_t));
int main() { return IZS_DATA_UINT64 == 3 ? 0 : 1; }
