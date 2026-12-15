#include <izs64/izs64.h>
int main(void) {
    izs_data_value value = {0};
    izs_data_buffer buffer = {0};
    izs_db_value db_value = {0};
    value.type = IZS_DATA_BOOL;
    value.as.boolean_value = 1;
    (void)buffer;
    (void)db_value;
    izs_cv_item_t cv_item = 0;
    izs_pub_project_t pub_project = 0;
    izs_db_database_t db = 0;
    (void)cv_item; (void)pub_project; (void)db;
    return value.as.boolean_value ? 0 : 1;
}
