#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct ClassMetric {
    std::string name;
    int wmc;
    int dit;
    int noc;
    int cbo;
    int rfc;
    int lcom;
    std::string comment;
};

struct SystemMetric {
    std::string name;
    std::string value;
    std::string explanation;
};

void printLine(char ch = '=', int width = 72) {
    for (int i = 0; i < width; ++i) {
        std::cout << ch;
    }
    std::cout << '\n';
}

void printClassMetrics(const std::vector<ClassMetric>& metrics) {
    std::cout << std::left
              << std::setw(22) << "Класс"
              << std::right
              << std::setw(5) << "WMC"
              << std::setw(5) << "DIT"
              << std::setw(5) << "NOC"
              << std::setw(5) << "CBO"
              << std::setw(5) << "RFC"
              << std::setw(6) << "LCOM"
              << "  Комментарий\n";
    printLine('-', 110);

    for (const ClassMetric& metric : metrics) {
        std::cout << std::left
                  << std::setw(22) << metric.name
                  << std::right
                  << std::setw(5) << metric.wmc
                  << std::setw(5) << metric.dit
                  << std::setw(5) << metric.noc
                  << std::setw(5) << metric.cbo
                  << std::setw(5) << metric.rfc
                  << std::setw(6) << metric.lcom
                  << "  " << metric.comment << '\n';
    }
}

void printSystemMetrics(const std::vector<SystemMetric>& metrics) {
    std::cout << "Метрика    Значение    Пояснение\n";
    printLine('-', 100);

    for (const SystemMetric& metric : metrics) {
        std::cout << std::left
                  << std::setw(10) << metric.name
                  << std::setw(10) << metric.value
                  << metric.explanation << '\n';
    }
}

} // namespace

int main() {
    const std::vector<ClassMetric> classMetrics = {
        {"Account", 17, 0, 3, 2, 19, 1, "базовый класс счёта"},
        {"SavingsAccount", 5, 1, 0, 1, 7, 1, "сберегательный счёт"},
        {"CreditAccount", 6, 1, 0, 1, 7, 0, "кредитный счёт"},
        {"DepositAccount", 6, 1, 0, 1, 8, 0, "депозитный счёт"},
        {"Bank", 8, 0, 0, 5, 20, 3, "центральный класс системы"},
        {"Client", 7, 0, 0, 2, 12, 2, "клиент и его счета"},
        {"Department", 4, 0, 0, 0, 4, 0, "отделение банка"},
        {"Transaction", 7, 0, 0, 0, 7, 1, "операция по счёту"},
        {"CommissionCalculator", 1, 0, 0, 1, 4, 0, "расчёт комиссии"},
        {"PendingQueue", 5, 0, 0, 2, 7, 0, "очередь отложенных вызовов"},
        {"IPending", 2, 0, 1, 0, 2, 0, "интерфейс задачи"},
        {"Pending", 2, 1, 0, 1, 3, 0, "реализация задачи"},
    };

    const std::vector<SystemMetric> systemMetrics = {
        {"MIF", "0.33", "доля унаследованных методов, приближённый расчёт"},
        {"AHF", "0.26", "доля унаследованных атрибутов, приближённый расчёт"},
        {"POF", "0.92", "доля реализованных переопределений"},
        {"COF", "0.12", "коэффициент связности классов"},
        {"MHF", "0.04", "доля скрытых методов"},
        {"CHF", "1.00", "доля скрытых атрибутов"},
    };

    printLine('=');
    std::cout << "СЕМИНАР 7-8. РАСЧЁТ МЕТРИК ООП\n";
    printLine('=');

    std::cout << "\nАнализируемая предметная область: банковская система\n";
    std::cout << "Основная иерархия наследования:\n";
    std::cout << "Account -> SavingsAccount, CreditAccount, DepositAccount\n";

    std::cout << "\nАнализируемые классы:\n";
    for (const ClassMetric& metric : classMetrics) {
        std::cout << "- " << metric.name << '\n';
    }

    std::cout << "\nМетрики по классам:\n";
    printClassMetrics(classMetrics);

    std::cout << "\nСистемные метрики:\n";
    printSystemMetrics(systemMetrics);

    std::cout << "\nКраткий вывод:\n";
    std::cout << "Глубина наследования небольшая, класс Account используется как общий базовый класс,\n";
    std::cout << "а Bank и Client имеют наибольшую связность, потому что связывают основные сущности.\n";
    std::cout << "Инкапсуляция соблюдается: поля классов скрыты через private или protected.\n";

    return 0;
}
