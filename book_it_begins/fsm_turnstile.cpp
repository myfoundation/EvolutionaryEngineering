// fsm_turnstile.cpp

#include <conio.h>
#include <locale.h>

#define LOG printf

// Единый словарь всех дискретных множеств модели
enum
{
    // Множество состояний турникета
    ST_LOCKED = 0,   // Турникет закрыт
    ST_UNLOCKED,     // Турникет открыт

    // Входное множество
    IN_COIN = '1',   // Сигнал датчика "Жетон брошен"
    IN_PASS = '2',   // Сигнал датчика "Прошёл человек"

    // Выходное множество
    OUT_UNLOCK = 0,  // Сигнал механизму "Открыть створки"
    OUT_LOCK,        // Сигнал механизму "Закрыть створки"
    OUT_MAX // Маркер верхней границы для размера массива
};

// Таблица текстовых описаний выходных действий (индексация C99)
const char *out_names[OUT_MAX] =
{
    [OUT_UNLOCK] = "Турникет разблокирован",
    [OUT_LOCK]   = "Турникет заблокирован",
};

// Строка таблицы переходов (4 столбца)
typedef struct
{
    int curr_state;
    int in_action;
    int next_state;
    int out_action;
} transition_t;

// Таблица правил работы объекта
const transition_t table[] =
{
    { ST_LOCKED,   IN_COIN, ST_UNLOCKED, OUT_UNLOCK },
    { ST_UNLOCKED, IN_PASS, ST_LOCKED,   OUT_LOCK   },
};
const int table_size = sizeof(table) / sizeof(table[0]);

// Получить входной объект
int get_input(void) { return getch(); }

// Выдача выходного объекта во внешнюю среду
void do_out_action(int action)
{
    LOG("%s\n", out_names[action]);
}

void run_fsm(void)
{
    int state = ST_LOCKED; // Установить «начальное состояние» объекта
    int in;

    while ((in = get_input())) // Ждать входного объекта
    {
        for (int i = 0; i < table_size; i++)
        {
            // Найти по паре (текущее состояние, входной объект)
            // пару (следующее состояние, выходной объект)
            if (table[i].curr_state == state && table[i].in_action == in)
            {
                do_out_action(table[i].out_action); // Выдать выходной объект
                state = table[i].next_state;        // Перейти в следующее состояние
                break;
            }
        }
    }
}

int main()
{
    setlocale(LC_ALL, "en_US.UTF-8");

    LOG("\n--- КОНЕЧНЫЙ АВТОМАТ: ТУРНИКЕТ В МЕТРО (МОСКВА, 1958) ---\n");
    LOG("ЖМИ: 1 - БРОСИТЬ ЖЕТОН, 2 - ПРОЙТИ\n");
    run_fsm();

    return 0;
}
