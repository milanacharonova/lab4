#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

struct grm {
    set<char> nonterms;
    set<char> terms;
    map<char, vector<string>> rules;
    char start;
};

grm input() {
    grm g;
    string s;
    cout << "Нетерминалы (строка): ";
    cin >> s;
    for (char c : s) g.nonterms.insert(c);
    cout << "Терминалы (строка): ";
    cin >> s;
    for (char c : s) g.terms.insert(c);
    cout << "Стартовый символ: ";
    cin >> g.start;
    cout << "Правила (A -> abc):\n";
    cout << "Для завершения введите 'end'\n";
    while (true) {
        string left, arr, right;
        cin >> left;
        if (left == "end") break;
        cin >> arr >> right;
        if (left.size() != 1) {
            cout << "Ошибка: Левая часть должна быть одним символом!\n";
            continue;
        }
        char nt = left[0];
        g.rules[nt].push_back(right);
    }

    return g;
}

void print(const grm& g, string title) {
    cout << "\n=== " << title << " ===\n";
    cout << "Нетерминалы: ";
    for (char nt : g.nonterms) cout << nt << " ";
    cout << "\nТерминалы: ";
    for (char t : g.terms) cout << t << " ";
    cout << "\nСтартовый: " << g.start;
    cout << "\nПравила:\n";
    for (const auto& rule : g.rules) {
        cout << rule.first << " -> ";
        for (int i = 0; i < rule.second.size(); i++) {
            cout << rule.second[i];
            if (i < rule.second.size() - 1) cout << " | ";
        }
        cout << endl;
    }
    cout << endl;
}

bool isCFG(const grm& g) {
    for (const auto& rule : g.rules) {
        if (g.nonterms.find(rule.first) == g.nonterms.end()) {
            return false;
        }
    }
    return true;
}

bool languageExists(const grm& g) {
    set<char> productive;
    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& rule : g.rules) {
            char nt = rule.first;
            if (productive.find(nt) != productive.end()) continue;
            for (const string& prod : rule.second) {
                bool allProd = true;
                for (char c : prod) {
                    if (isupper(c) && productive.find(c) == productive.end()) {
                        allProd = false;
                        break;
                    }
                }
                if (allProd) {
                    productive.insert(nt);
                    changed = true;
                    break;
                }
            }
        }
    }
    return productive.find(g.start) != productive.end();
}
grm removeUseless(grm g) {
    set<char> productive;
    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& rule : g.rules) {
            char nt = rule.first;
            if (productive.find(nt) != productive.end()) continue;
            for (const string& prod : rule.second) {
                bool allProd = true;
                for (char c : prod) {
                    if (isupper(c) && productive.find(c) == productive.end()) {
                        allProd = false;
                        break;
                    }
                }
                if (allProd) {
                    productive.insert(nt);
                    changed = true;
                    break;
                }
            }
        }
    }
    grm result;
    result.start = g.start;
    result.terms = g.terms;
    for (char nt : g.nonterms) {
        if (productive.find(nt) != productive.end()) {
            result.nonterms.insert(nt);
        }
    }
    for (const auto& rule : g.rules) {
        char nt = rule.first;
        if (productive.find(nt) == productive.end()) continue;
        for (const string& prod : rule.second) {
            bool valid = true;
            for (char c : prod) {
                if (isupper(c) && productive.find(c) == productive.end()) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                result.rules[nt].push_back(prod);
            }
        }
    }
    cout << "Удалены бесполезные символы. Полезные: ";
    for (char nt : productive) cout << nt << " ";
    cout << endl;
    return result;
}
grm removeUnreachable(grm g) {
    set<char> reachable;
    queue<char> q;
    reachable.insert(g.start);
    q.push(g.start);
    while (!q.empty()) {
        char cur = q.front();
        q.pop();
        if (g.rules.find(cur) == g.rules.end()) continue;
        for (const string& prod : g.rules[cur]) {
            for (char c : prod) {
                if (isupper(c) && reachable.find(c) == reachable.end()) {
                    reachable.insert(c);
                    q.push(c);
                }
            }
        }
    }
    grm result;
    result.start = g.start;
    result.terms = g.terms;
    for (char nt : g.nonterms) {
        if (reachable.find(nt) != reachable.end()) {
            result.nonterms.insert(nt);
        }
    }
    for (const auto& rule : g.rules) {
        char nt = rule.first;
        if (reachable.find(nt) == reachable.end()) continue;
        for (const string& prod : rule.second) {
            result.rules[nt].push_back(prod);
        }
    }
    cout << "Удалены недостижимые символы. Достижимые: ";
    for (char nt : reachable) cout << nt << " ";
    cout << endl;
    return result;
}

grm removeEpsilon(grm g) {
    set<char> nullable;
    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& rule : g.rules) {
            char nt = rule.first;
            if (nullable.find(nt) != nullable.end()) continue;
            for (const string& prod : rule.second) {
                if (prod == "e" || prod.empty()) {
                    nullable.insert(nt);
                    changed = true;
                    break;
                }
                bool allNull = true;
                for (char c : prod) {
                    if (isupper(c) && nullable.find(c) == nullable.end()) {
                        allNull = false;
                        break;
                    }
                }
                if (allNull) {
                    nullable.insert(nt);
                    changed = true;
                    break;
                }
            }
        }
    }
    grm result = g;
    result.rules.clear();
    for (const auto& rule : g.rules) {
        char nt = rule.first;
        for (const string& prod : rule.second) {
            if (prod == "e" || prod.empty()) continue;
            vector<string> newProds = {prod};
            for (int i = 0; i < prod.size(); i++) {
                if (isupper(prod[i]) && nullable.find(prod[i]) != nullable.end()) {
                    vector<string> temp;
                    for (const string& s : newProds) {
                        temp.push_back(s.substr(0, i) + s.substr(i+1));
                    }
                    newProds.insert(newProds.end(), temp.begin(), temp.end());
                }
            }
            for (string& s : newProds) {
                if (!s.empty()) {
                    result.rules[nt].push_back(s);
                }
            }
        }
    }
    cout << "Удалены epsilon-правила. ";
    for (char nt : nullable) cout << nt << " ";
    cout << endl;
    return result;
}
grm removeChain(grm g) {
    map<char, set<char>> chains;
    for (char nt : g.nonterms) {
        chains[nt].insert(nt);
    }
    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& rule : g.rules) {
            char A = rule.first;
            for (const string& prod : rule.second) {
                if (prod.size() == 1 && isupper(prod[0])) {
                    char B = prod[0];
                    int before = chains[A].size();
                    chains[A].insert(chains[B].begin(), chains[B].end());
                    if (chains[A].size() > before) changed = true;
                }
            }
        }
    }
    grm result = g;
    result.rules.clear();
    for (const auto& rule : g.rules) {
        char A = rule.first;
        for (const string& prod : rule.second) {
            if (prod.size() == 1 && isupper(prod[0])) {
                continue;
            }
            result.rules[A].push_back(prod);
        }
    }
    for (char A : g.nonterms) {
        for (char B : chains[A]) {
            if (A == B) continue;
            if (result.rules.find(B) != result.rules.end()) {
                for (const string& prod : result.rules[B]) {
                    result.rules[A].push_back(prod);
                }
            }
        }
    }
    cout << "Удалены цепные правила." << endl;
    return result;
}
grm leftFactor(grm g) {
    grm result = g;
    for (auto& rule : result.rules) {
        char nt = rule.first;
        vector<string>& prods = rule.second;
        bool changed = true;
        while (changed) {
            changed = false;
            map<string, vector<string>> prefixes;
            for (const string& prod : prods) {
                if (prod.size() > 1) {
                    string prefix = prod.substr(0, 1);
                    prefixes[prefix].push_back(prod.substr(1));
                }
            }
            for (auto& prefixGroup : prefixes) {
                if (prefixGroup.second.size() > 1) {
                    char newNT = 'Z';
                    while (result.nonterms.find(newNT) != result.nonterms.end()) {
                        newNT++;
                    }
                    result.nonterms.insert(newNT);
                    vector<string> newProds;
                    for (const string& rest : prefixGroup.second) {
                        if (!rest.empty()) {
                            result.rules[newNT].push_back(rest);
                        }
                    }
                    result.rules[newNT].push_back("e");
                    vector<string> filtered;
                    for (const string& prod : prods) {
                        if (prod.substr(0, 1) != prefixGroup.first) {
                            filtered.push_back(prod);
                        }
                    }
                    filtered.push_back(prefixGroup.first + string(1, newNT));
                    prods = filtered;
                    changed = true;
                    break;
                }
            }
        }
    }
    cout << "Выполнена левая факторизация." << endl;
    return result;
}

grm removeLeftRecursion(grm g) {
    vector<char> nts(g.nonterms.begin(), g.nonterms.end());
    for (int i = 0; i < nts.size(); i++) {
        char A = nts[i];
        set<string> alpha;
        set<string> beta;
        if (g.rules.find(A) == g.rules.end()) continue;
        for (string prod : g.rules[A]) {
            if (prod.size() > 0 && prod[0] == A) {
                alpha.insert(prod.substr(1));
            } else {
                beta.insert(prod);
            }
        }
        if (alpha.empty()) continue;
        char newNT = 'Z';
        while (g.nonterms.find(newNT) != g.nonterms.end()) {
            newNT++;
        }
        g.nonterms.insert(newNT);
        vector<string> newARules;
        for (const string& b : beta) {
            newARules.push_back(b + string(1, newNT));
        }
        g.rules[A] = newARules;
        vector<string> newZRules;
        for (const string& a : alpha) {
            newZRules.push_back(a + string(1, newNT));
        }
        newZRules.push_back("e");
        g.rules[newNT] = newZRules;
    }
    cout << "Устранена левая рекурсия." << endl;
    return g;
}

int main() {
    grm current;
    int choice;
    bool grammarLoaded = false;
    while (true) {
        cout << "\n=== КС-грамматика ===\n";
        cout << "1. Ввести грамматику\n";
        cout << "2. Показать грамматику\n";
        cout << "3. Проверить на КС\n";
        cout << "4. Проверить язык\n";
        cout << "5. Удалить бесполезные символы\n";
        cout << "6. Удалить недостижимые символы\n";
        cout << "7. Удалить epsilon-правила\n";
        cout << "8. Удалить цепные правила\n";
        cout << "9. Левая факторизация\n";
        cout << "10. Устранить левую рекурсию\n";
        cout << "11. Загрузить пример из лабораторной работы\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;
        switch (choice) {
            case 1:
                current = input();
                grammarLoaded = true;
                print(current, "Введенная грамматика");
                break;
            case 2:
                if (!grammarLoaded) {
                    cout << "Сначала введите грамматику!\n";
                } else {
                    print(current, "Текущая грамматика");
                }
                break;
            case 3:
                if (!grammarLoaded) {
                    cout << "Сначала введите грамматику!\n";
                } else {
                    cout << "Грамматика КС: " << (isCFG(current) ? "да" : "нет") << endl;
                }
                break;
            case 4:
                if (!grammarLoaded) {
                    cout << "Сначала введите грамматику!\n";
                } else {
                    cout << "Язык существует: " << (languageExists(current) ? "да" : "нет") << endl;
                }
                break;
            case 5:
                if (!grammarLoaded) {
                    cout << "Сначала введите грамматику!\n";
                } else {
                    current = removeUseless(current);
                    print(current, "После удаления бесполезных");
                }
                break;
            case 6:
                if (!grammarLoaded) {
                    cout << "Сначала введите грамматику!\n";
                } else {
                    current = removeUnreachable(current);
                    print(current, "После удаления недостижимых");
                }
                break;
            case 7:
                if (!grammarLoaded) {
                    cout << "Сначала введите грамматику!\n";
                } else {
                    current = removeEpsilon(current);
                    print(current, "После удаления epsilon");
                }
                break;
            case 8:
                if (!grammarLoaded) {
                    cout << "Сначала введите грамматику!\n";
                } else {
                    current = removeChain(current);
                    print(current, "После удаления цепных");
                }
                break;
            case 9:
                if (!grammarLoaded) {
                    cout << "Сначала введите грамматику!\n";
                } else {
                    current = leftFactor(current);
                    print(current, "После левой факторизации");
                }
                break;
            case 10:
                if (!grammarLoaded) {
                    cout << "Сначала введите грамматику!\n";
                } else {
                    current = removeLeftRecursion(current);
                    print(current, "После устранения рекурсии");
                }
                break;
            case 11: {
                grm g;
                g.nonterms = {'S', 'X', 'Y', 'Z', 'K'};
                g.terms = {'x', 'y', 'z', 'k', '#', '$'};
                g.start = 'S';
                g.rules['S'] = {"X", "Y", "Z"};
                g.rules['X'] = {"x#X", "x#Y", "e"};
                g.rules['Y'] = {"Yy$", "Yz$", "$", "e"};
                g.rules['Z'] = {"Zz$"};
                g.rules['K'] = {"Kk$", "k$"};
                current = g;
                grammarLoaded = true;
                cout << "Пример из лабораторной работы загружен!\n";
                print(current, "Пример грамматики из лабораторной работы");
                break;
            }
            case 0:
                return 0;
            default:
                cout << "Неверный выбор!\n";
        }
        cout << "\nНажмите Enter...";
        cin.ignore();
        cin.get();
    }
    return 0;
}
