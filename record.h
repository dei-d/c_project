#ifndef RECORD_H
#define RECORD_H
#define MAX_RECORDS 100
extern int current_id;  

//deta
typedef struct {
    int id;
    char name[30];
    int age;
    int is_active;
} Record;

int load_records(Record records[]);
void save_records(Record records[], int count);

void show_menue(int menue);
int get_max_id(Record records[], int record_count);
int generate_id();
int search_id(Record records[MAX_RECORDS], int record_cnt, int target_id);
void add_record(Record records[MAX_RECORDS], int* record_cnt);
void show_records(Record records[MAX_RECORDS], int record_cnt);
void search_record(Record records[MAX_RECORDS], int record_cnt);
void update_record(Record records[MAX_RECORDS], int record_cnt);
void delete_record(Record records[MAX_RECORDS], int record_cnt);

#endif