#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Рюкзак с двумя ограничениями (вес и объем), таблица 2D (строки - вес, столбцы - объем)
void solveKnapsack2D(int n, int maxW, int maxV,
                     const vector<int>& w,
                     const vector<int>& v,
                     const vector<int>& c) {
    // dp[i][curW][curV] - макс ценность для первых i предметов при весе curW и объеме curV
    vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(maxW + 1, vector<int>(maxV + 1, 0)));

    for (int i = 1; i <= n; i++) {
        for (int curW = 0; curW <= maxW; curW++) {
            for (int curV = 0; curV <= maxV; curV++) {
                // по умолчанию не берем i-й предмет
                dp[i][curW][curV] = dp[i - 1][curW][curV];

                // если предмет влезает по весу и по объему
                if (w[i - 1] <= curW && v[i - 1] <= curV) {
                    int take = dp[i - 1][curW - w[i - 1]][curV - v[i - 1]] + c[i - 1];
                    if (take > dp[i][curW][curV]) {
                        dp[i][curW][curV] = take;
                    }
                }
            }
        }
    }

    // Выводим 2D таблицу ДП после всех предметов (строки - вес, столбцы - объем)
    cout << "\nТаблица ДП для рюкзака (строки - вес 0.." << maxW << ", столбцы - объем 0.." << maxV << "):\n";
    cout << "W\\V ";
    for (int curV = 0; curV <= maxV; curV++) {
        cout << curV << "\t";
    }
    cout << "\n";

    for (int curW = 0; curW <= maxW; curW++) {
        cout << curW << ":\t";
        for (int curV = 0; curV <= maxV; curV++) {
            cout << dp[n][curW][curV] << "\t";
        }
        cout << "\n";
    }

    // Восстанавливаем какие предметы взяли
    vector<int> chosen;
    int curW = maxW;
    int curV = maxV;
    for (int i = n; i >= 1; i--) {
        if (curW >= w[i - 1] && curV >= v[i - 1] &&
            dp[i][curW][curV] == dp[i - 1][curW - w[i - 1]][curV - v[i - 1]] + c[i - 1]) {
            chosen.push_back(i - 1);
            curW -= w[i - 1];
            curV -= v[i - 1];
        }
    }
    reverse(chosen.begin(), chosen.end());

    cout << "\nМаксимальная ценность: " << dp[n][maxW][maxV] << "\n";
    cout << "Выбранные предметы (индексы): ";
    if (chosen.empty()) {
        cout << "ничего не выбрано";
    } else {
        for (int idx : chosen) {
            cout << idx << " ";
        }
    }
    cout << "\n";
}

// LCS табличным методом со штрафом за пропуски (gap penalty)
void solveLCSWithGap(const string& X, const string& Y, int gapPenalty) {
    int m = (int)X.size();
    int n = (int)Y.size();

    // dp[i][j] - лучший счет для префиксов X[0..i-1] и Y[0..j-1]
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    // Заполняем первую строку и первый столбец (штраф за пропуск)
    for (int i = 1; i <= m; i++) {
        dp[i][0] = dp[i - 1][0] - gapPenalty;
    }
    for (int j = 1; j <= n; j++) {
        dp[0][j] = dp[0][j - 1] - gapPenalty;
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                int skipX = dp[i - 1][j] - gapPenalty;
                int skipY = dp[i][j - 1] - gapPenalty;
                int diag = dp[i - 1][j - 1];
                dp[i][j] = max({skipX, skipY, diag});
            }
        }
    }

    // Выводим таблицу ДП
    cout << "\nТаблица ДП для LCS со штрафом " << gapPenalty << ":\n";
    cout << "\t-\t";
    for (int j = 0; j < n; j++) {
        cout << Y[j] << "\t";
    }
    cout << "\n";

    for (int i = 0; i <= m; i++) {
        if (i == 0) cout << "-\t";
        else cout << X[i - 1] << "\t";

        for (int j = 0; j <= n; j++) {
            cout << dp[i][j] << "\t";
        }
        cout << "\n";
    }

    // Восстанавливаем общую последовательность символов
    string seq = "";
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1] && dp[i][j] == dp[i - 1][j - 1] + 1) {
            seq += X[i - 1];
            i--;
            j--;
        } else if (dp[i][j] == dp[i - 1][j] - gapPenalty) {
            i--;
        } else if (dp[i][j] == dp[i][j - 1] - gapPenalty) {
            j--;
        } else {
            i--;
            j--;
        }
    }
    reverse(seq.begin(), seq.end());

    cout << "\nИтоговый счет по таблице: " << dp[m][n] << "\n";
    cout << "Восстановленная последовательность: " << seq << "\n";
}

int main() {
    cout << "=== Лабораторная работа 14, вариант 11 ===\n\n";

    // Тестовые данные для рюкзака (вес, объем, ценность)
    int n = 4;
    int maxW = 6;
    int maxV = 5;
    vector<int> w = {2, 3, 4, 1};
    vector<int> v = {1, 3, 2, 2};
    vector<int> c = {4, 6, 5, 3};

    cout << "Рюкзак: предметов = " << n << ", макс. вес = " << maxW << ", макс. объем = " << maxV << "\n";
    solveKnapsack2D(n, maxW, maxV, w, v, c);

    // Тестовые данные для LCS со штрафом за пропуски
    string X = "ABCBDAB";
    string Y = "BDCABA";
    int gapPenalty = 1;

    cout << "\nLCS: X = \"" << X << "\", Y = \"" << Y << "\", штраф = " << gapPenalty << "\n";
    solveLCSWithGap(X, Y, gapPenalty);

    return 0;
}