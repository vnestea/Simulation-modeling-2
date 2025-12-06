#include <iostream>
#include <random>
#include <vector>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

// Линейный конгруэнтный генератор (LCG)
unsigned int myRand(unsigned int& seed) {
    seed = (1103515245U * seed + 12345U) % 2147483648U;
    return seed;
}

// Тест на равномерность методом хи-квадрат
double chiSquareTest(const vector<double>& values, int bins) {
    vector<int> frequencies(bins, 0);
    int n = values.size();

    // Подсчет частот попадания в интервалы
    for (double val : values) {
        int bin = min((int)(val * bins), bins - 1);
        frequencies[bin]++;
    }

    // Вычисление статистики хи-квадрат
    double expected = n * 1.0 / bins;
    double chi2 = 0.0;

    for (int freq : frequencies) {
        double diff = freq - expected;
        chi2 += (diff * diff) / expected;
    }

    return chi2;
}

// Построение гистограммы (графический метод)
void plotHistogram(const vector<double>& values, int bins, const string& title) {
    vector<int> histogram(bins, 0);

    for (double val : values) {
        int bin = min((int)(val * bins), bins - 1);
        histogram[bin]++;
    }

    // Находим максимальную частоту для масштабирования
    int maxFreq = *max_element(histogram.begin(), histogram.end());

    cout << "\n" << title << ":\n";
    for (int i = 0; i < bins; i++) {
        double barLength = (histogram[i] * 50.0) / maxFreq;
        cout << fixed << setprecision(2)
            << "[" << i * 1.0 / bins << "-" << (i + 1) * 1.0 / bins << "]: "
            << string((int)barLength, '*')
            << " (" << histogram[i] << ")\n";
    }
}

int main() {
    unsigned int seed = 12345;
    int n = 10000;
    int bins = 10;

    vector<double> myValues, libValues;
    double sumMy = 0, sumLib = 0;
    double sumSqMy = 0, sumSqLib = 0;

    // Инициализация библиотечного генератора
    mt19937 gen(seed);
    uniform_real_distribution<double> dist(0.0, 1.0);

    // Генерация последовательностей
    cout << "Generating " << n << " random numbers\n";
    for (int i = 0; i < n; i++) {
        double x_my = myRand(seed) / 2147483648.0;
        double x_lib = dist(gen);

        myValues.push_back(x_my);
        libValues.push_back(x_lib);

        sumMy += x_my;
        sumLib += x_lib;
        sumSqMy += x_my * x_my;
        sumSqLib += x_lib * x_lib;
    }

    // Вывод основной информации
    cout << fixed << setprecision(6);
    cout << "\n=== BASIC STATISTICS ===\n";
    cout << "My generator:\n";
    cout << "  Average: " << sumMy / n << endl;
    cout << "  Variance: " << (sumSqMy / n - (sumMy / n) * (sumMy / n)) << endl;

    cout << "\nLibrary generator (mt19937):\n";
    cout << "  Average: " << sumLib / n << endl;
    cout << "  Variance: " << (sumSqLib / n - (sumLib / n) * (sumLib / n)) << endl;

    // Тест хи-квадрат на равномерность
    cout << "\n=== CHI-SQUARE UNIFORMITY TEST ===\n";
    double chi2_my = chiSquareTest(myValues, bins);
    double chi2_lib = chiSquareTest(libValues, bins);

    // Критическое значение хи-квадрат для 9 степеней свободы и α=0.05
    double critical_value = 16.919;

    cout << "Degrees of freedom: " << (bins - 1) << endl;
    cout << "Critical value (α=0.05): " << critical_value << endl;
    cout << "\nMy generator chi-square: " << chi2_my;
    cout << " - " << (chi2_my < critical_value ? "PASSED" : "FAILED") << endl;
    cout << "Library generator chi-square: " << chi2_lib;
    cout << " - " << (chi2_lib < critical_value ? "PASSED" : "FAILED") << endl;

    // Графическое представление (гистограммы)
    cout << "\n=== HISTOGRAMS (GRAPHICAL METHOD) ===";
    plotHistogram(myValues, bins, "My LCG Generator Histogram");
    plotHistogram(libValues, bins, "Library mt19937 Generator Histogram");

    // Дополнительный тест: проверка частоты появления в разных диапазонах
    cout << "\n=== RANGE FREQUENCY TEST ===\n";
    vector<pair<double, double>> ranges = {
        {0.0, 0.25}, {0.25, 0.5}, {0.5, 0.75}, {0.75, 1.0}
    };

    cout << "Range\t\tMy %\t\tLib %\t\tExpected %\n";
    for (const auto& range : ranges) {
        int count_my = 0, count_lib = 0;
        for (double val : myValues) {
            if (val >= range.first && val < range.second) count_my++;
        }
        for (double val : libValues) {
            if (val >= range.first && val < range.second) count_lib++;
        }

        double expected_pct = (range.second - range.first) * 100;
        cout << fixed << setprecision(2)
            << "[" << range.first << "-" << range.second << ")\t"
            << (count_my * 100.0 / n) << "%\t\t"
            << (count_lib * 100.0 / n) << "%\t\t"
            << expected_pct << "%\n";
    }

    return 0;
}
