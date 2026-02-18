#include<stdio.h>
#include"record.h"

//file読み込み
int load_records(Record records[]) {
    FILE *fp = fopen("records.dat", "rb");
    if (fp == NULL) {
        return 0;  
    }

    int count;
    fread(&count, sizeof(int), 1, fp);
    fread(records, sizeof(Record), count, fp);

    fclose(fp);
    return count;
}
//file書き込み
void save_records(Record records[], int count) {
    FILE *fp = fopen("records.dat", "wb");
    if (fp == NULL) {
        printf("ファイルを開けませんでした\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);  // 件数保存
    fwrite(records, sizeof(Record), count, fp);

    fclose(fp);
}




//menue表示
void show_menue(int menue) {
    printf("\n\n");
    if(menue == -1) {
        printf("==================\n");
        printf("  情報管理システム\n");
        printf("==================\n");
        printf("1.新規登録\n2.一覧表示\n3.検索\n4.更新\n5.削除\n0.終了\n");
        printf("---------------------\n");
        printf("選択->");
        return;
    }
    printf("==================\n");
    switch (menue){
    case 1:
        printf("  1.新規登録\n");
        break;
    case 2:
        printf("  2.一覧表示\n");
        break;
    case 3:
        printf("  3.id検索\n");
        break;
    case 4:
        printf("  4.更新\n");
        break;
    case 5:
        printf("  5.削除\n");
        break;
    default:
        break;
    }
    printf("==================\n");
}
//前回のidの最大値を取得
int get_max_id(Record records[], int record_count) {
    int max = 0;
    for (int i = 0; i < record_count; i++) {
        if (records[i].id > max) {
            max = records[i].id;
        }
    }
    return max;
}
//id生成
int generate_id() {
    return ++current_id;  
}
//id からindx 
int change_id_indx(Record records[MAX_RECORDS], int record_cnt, int target_id) {
    int left = 0;
    int right = record_cnt - 1;
    int middle = (left + right) / 2;
    while(left <= right) {
        if(records[middle].id < target_id) {
            left = middle + 1;
            middle = (left + right) / 2;
        }else if(records[middle].id > target_id) {
            right = middle - 1;
            middle = (left + right) / 2;
        }else if(records[middle].id == target_id) {
            return middle;
        }
    }
    return -1;
}
//id check
int id_checker(Record records[MAX_RECORDS], int record_cnt, int target_id) {
    if(target_id <= 0 || records[record_cnt-1].id < target_id) {
        printf("不正なidです\n");
        return -1;
    }else {
        int target_indx = change_id_indx(records, record_cnt, target_id);
        if(records[target_indx].is_active == -1 || target_indx == -1) {
            printf("このidは使われていません\n");
            return -1;
        }
        return target_indx;
    }

}


//新規登録 
void add_record(Record records[MAX_RECORDS], int* record_cnt) {
    show_menue(1);
    printf("名前：");
    scanf("%s", records[*record_cnt].name);
    printf("年齢：");
    scanf("%d", &records[*record_cnt].age);

    records[*record_cnt].id = generate_id();
    records[*record_cnt].is_active = 1;
    (*record_cnt)++;

    while(1) {
        int a;
        printf("1.続けて登録\n0.戻る\n---------------------\n選択->");
        scanf("%d", &a);
        if(a == 1) {
            add_record(records, record_cnt);
            break;
        }else if (a == 0) break;
    }
}

//一覧表示
void show_records(Record records[MAX_RECORDS], int record_cnt) {
    show_menue(2);
    if(record_cnt == 0)
        printf("dataがありません\n");

    for(int i = 0; i < record_cnt; i++) {
        if(records[i].is_active != -1)
            printf("id:%d 名前:%s %d才\n", records[i].id, records[i].name, records[i].age);
    }
}

//検索
void search_record(Record records[MAX_RECORDS], int record_cnt) {
    show_menue(3);
    int target_id;
    printf("検索id番号：");
    scanf("%d", &target_id);
    int target_indx = id_checker(records, record_cnt, target_id);
    if(target_indx == -1) return;

    printf("id:%d 名前:%s %d才\n", records[target_indx].id, records[target_indx].name, records[target_indx].age);

    while(1) {
        int a;
        printf("1.続けて検索\n0.戻る\n---------------------\n選択->");
        scanf("%d", &a);
        if(a == 1) {
            search_record(records, record_cnt);
            break;
        }else if (a == 0) break;
    }
}

//更新
void update_record(Record records[MAX_RECORDS], int record_cnt) {
    show_menue(4);
    int target_id;
    int option;
    printf("対象のid番号：");
    scanf("%d", &target_id);
    int target_indx = id_checker(records, record_cnt, target_id);
    if(target_indx == -1) return;

    printf("｢id:%d 名前:%s %d才｣\n", records[target_indx].id, records[target_indx].name, records[target_indx].age);
    printf("何を更新しますか？\n1.名前\n2.年齢\n0.キャンセル\n");
    printf("---------------------\n選択->");
    scanf("%d", &option);
    if(option == 1) {
        printf("変更後の名前：");
        scanf("%s", records[target_indx].name);
    }else if(option == 2) {
        printf("変更後の年齢：");
        scanf("%d", &records[target_indx].age);
    }else if(option == 0) return;
}

//削除
void delete_record(Record records[MAX_RECORDS], int record_cnt) {
    show_menue(5);
    int target_id;
    printf("削除するid番号：");
    scanf("%d", &target_id);
    int target_indx = id_checker(records, record_cnt, target_id);
    if(target_indx == -1) return;

    printf("以下のデータを本当に削除しますか\n");
    printf("｢id:%d 名前:%s %d才｣\n", records[target_indx].id, records[target_indx].name, records[target_indx].age);
    printf("1.削除\n0.キャンセル\n---------------------\n選択->");
    int a;
    scanf("%d", &a);
    if(a == 1) {
        records[target_indx].is_active = -1;
        printf("削除しました\n");
    } else printf("キャンセルしました\n");
}