// Лабораторная работа 18, вариант 22. Сайкин М.С., БТИИ-261
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

// Читает строку (в консоли Windows правильно принимает русские буквы)
void read_line(const char* prompt, char* buf, int size) {
    printf("%s", prompt);
    fflush(stdout);
    int done = 0;
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode, n = 0;
    if (GetConsoleMode(h, &mode)) {
        wchar_t w[128];
        if (!ReadConsoleW(h, w, 127, &n, NULL)) exit(1);
        w[n] = 0;
        if (!WideCharToMultiByte(CP_UTF8, 0, w, -1, buf, size, NULL, NULL)) buf[0] = 0;
        done = 1;
    }
#endif
    if (!done && !fgets(buf, size, stdin)) exit(1);
    buf[strcspn(buf, "\r\n")] = 0;
}

/* ---------- Задание 1: точки ---------- */
struct point {
    float x;
    float y;
    char name;
};
typedef struct point Point;

void put_point(Point z) {
    printf("point %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}

float dist(Point z, Point w) {
    return (float)sqrt((w.x - z.x) * (w.x - z.x) + (w.y - z.y) * (w.y - z.y));
}

Point middle(Point z, Point w) {
    Point m = { (z.x + w.x) / 2, (z.y + w.y) / 2, 'M' };
    return m;
}

const char* quarter(Point z) {
    if (z.x == 0 && z.y == 0) return "начало координат";
    if (z.x == 0 || z.y == 0) return "на оси координат";
    if (z.x > 0) return z.y > 0 ? "I четверть" : "IV четверть";
    return z.y > 0 ? "II четверть" : "III четверть";
}

Point input_point(char name) {
    Point p;
    char line[400], prompt[64];
    p.name = name;
    sprintf(prompt, "Координаты точки %c (x y): ", name);
    for (;;) {
        read_line(prompt, line, sizeof(line));
        if (sscanf(line, "%f %f", &p.x, &p.y) == 2) return p;
        puts("Введите два числа через пробел.");
    }
}

void task1(void) {
    puts("\n--- Задание 1 ---");
    Point a = input_point('A');
    Point b = input_point('B');
    Point m = middle(a, b);
    put_point(a);
    put_point(b);
    printf("Расстояние AB: %.3f\n", dist(a, b));
    printf("Середина отрезка: ");
    put_point(m);
    printf("A: %s\nB: %s\nM: %s\n", quarter(a), quarter(b), quarter(m));
}

/* ---------- Задание 2: время ---------- */
// Длина строки в символах (русская буква в UTF-8 занимает 2 байта)
int text_length(const char* s) {
    int n = 0;
    for (; *s; s++)
        if ((*s & 0xC0) != 0x80) n++;
    return n;
}

void stars(int n) {
    for (int i = 0; i < n; i++) putchar('*');
}

// Строка из 80 символов с сообщением по центру
void put_center(const char* s) {
    int free_space = 80 - text_length(s) - 2;
    stars(free_space / 2);
    printf(" %s ", s);
    stars(free_space - free_space / 2);
    putchar('\n');
}

int days_in_month(int month, int year) {
    int d[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 1 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
        return 29;
    return d[month];
}

void task2(void) {
    const char* week[7] = { "воскресенье", "понедельник", "вторник", "среда",
        "четверг", "пятница", "суббота" };
    const char* months[12] = { "января", "февраля", "марта", "апреля", "мая", "июня",
        "июля", "августа", "сентября", "октября", "ноября", "декабря" };
    const char* roman[12] = { "I", "II", "III", "IV", "V", "VI",
        "VII", "VIII", "IX", "X", "XI", "XII" };
    const char* season[4] = { "Зима", "Весна", "Лето", "Осень" };
    const char* season_of[4] = { "зимы", "весны", "лета", "осени" };
    // начало пар в минутах от полуночи, пара длится 90 минут
    const int pairs[6] = { 480, 580, 690, 810, 910, 1010 };

    time_t t = time(NULL);
    struct tm* now = localtime(&t);
    int year = now->tm_year + 1900, mon = now->tm_mon, day = now->tm_mday;
    int minutes = now->tm_hour * 60 + now->tm_min;
    int seconds = minutes * 60 + now->tm_sec;
    char s[200];

    puts("\n--- Задание 2 ---");
    stars(80);
    putchar('\n');

    sprintf(s, "Текущее время %02d:%02d:%02d", now->tm_hour, now->tm_min, now->tm_sec);
    put_center(s);
    sprintf(s, "День недели: %s", week[now->tm_wday]);
    put_center(s);
    sprintf(s, "%02d.%02d.%d", day, mon + 1, year);
    put_center(s);
    sprintf(s, "%d %s", day, months[mon]);
    put_center(s);
    sprintf(s, "Сегодня %d-й день %d года", now->tm_yday + 1, year);
    put_center(s);

    if (now->tm_wday == 0)
        sprintf(s, "Сегодня воскресенье");
    else {
        int hours = ((7 - now->tm_wday) * 86400 - seconds) / 3600;
        sprintf(s, "До воскресенья: дней %d, часов %d", hours / 24, hours % 24);
    }
    put_center(s);

    if (minutes < pairs[0])
        sprintf(s, "Первая пара ещё не началась");
    else
        sprintf(s, "С первой пары прошло: часов %d, минут %d",
            (minutes - pairs[0]) / 60, (minutes - pairs[0]) % 60);
    put_center(s);

    int m = 11 - mon, k = days_in_month(mon, year) - day + 1;
    if (day == 1) { m++; k = 0; }
    sprintf(s, "До Нового года осталось: месяцев %d, дней %d", m, k);
    put_center(s);

    sprintf(s, "Сейчас пары нет");
    for (int i = 0; i < 6; i++)
        if (seconds >= pairs[i] * 60 && seconds < (pairs[i] + 90) * 60) {
            int left = (pairs[i] + 90) * 60 - seconds;
            sprintf(s, "До конца пары: минут %d, секунд %d", left / 60, left % 60);
        }
    put_center(s);

    sprintf(s, "До конца месяца дней: %d, до конца года месяцев: %d",
        days_in_month(mon, year) - day, 11 - mon);
    put_center(s);
    sprintf(s, "%s %d", roman[mon], year);
    put_center(s);

    int number = (mon + 1) % 12 / 3;        // 0 зима, 1 весна, 2 лето, 3 осень
    sprintf(s, "%s %02d", season[number], year % 100);
    put_center(s);

    int first = (number * 3 + 11) % 12;     // первый месяц сезона
    int k_day = day;
    for (int i = first; i != mon; i = (i + 1) % 12)
        k_day += days_in_month(i, i == 11 ? year - 1 : year);
    sprintf(s, "Идёт %d-й день %s", k_day, season_of[number]);
    put_center(s);

    stars(80);
    putchar('\n');
}

/* ---------- Задание 3: рейс (вариант 22) ---------- */
typedef struct {
    char number[32];
    int departure;          // минуты от полуночи
    int arrival;
    char direction[128];
    char model[128];
    float distance;         // км
} Flight;

void input_text(const char* prompt, char* dest, int size) {
    char line[400];
    do read_line(prompt, line, sizeof(line));
    while (line[0] == 0 || (int)strlen(line) >= size);
    strcpy(dest, line);
}

int input_time(const char* prompt) {
    char line[400];
    int h, m;
    for (;;) {
        read_line(prompt, line, sizeof(line));
        if (sscanf(line, "%d:%d", &h, &m) == 2 && h >= 0 && h < 24 && m >= 0 && m < 60)
            return h * 60 + m;
        puts("Формат времени ЧЧ:ММ");
    }
}

Flight input_flight(void) {
    Flight f;
    char line[400];
    input_text("Номер рейса: ", f.number, sizeof(f.number));
    f.departure = input_time("Время вылета (ЧЧ:ММ): ");
    f.arrival = input_time("Время прилёта (ЧЧ:ММ): ");
    input_text("Направление: ", f.direction, sizeof(f.direction));
    input_text("Марка самолёта: ", f.model, sizeof(f.model));
    do read_line("Расстояние, км: ", line, sizeof(line));
    while (sscanf(line, "%f", &f.distance) != 1 || f.distance <= 0);
    return f;
}

// Длительность полёта, с учётом перехода через полночь
int duration(Flight f) {
    return (f.arrival - f.departure + 1440) % 1440;
}

void put_flight(Flight f) {
    printf("\nРейс: %s\nВылет: %02d:%02d\nПрилёт: %02d:%02d\n", f.number,
        f.departure / 60, f.departure % 60, f.arrival / 60, f.arrival % 60);
    printf("Направление: %s\nСамолёт: %s\nРасстояние: %.0f км\n",
        f.direction, f.model, f.distance);
    printf("Длительность: %d ч %d мин\n", duration(f) / 60, duration(f) % 60);
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    task1();
    task2();
    puts("\n--- Задание 3 ---");
    put_flight(input_flight());
    return 0;
}