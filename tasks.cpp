#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include "tasks.h"

using namespace std;

// Задача 1: Артефакты - исправленная версия
void Zad1() {
    ifstream in("artifacts.txt");
    if (!in) {
        cout << "Файл artifacts.txt не найден!" << endl;
        return;
    }

    int N, B;
    in >> N >> B;

    // Проверка на разумные размеры
    if (B > 10000) {
        cout << "Слишком большой вес! Используйте B <= 10000" << endl;
        return;
    }

    vector<int> w(N), v(N);
    for(int i = 0; i < N; i++) in >> w[i];
    for(int i = 0; i < N; i++) in >> v[i];
    in.close();

    // Используем только два массива: для количества предметов и для веса
    vector<int> count(B+1, -1);  // -1 означает невозможное состояние
    vector<int> prevWeight(B+1, -1);
    vector<vector<int>> items(B+1); // Храним номера предметов

    count[0] = 0; // Пустой набор

    for(int i = 0; i < N; i++) {
        for(int j = B; j >= w[i]; j--) {
            if(count[j - w[i]] != -1) {
                if(count[j - w[i]] + 1 > count[j]) {
                    count[j] = count[j - w[i]] + 1;
                    items[j] = items[j - w[i]];
                    items[j].push_back(i + 1);
                }
            }
        }
    }

    // Находим лучший результат
    int bestWeight = 0;
    for(int j = B; j > 0; j--) {
        if(count[j] > count[bestWeight]) {
            bestWeight = j;
        }
    }

    // Считаем объем
    int totalVol = 0;
    for(int idx : items[bestWeight]) {
        totalVol += v[idx-1];
    }

    // Вывод результата
    cout << "Номера предметов: ";
    for(int idx : items[bestWeight]) cout << idx << " ";
    cout << "\nСуммарный вес: " << bestWeight << " кг";
    cout << "\nСуммарный объем: " << totalVol << " куб.см" << endl;
}

// Задача 2: Хромой король - компактная версия
void Zad2() {
    ifstream in("king.txt");
    if (!in) {
        cout << "Файл king.txt не найден!" << endl;
        return;
    }

    int N;
    in >> N;

    if (N > 80) {
        cout << "Слишком большой размер доски! Используйте N <= 80" << endl;
        return;
    }

    vector<vector<int>> a(N, vector<int>(N));
    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++)
            in >> a[i][j];
    in.close();

    // DP и путь в одной матрице
    vector<vector<int>> dp(N, vector<int>(N));
    vector<vector<char>> path(N, vector<char>(N));

    // Идем с конца в начало
    for(int i = N-1; i >= 0; i--) {
        for(int j = N-1; j >= 0; j--) {
            if(i == N-1 && j == N-1) {
                dp[i][j] = a[i][j];
            }
            else if(i == N-1) {
                dp[i][j] = dp[i][j+1] + a[i][j];
                path[i][j] = 'L';
            }
            else if(j == N-1) {
                dp[i][j] = dp[i+1][j] + a[i][j];
                path[i][j] = 'U';
            }
            else {
                if(dp[i+1][j] > dp[i][j+1]) {
                    dp[i][j] = dp[i+1][j] + a[i][j];
                    path[i][j] = 'U';
                } else {
                    dp[i][j] = dp[i][j+1] + a[i][j];
                    path[i][j] = 'L';
                }
            }
        }
    }

    // Восстанавливаем путь
    string result;
    int i = 0, j = 0;
    while(i < N-1 || j < N-1) {
        result += path[i][j];
        if(path[i][j] == 'U') i++;
        else j++;
    }

    cout << "Максимальная сумма: " << dp[0][0] << endl;
    cout << "Путь: " << result << endl;
}

// Задача 3: K-ичные числа - упрощенная версия
void Zad3() {
    ifstream in("k_numbers.txt");
    if (!in) {
        cout << "Файл k_numbers.txt не найден!" << endl;
        return;
    }

    int K, N;
    in >> K >> N;
    in.close();

    if (K < 2 || K > 10 || N <= 1 || N >= 20) {
        cout << "Некорректные параметры! 2<=K<=10, 1<N<20" << endl;
        return;
    }

    // DP[i] - количество чисел длины i
    // Нужно помнить последние 3 цифры, поэтому храним 4 состояния
    vector<vector<double>> dp(N+1, vector<double>(4, 0));

    // Длина 1
    dp[1][0] = K-1; // первая цифра не 0
    dp[1][1] = 1;   // первая цифра 0 (но такие числа не считаем за N-значные)

    for(int len = 2; len <= N; len++) {
        // оканчивается не на 0
        dp[len][0] = (dp[len-1][0] + dp[len-1][1] + dp[len-1][2]) * (K-1);

        // оканчивается на 1,2,3 нуля
        dp[len][1] = dp[len-1][0];
        dp[len][2] = dp[len-1][1];
        dp[len][3] = dp[len-1][2];
    }

    // Суммируем все варианты для длины N
    double result = dp[N][0] + dp[N][1] + dp[N][2] + dp[N][3];

    cout << fixed << setprecision(0);
    cout << "Количество " << N << "-значных чисел в системе с основанием " << K;
    cout << ": " << result << endl;
}