#include <stdio.h>
#include "record.h"
#define MAX_RECORDS 100
int current_id = 0;

//main
int main() {
    int option;
    int record_cnt=0;
    Record records[MAX_RECORDS];
    record_cnt = load_records(records);  //record_cnt = recordsの末尾の空のindx
    current_id = get_max_id(records, record_cnt);

    while(1) {
        show_menue(-1);
        scanf("%d", &option);

        switch(option) {
            case 1: add_record(records, &record_cnt);   break;
            case 2: show_records(records, record_cnt);   break;
            case 3: search_record(records, record_cnt);   break;
            case 4: update_record(records, record_cnt);   break;
            case 5: delete_record(records, record_cnt);   break;
        }
        if(option == 0)
            break;
    }

    save_records(records, record_cnt);
    return 0;
}