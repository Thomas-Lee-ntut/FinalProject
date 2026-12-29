#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CARS 25
#define MAX_CARS 100
#define MAX_RENTALS 4
#define DAYS_IN_JULY 31
#define LONG_RENTAL_DAYS 7
#define MULTI_CAR_THRESHOLD 2
#define DISCOUNT_RATE 0.95
#define CUSTOM_CARS_FILE "cars.txt"

typedef enum {
    BRAND_AMG = 0,
    BRAND_BMW,
    BRAND_TOYOTA,
    BRAND_LEXUS,
    BRAND_AUDI,
    BRAND_COUNT
} BrandId;

typedef struct {
    int code;
    BrandId brand;
    char brand_name[32];
    char model_name[64];
    double daily_price;
    char description[256];
} CarModel;

typedef struct {
    int car_index;
    int start_day;
    int end_day;
    int days;
    double base_amount;
    double discounted_amount;
    int long_rental_discount;
} RentalOrder;

/* 尚未完成：帳號/註冊資料結構與持久化儲存 */
typedef struct {
    char name[20];
    int money;
} net_car;

static const char* BRAND_LABELS[BRAND_COUNT] = {
    "賓士AMG", "BMW", "TOYOTA", "Lexus", "Audi"
};

static const char* BRAND_SHORT_NAMES[BRAND_COUNT] = {
    "賓士", "BMW", "TOYOTA", "Lexus", "Audi"
};

static int car_count = INITIAL_CARS;

static CarModel CARS[MAX_CARS] = {
    /* AMG */
    {101, BRAND_AMG, "賓士", "C-class C300", 20000.0,
     "Mercedes-AMG C 43 4MATIC 性能代表，M139 四缸引擎搭配 9G 變速箱與 4MATIC 全時四驅。"},
    {102, BRAND_AMG, "賓士", "E-class E300", 25000.0,
     "E-Class 車艙隔音優異，搭載 2.0L 直列四缸渦輪與 48V ISG 輕油電及 9G-TRONIC。"},
    {103, BRAND_AMG, "賓士", "S-class S500", 30000.0,
     "S-Class 具備環景照明、高規格音響與旗艦座艙空間，兼顧豪華與靜謐。"},
    {104, BRAND_AMG, "賓士", "E-class E63s", 50000.0,
     "高效能動力與動態模式切換，兼具日常舒適與運動房車操控表現。"},
    {105, BRAND_AMG, "賓士", "Maybach S580", 100000.0,
     "V8 引擎搭配 48V 輕油電與專屬後座禮車套件，提供頭等艙級乘坐體驗。"},

     /* BMW */
     {201, BRAND_BMW, "BMW", "330i M-sport", 15000.0,
      "TwinPower Turbo 引擎搭配 Steptronic 八速手自排，操控俐落均衡。"},
     {202, BRAND_BMW, "BMW", "430i M-sport", 25000.0,
      "雙門跑格設定與 M Sport 調校，兼顧日常代步與彎道動態。"},
     {203, BRAND_BMW, "BMW", "530i M-sport", 30000.0,
      "導入 48V 高效複合動力與 eBoost 輔助，兼顧中大型房車舒適與加速。"},
     {204, BRAND_BMW, "BMW", "740i M-sport", 40000.0,
      "大型旗艦房車配置，強調後座質感、科技配備與長途巡航穩定度。"},
     {205, BRAND_BMW, "BMW", "M5 M-sport", 50000.0,
      "高性能運動房車代表，具備強大輸出與全時四驅循跡表現。"},

      /* TOYOTA */
      {301, BRAND_TOYOTA, "TOYOTA", "RAV4休旅車", 6500.0,
       "2.5L Hybrid 搭配 E-CVT 與 TSS 主動安全系統，家庭用車與油耗表現均衡。"},
      {302, BRAND_TOYOTA, "TOYOTA", "Altis轎車", 5000.0,
       "高剛性車體與成熟妥善率，適合市區通勤與家庭出遊。"},
      {303, BRAND_TOYOTA, "TOYOTA", "Vios轎車", 4000.0,
       "入門經濟型轎車，租金親民、停車靈活。"},
      {304, BRAND_TOYOTA, "TOYOTA", "Alphard", 15000.0,
       "2.5L Hybrid 豪華 MPV，寬敞三排座椅與完善駕駛輔助科技。"},
      {305, BRAND_TOYOTA, "TOYOTA", "GR Supra", 30000.0,
       "前置後驅跑車定位，賽道化底盤調校帶來純粹駕馭樂趣。"},

       /* Lexus */
       {401, BRAND_LEXUS, "Lexus", "NX 450h+ F sport", 20000.0,
        "插電式油電複合動力搭配 AWD，兼顧純電通勤與性能質感。"},
       {402, BRAND_LEXUS, "Lexus", "ES 300h旗艦版", 30000.0,
        "GA-K 底盤與 Hybrid 系統，主打靜謐、平順與細膩內裝。"},
       {403, BRAND_LEXUS, "Lexus", "LS 500h旗艦版", 45000.0,
        "旗艦房車配置多段式油電與高舒適度座椅，適合商務接待。"},
       {404, BRAND_LEXUS, "Lexus", "LM 500h", 50000.0,
        "層峰商務 MPV，搭載 LSS+ 3.0 與專屬舒適行車模式。"},
       {405, BRAND_LEXUS, "Lexus", "RC F Track Edition", 55000.0,
        "5.0L V8 自然進氣雙門跑車，輕量化與制動系統強化賽道極限。"},

        /* Audi */
        {501, BRAND_AUDI, "Audi", "A4 Sedan", 15000.0,
         "洗鍊外型與數位座艙配置，兼顧運動感與日常實用性。"},
        {502, BRAND_AUDI, "Audi", "A8", 40000.0,
         "四環旗艦房車，quattro 恆時四驅與高質感後座體驗。"},
        {503, BRAND_AUDI, "Audi", "Q5 Sportback", 25000.0,
         "斜背休旅設計結合 quattro ultra，兼具外型與空間彈性。"},
        {504, BRAND_AUDI, "Audi", "Q8 Sportback", 35000.0,
         "豪華純電跑旅定位，續航力與加速表現兼具。"},
        {505, BRAND_AUDI, "Audi", "R8 Coupe V10", 120000.0,
         "中置 V10 自然進氣超跑，極致聲浪與賽道級性能。"}
};

static void flush_stdin(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard invalid input */
    }
}

static int read_int(const char* prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            flush_stdin();
            return value;
        }
        printf("輸入無效，請輸入整數。\n");
        flush_stdin();
    }
}

static double read_double(const char* prompt) {
    double value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%lf", &value) == 1 && value > 0) {
            flush_stdin();
            return value;
        }
        printf("輸入無效，請輸入大於 0 的數字。\n");
        flush_stdin();
    }
}

static void read_line(const char* prompt, char* buffer, size_t size) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, (int)size, stdin) != NULL) {
            size_t len = strlen(buffer);
            /* 去除結尾換行字元 */
            while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
                buffer[--len] = '\0';
            }
            /* 避免使用者輸入分隔符號 '|' 破壞檔案格式 */
            for (size_t i = 0; i < len; i++) {
                if (buffer[i] == '|') {
                    buffer[i] = '/';
                }
            }
            if (len > 0) {
                return;
            }
        }
        printf("內容不可為空，請重新輸入。\n");
    }
}

static void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void pause_screen(void) {
#ifdef _WIN32
    system("pause");
#else
    printf("按 Enter 繼續...");
    flush_stdin();
#endif
}

static int find_car_index_by_code(int code) {
    for (int i = 0; i < car_count; i++) {
        if (CARS[i].code == code) {
            return i;
        }
    }
    return -1;
}

/* ===== 檔案持久化處理：讀取與附加寫入 cars.txt ===== */

static void load_custom_cars(void) {
    FILE* fptr = fopen(CUSTOM_CARS_FILE, "r");
    if (fptr == NULL) {
        /* 第一次執行時檔案尚未建立，直接沿用內建車輛即可 */
        return;
    }

    int code = 0;
    int brand_int = 0;
    char brand_name[32];
    char model_name[64];
    double price = 0.0;
    char desc[256];

    while (car_count < MAX_CARS &&
        fscanf(fptr, "%d|%d|%31[^|]|%63[^|]|%lf|%255[^\n]\n",
            &code, &brand_int, brand_name, model_name, &price, desc) == 6) {
        /* 避免重複載入相同代碼或無效品牌 */
        if (brand_int < 0 || brand_int >= BRAND_COUNT || find_car_index_by_code(code) >= 0) {
            continue;
        }

        CarModel* slot = &CARS[car_count];
        slot->code = code;
        slot->brand = (BrandId)brand_int;
        strncpy(slot->brand_name, brand_name, sizeof(slot->brand_name) - 1);
        slot->brand_name[sizeof(slot->brand_name) - 1] = '\0';
        strncpy(slot->model_name, model_name, sizeof(slot->model_name) - 1);
        slot->model_name[sizeof(slot->model_name) - 1] = '\0';
        slot->daily_price = price;
        strncpy(slot->description, desc, sizeof(slot->description) - 1);
        slot->description[sizeof(slot->description) - 1] = '\0';
        car_count++;
    }

    fclose(fptr);
}

static int save_car_to_file(const CarModel* car) {
    FILE* fptr = fopen(CUSTOM_CARS_FILE, "a");
    if (fptr == NULL) {
        printf("檔案開啟失敗，無法儲存車輛資料！\n");
        return 0;
    }

    fprintf(fptr, "%d|%d|%s|%s|%.0f|%s\n",
        car->code,
        (int)car->brand,
        car->brand_name,
        car->model_name,
        car->daily_price,
        car->description);

    fclose(fptr);
    return 1;
}

static void print_calendar_july(void) {
    printf("\n\t7月\n\n");
    printf("\t\t日   一   二   三   四   五   六\n");
    int day = 1;
    for (int week = 0; week < 5; week++) {
        printf("\t\t");
        for (int dow = 0; dow < 7; dow++) {
            if (week == 0 && dow == 0) {
                printf("    ");
            }
            else if (day <= DAYS_IN_JULY) {
                printf("%2d  ", day++);
            }
        }
        printf("\n\n");
    }
}

static void show_welcome(void) {
    clear_screen();
    printf("\n   歡迎光臨買到賺到租車公司\n");
    printf("\n\t本店提供多種車型租賃，無論家庭出遊、休旅舒適或跑車駕馭皆可滿足。\n\n");
    read_int("\t繼續請輸入 1 => ");
}

static void browse_catalog(void) {
    int brand_action = 0;
    do {
        clear_screen();
        printf("產品介紹 - 請選擇品牌：\n");
        for (int b = 0; b < BRAND_COUNT; b++) {
            printf("\t%d. %s\n", b + 1, BRAND_LABELS[b]);
        }
        printf("\t0. 跳過介紹，前往價目表\n");

        int brand_choice = read_int("輸入品牌編號 => ");
        if (brand_choice == 0) {
            return;
        }
        if (brand_choice < 1 || brand_choice > BRAND_COUNT) {
            printf("無效的品牌編號。\n");
            brand_action = 2;
            continue;
        }

        BrandId selected_brand = (BrandId)(brand_choice - 1);
        int model_action = 0;
        do {
            clear_screen();
            printf("【%s】車種列表：\n", BRAND_LABELS[selected_brand]);
            int brand_indices[MAX_CARS];
            int count = 0;
            for (int i = 0; i < car_count; i++) {
                if (CARS[i].brand == selected_brand) {
                    brand_indices[count] = i;
                    printf("\t%d. %s（代碼 %d，%.0f 元/日）\n",
                        count + 1, CARS[i].model_name, CARS[i].code, CARS[i].daily_price);
                    count++;
                }
            }

            int pick = read_int("輸入車種編號 (0 返回品牌) => ");
            if (pick == 0) {
                break;
            }
            if (pick >= 1 && pick <= count) {
                const CarModel* car = &CARS[brand_indices[pick - 1]];
                clear_screen();
                printf("\n\t%s %s（%.0f 元/日）\n\n\t%s\n\n",
                    car->brand_name, car->model_name, car->daily_price, car->description);
            }
            else {
                printf("\t無效的車種編號。\n");
            }

            printf("\t1. 繼續租車\n\t2. 返回選擇品牌\n\t3. 返回選擇車種\n");
            model_action = read_int("輸入 => ");
        } while (model_action == 3);

        if (model_action == 1) {
            return;
        }
        brand_action = 2;
    } while (brand_action == 2);
}

static void show_price_table(void) {
    clear_screen();
    printf("產品價格表（每日租金，目前共 %d 台）：\n", car_count);
    printf("====================================================================\n");
    for (int i = 0; i < car_count; i++) {
        printf("代碼 %-3d | %-6s %-22s | %7.0f 元/日\n",
            CARS[i].code, CARS[i].brand_name, CARS[i].model_name, CARS[i].daily_price);
    }
    printf("====================================================================\n");
    printf("優惠說明：單筆租滿 %d 天以上享 %.0f 折；租滿 %d 台以上享額外 %.0f 折。\n",
        LONG_RENTAL_DAYS, DISCOUNT_RATE * 100, MULTI_CAR_THRESHOLD, DISCOUNT_RATE * 100);
    read_int("繼續請輸入 1 => ");
}

static int create_rental_order(RentalOrder* order) {
    clear_screen();
    printf("可選車輛代碼：\n");
    for (int i = 0; i < car_count; i++) {
        printf("[%d] %s %.0f/日  ", CARS[i].code, CARS[i].model_name, CARS[i].daily_price);
        if ((i + 1) % 3 == 0) {
            printf("\n");
        }
    }
    printf("\n");

    int code = read_int("請選擇出租車輛代碼 => ");
    int idx = find_car_index_by_code(code);
    if (idx < 0) {
        printf("查無此車輛代碼。\n");
        read_int("按 1 繼續 => ");
        return 0;
    }

    print_calendar_july();
    int start_day = read_int("請選擇開始租借日 (1-31) => ");
    int end_day = read_int("請選擇歸還日 (1-31) => ");

    if (start_day < 1 || end_day > DAYS_IN_JULY || end_day < start_day) {
        printf("日期範圍無效，請確保 1 <= 開始日 <= 歸還日 <= 31。\n");
        read_int("按 1 繼續 => ");
        return 0;
    }

    int days = end_day - start_day + 1;
    double base = CARS[idx].daily_price * days;
    int long_discount = (days >= LONG_RENTAL_DAYS) ? 1 : 0;
    double discounted = long_discount ? base * DISCOUNT_RATE : base;

    order->car_index = idx;
    order->start_day = start_day;
    order->end_day = end_day;
    order->days = days;
    order->base_amount = base;
    order->discounted_amount = discounted;
    order->long_rental_discount = long_discount;

    printf("共租 %d 天｜原價 %.0f 元", days, base);
    if (long_discount) {
        printf("｜長租優惠後 %.0f 元", discounted);
    }
    printf("\n");
    return 1;
}

static void checkout(const RentalOrder* orders, int count) {
    clear_screen();
    printf("================ 結帳明細 ================\n");
    double subtotal = 0.0;

    for (int i = 0; i < count; i++) {
        const RentalOrder* o = &orders[i];
        const CarModel* car = &CARS[o->car_index];
        printf("%d. %s %s\n", i + 1, car->brand_name, car->model_name);
        printf("   租期：7/%d ~ 7/%d（共 %d 天）\n", o->start_day, o->end_day, o->days);
        printf("   金額：%.0f 元", o->base_amount);
        if (o->long_rental_discount) {
            printf(" -> 長租折扣後 %.0f 元", o->discounted_amount);
        }
        printf("\n");
        subtotal += o->discounted_amount;
    }

    double final_total = subtotal;
    printf("------------------------------------------\n");
    printf("共租 %d 台車\n", count);
    printf("小計：%.0f 元\n", subtotal);
    if (count >= MULTI_CAR_THRESHOLD) {
        final_total = subtotal * DISCOUNT_RATE;
        printf("多車優惠（%.0f 折）後總計：%.0f 元\n", DISCOUNT_RATE * 100, final_total);
    }
    else {
        printf("應付總計：%.0f 元\n", final_total);
    }
    printf("有問題隨時歡迎來電諮詢，謝謝光臨！\n");
}

static void run_rental_system(void) {
    RentalOrder orders[MAX_RENTALS];
    int order_count = 0;

    show_welcome();
    browse_catalog();
    show_price_table();

    while (order_count < MAX_RENTALS) {
        RentalOrder current;
        if (create_rental_order(&current)) {
            orders[order_count++] = current;
        }

        if (order_count >= MAX_RENTALS) {
            printf("已達租車數量上限（%d 台），即將進入結帳。\n", MAX_RENTALS);
            read_int("按 2 結帳 => ");
            break;
        }

        printf("1. 繼續租車\n2. 前往結帳\n");
        int action = read_int("輸入 => ");
        if (action == 2) {
            break;
        }
    }

    if (order_count == 0) {
        printf("您尚未租借任何車輛，感謝光臨！\n");
        return;
    }

    checkout(orders, order_count);
    /* TODO: 尚未完成 - 結帳後寫入租車紀錄與會員訂單歷史 */
}

/* ===== 管理員新增車輛與管理選單 ===== */

static void admin_add_car(void) {
    clear_screen();
    if (car_count >= MAX_CARS) {
        printf("車輛數量已達上限（%d 台），無法再新增。\n", MAX_CARS);
        return;
    }

    printf("========== 管理員：新增車輛 ==========\n");
    for (int b = 0; b < BRAND_COUNT; b++) {
        printf("  %d. %s\n", b + 1, BRAND_LABELS[b]);
    }

    int brand_choice = 0;
    while (1) {
        brand_choice = read_int("請選擇所屬品牌 (1-%d) => ");
        if (brand_choice >= 1 && brand_choice <= BRAND_COUNT) {
            break;
        }
        printf("無效的品牌編號，請重新輸入。\n");
    }

    int code = 0;
    while (1) {
        code = read_int("請輸入新車輛代碼（例如 106、206）=> ");
        if (code <= 0) {
            printf("車輛代碼必須為正整數。\n");
        }
        else if (find_car_index_by_code(code) >= 0) {
            printf("代碼 %d 已存在，請更換其他代碼。\n", code);
        }
        else {
            break;
        }
    }

    CarModel new_car;
    memset(&new_car, 0, sizeof(new_car));
    new_car.code = code;
    new_car.brand = (BrandId)(brand_choice - 1);
    strncpy(new_car.brand_name, BRAND_SHORT_NAMES[new_car.brand], sizeof(new_car.brand_name) - 1);

    read_line("請輸入車型名稱（例如 AMG GT 63）=> ", new_car.model_name, sizeof(new_car.model_name));
    new_car.daily_price = read_double("請輸入每日租金（元）=> ");
    read_line("請輸入車輛簡介 => ", new_car.description, sizeof(new_car.description));

    /* 先寫入磁碟檔案，成功後再加入記憶體陣列 */
    if (save_car_to_file(&new_car)) {
        CARS[car_count++] = new_car;
        printf("\n新增成功！已將 [%d] %s %s（%.0f 元/日）持久化儲存至 %s。\n",
            new_car.code, new_car.brand_name, new_car.model_name,
            new_car.daily_price, CUSTOM_CARS_FILE);
    }
}

static void run_admin_menu(void) {
    while (1) {
        clear_screen();
        printf("====================================\n");
        printf("           管理員功能選單\n");
        printf("====================================\n");
        printf("  1. 新增車輛（寫入 %s）\n", CUSTOM_CARS_FILE);
        printf("  2. 查看目前所有車輛\n");
        printf("  0. 登出並返回主選單\n");
        printf("====================================\n");

        int choice = read_int("輸入選項 => ");
        if (choice == 1) {
            admin_add_car();
            pause_screen();
        }
        else if (choice == 2) {
            show_price_table();
        }
        else if (choice == 0) {
            break;
        }
        else {
            printf("無效的選項，請重新輸入。\n");
            pause_screen();
        }
    }
}

static void run_auth_system(void) {
    int user_role = 0;
    int user_num = 0;
    int password = 0;

    clear_screen();
    printf("\t歡迎來到旅遊租車系統（帳號登入）\n");

    while (user_role == 0) {
        printf("\t請輸入帳號和密碼進入系統\n");
        user_num = read_int("\t帳號：");
        password = read_int("\t密碼：");

        if (user_num == 201 && password == 123) {
            user_role = 1;
            clear_screen();
            printf("\t歡迎管理員編號 201！\n");
        }
        else if (user_num == 202 && password == 456) {
            user_role = 2;
            clear_screen();
            printf("\t歡迎使用者 202！\n");
        }
        else {
            clear_screen();
            printf("\t帳號或密碼錯誤，請再重新輸入！\n");
        }
    }

    if (user_role == 1) {
        run_admin_menu();
    }
    else if (user_role == 2) {
        printf("\t使用者功能尚未實作\n");
        int go_rent = read_int("\t是否前往旅遊租車系統？（1: 是 / 0: 返回主選單）=> ");
        if (go_rent == 1) {
            run_rental_system();
        }
    }
}

int main(void) {
    /* 程式啟動時從 cars.txt 載入管理員先前新增的車輛 */
    load_custom_cars();

    while (1) {
        clear_screen();
        printf("====================================\n");
        printf("        請選擇要使用的系統\n");
        printf("====================================\n");
        printf("  1. 帳號登入系統（管理員 / 使用者）\n");
        printf("  2. 旅遊租車系統（瀏覽 / 租借 / 結帳）\n");
        printf("  0. 離開程式\n");
        printf("====================================\n");

        int choice = read_int("輸入選項 => ");
        if (choice == 1) {
            run_auth_system();
            pause_screen();
        }
        else if (choice == 2) {
            run_rental_system();
            pause_screen();
        }
        else if (choice == 0) {
            printf("感謝使用，再見！\n");
            break;
        }
        else {
            printf("無效的選項，請重新輸入。\n");
            pause_screen();
        }
    }
    return 0;
}