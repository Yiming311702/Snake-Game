#include<stdio.h>
#include<time.h>
#include<windows.h>
#include<stdlib.h>
#include<string.h>

#define U 1
#define D 2
#define L 3
#define R 4

typedef struct SNAKE
{
    int x;
    int y;
    struct SNAKE* next;
}snake;

typedef struct {
    char username[20];
    char pwd[20];
} User;

typedef struct {
    char username[20];
    char startTime[50];
    char endTime[50];
    int duration;
    int score;
} GameLog;

int score = 0, add = 10;
int status, sleeptime = 200;
snake *head, *food;
snake *q;
int endgamestatus = 0;
char g_username[20] = {0};
time_t g_start;

void Pos(int x, int y);
void creatMap();
void initsnake();
int biteself();
void createfood();
void cantcrosswall();
void snakemove();
void pause();
void gamecircle();
void welcometogame();
void endgame();
void gamestart();
int userRegister();
int userLogin();
void saveLog(const char* username, int score, int duration);
void showGameLog();

void Pos(int x, int y)
{
    COORD pos;
    HANDLE hOutput;
    pos.X = x;
    pos.Y = y;
    hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(hOutput, pos);

    CONSOLE_CURSOR_INFO ci;
    ci.bVisible = FALSE;
    ci.dwSize = 1;
    SetConsoleCursorInfo(hOutput, &ci);
}

int userRegister() {
    User u;
    FILE* fp = fopen("user.txt", "ab+");
    if (!fp) return 0;

    system("cls");
    Pos(25, 10); printf("===== 用户注册 =====\n");
    Pos(25, 12); printf("请输入用户名：");
    scanf("%19s", u.username);
    Pos(25, 13); printf("请输入密码：");
    scanf("%19s", u.pwd);

    rewind(fp);
    User tmp;
    while (fread(&tmp, sizeof(User), 1, fp)) {
        if (strcmp(tmp.username, u.username) == 0) {
            Pos(25, 15); printf("用户名已存在！\n");
            system("pause");
            fclose(fp);
            return 0;
        }
    }
    fwrite(&u, sizeof(User), 1, fp);
    fclose(fp);
    Pos(25, 15); printf("注册成功！\n");
    system("pause");
    return 1;
}

int userLogin() {
    User u, tmp;
    FILE* fp = fopen("user.txt", "rb");
    if (!fp) {
        Pos(25, 15); printf("暂无用户，请先注册！\n");
        system("pause");
        return 0;
    }

    system("cls");
    Pos(25, 10); printf("===== 用户登录 =====\n");
    Pos(25, 12); printf("用户名：");
    scanf("%19s", u.username);
    Pos(25, 13); printf("密码：");
    scanf("%19s", u.pwd);

    while (fread(&tmp, sizeof(User), 1, fp)) {
        if (strcmp(tmp.username, u.username) == 0 && strcmp(tmp.pwd, u.pwd) == 0) {
            strcpy(g_username, u.username);
            fclose(fp);
            Pos(25, 15); printf("登录成功！\n");
            system("pause");
            return 1;
        }
    }
    fclose(fp);
    Pos(25, 15); printf("用户名或密码错误！\n");
    system("pause");
    return 0;
}

void saveLog(const char* username, int score, int duration) {
    FILE* fp = fopen("gamelog.txt", "ab+");
    if (!fp) return;
    GameLog log;
    strcpy(log.username, username);
    log.score = score;
    log.duration = duration;
    time_t now = time(NULL);
    strcpy(log.startTime, ctime(&g_start));
    strcpy(log.endTime, ctime(&now));
    fwrite(&log, sizeof(GameLog), 1, fp);
    fclose(fp);
}

void showGameLog() {
    system("cls");
    FILE* fp = fopen("gamelog.txt", "rb");
    if (!fp) { printf("暂无日志\n"); system("pause"); return; }
    GameLog log;
    printf("===== 游戏日志 =====\n");
    while (fread(&log, sizeof(GameLog), 1, fp)) {
        printf("用户：%s | 得分：%d | 时长：%d秒\n", log.username, log.score, log.duration);
        printf("开始：%s结束：%s\n", log.startTime, log.endTime);
        printf("----------------------------------------\n");
    }
    fclose(fp);
    system("pause");
}

void creatMap()
{
    int i;
    for (i = 0; i < 58; i += 2) {
        Pos(i, 0); printf("■");
        Pos(i, 26); printf("■");
    }
    for (i = 1; i < 26; i++) {
        Pos(0, i); printf("■");
        Pos(56, i); printf("■");
    }
    Pos(60, 5);  printf("================================");
    Pos(65, 6);  printf("【%s】正在游戏中", g_username);
    Pos(60, 7);  printf("================================");
    Pos(65, 9);  printf("按 F5 查看游戏日志");
}

void initsnake()
{
    snake *tail;
    int i;
    tail = (snake*)malloc(sizeof(snake));
    tail->x = 24; tail->y = 5; tail->next = NULL;
    for (i = 1; i <= 4; i++) {
        head = (snake*)malloc(sizeof(snake));
        head->next = tail;
        head->x = 24 + 2 * i;
        head->y = 5;
        tail = head;
    }
    tail = head;
    while (tail != NULL) {
        Pos(tail->x, tail->y); printf("■");
        tail = tail->next;
    }
}

int biteself()
{
    snake *self;
    self = head->next;
    while (self != NULL) {
        if (self->x == head->x && self->y == head->y) return 1;
        self = self->next;
    }
    return 0;
}

void createfood()
{
    snake *food_1;
    food_1 = (snake*)malloc(sizeof(snake));
    do {
        food_1->x = (rand() % 52 + 2);
        if (food_1->x % 2 != 0) food_1->x++;
        food_1->y = rand() % 24 + 1;
    } while (0);

    q = head;
    int conflict = 0;
    while (q != NULL) {
        if (q->x == food_1->x && q->y == food_1->y) {
            conflict = 1;
            break;
        }
        q = q->next;
    }
    if (conflict) {
        free(food_1);
        createfood();
        return;
    }
    Pos(food_1->x, food_1->y);
    food = food_1;
    printf("■");
}

void cantcrosswall()
{
    if (head->x == 0 || head->x == 56 || head->y == 0 || head->y == 26) {
        endgamestatus = 1;
        endgame();
    }
}

void snakemove()
{
    snake *nexthead;
    cantcrosswall();
    nexthead = (snake*)malloc(sizeof(snake));

    if (status == U) { nexthead->x = head->x; nexthead->y = head->y - 1; }
    if (status == D) { nexthead->x = head->x; nexthead->y = head->y + 1; }
    if (status == L) { nexthead->x = head->x - 2; nexthead->y = head->y; }
    if (status == R) { nexthead->x = head->x + 2; nexthead->y = head->y; }

    if (nexthead->x == food->x && nexthead->y == food->y) {
        nexthead->next = head;
        head = nexthead;
        q = head;
        while (q != NULL) {
            Pos(q->x, q->y); printf("■");
            q = q->next;
        }
        score += add;
        free(food);
        createfood();
    } else {
        nexthead->next = head;
        head = nexthead;
        q = head;
        while (q->next->next != NULL) {
            Pos(q->x, q->y); printf("■");
            q = q->next;
        }
        Pos(q->next->x, q->next->y); printf("  ");
        free(q->next);
        q->next = NULL;
    }
    if (biteself() == 1) {
        endgamestatus = 2;
        endgame();
    }
}

void pause()
{
    while (1) {
        Sleep(300);
        if (GetAsyncKeyState(VK_SPACE) & 0x8000) break;
    }
}

void gamecircle()
{
    Pos(64, 15); printf("不能穿墙，不能咬到自己");
    Pos(64, 16); printf("↑↓←→ 移动  F1加速  F2减速");
    Pos(64, 17); printf("ESC退出  space暂停  F5日志");
    status = R;
    srand((unsigned)time(NULL));

    while (1) {
        Pos(64, 10); printf("得分：%d  ", score);
        Pos(64, 11); printf("每个食物：%d分", add);

        if (GetAsyncKeyState(VK_UP) & 0x8000 && status != D) status = U;
        else if (GetAsyncKeyState(VK_DOWN) & 0x8000 && status != U) status = D;
        else if (GetAsyncKeyState(VK_LEFT) & 0x8000 && status != R) status = L;
        else if (GetAsyncKeyState(VK_RIGHT) & 0x8000 && status != L) status = R;
        else if (GetAsyncKeyState(VK_SPACE) & 0x8000) pause();
        else if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) { endgamestatus = 3; break; }
        else if (GetAsyncKeyState(VK_F1) & 0x8000) { if (sleeptime >= 50) { sleeptime -= 30; add += 2; } }
        else if (GetAsyncKeyState(VK_F2) & 0x8000) { if (sleeptime < 350) { sleeptime += 30; add -= 2; } }
        else if (GetAsyncKeyState(VK_F5) & 0x8000) { showGameLog(); system("cls"); gamestart(); }

        Sleep(sleeptime);
        snakemove();
    }
}

void welcometogame()
{
    int choice;
    while (1) {
        system("cls");
        Pos(30, 10); printf("===== 贪吃蛇游戏 =====\n");
        Pos(30, 12); printf("1. 用户注册\n");
        Pos(30, 13); printf("2. 用户登录\n");
        Pos(30, 14); printf("请选择：");
        scanf("%d", &choice);
        if (choice == 1) userRegister();
        else if (choice == 2) { if (userLogin()) break; }
    }
    g_start = time(NULL);
    system("cls");
}

void endgame()
{
    int duration = (int)(time(NULL) - g_start);
    saveLog(g_username, score, duration);
    system("cls");
    Pos(24, 12);
    if (endgamestatus == 1) printf("对不起，您撞到墙了！");
    else if (endgamestatus == 2) printf("对不起，您咬到自己了！");
    else if (endgamestatus == 3) printf("您已退出游戏。");
    Pos(24, 13); printf("您的得分：%d   游戏时长：%d秒\n", score, duration);
    system("pause");
    exit(0);
}

void gamestart()
{
    system("mode con cols=100 lines=30");
    creatMap();
    initsnake();
    createfood();
}

int main()
{
    welcometogame();
    gamestart();
    gamecircle();
    endgame();
    return 0;
}

