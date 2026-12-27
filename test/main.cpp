#include "BSTree.hpp"
using namespace std;
#include <string>
int main() {
    system("chcp 65001 > nul");
    BinTree::BSTree tree;
    BinTree::BSTree tree2;

    while (true) {
        string a;
        cout << "1 - Добавить элемент" << endl;
        cout << "2 - Найти элемент" << endl;
        cout << "3 - Удалить элемент" << endl;
        cout << "4 - Вывести дерево" << endl;
        cout << "5 - Сохранить дерево" << endl;
        cout << "6 - Загрузить дерево" << endl;
        cout << "7 - Удалить дерево" << endl;
        cout << "8 - Слияние деревьев" << endl;
        cout << "9 - Добавить элемент во второе дерево" << endl;
        cout << "10 - Вывод второго дерева" << endl;
        cout << "11 - Прямой обход" << endl;
        cout << "12 - Симметричный обход" << endl;
        cout << "13 - Обратный обход" << endl;
        cout << "0 - Выход" << endl;
        cin >> a;

        if (a=="1") {
            cout << "Какое число добавляем: ";
            int number;

            while (!(cin >> number)) {
                cout << "Некорректный ввод, повторите: ";
                cin.clear();
                cin.ignore(100, '\n');
            }

            tree.insert(number);
        }

        else if (a=="2") {
            int number;
            cout << "Какое число ищем: ";

            while (!(cin >> number)) {
                cout << "Некорректный ввод, повторите: ";
                cin.clear();
                cin.ignore(100, '\n');
            }
            tree.search(number);
        }
        else if (a=="3") {
            cout << "Какое число удаляем: ";
            int number;
            while (!(cin >> number)) {
                cout << "Некорректный ввод, повторите: ";
                cin.clear();
                cin.ignore(100, '\n');
            }

            tree.remove(number);
        }

        else if (a=="4") {
            cout << tree << endl;
        }

        else if (a=="5") {
            tree.save("C:\\Users\\EDS2008\\Desktop\\tree.txt");
        }

        else if (a=="6") {
            tree.load("C:\\Users\\EDS2008\\Desktop\\tree.txt");
        }

        else if (a=="7") {
            tree.clear();
        }

        else if (a=="8") {
            vector<BinTree::BSTree> trees = {tree2};
            BinTree::BSTree result = tree.merge(trees);
            cout << result << endl;
        }

        else if (a=="9") {
            cout << "Какое число добавляем во второе дерево: ";
            int number;

            while (!(cin >> number)) {
                cout << "Некорректный ввод, повторите: ";
                cin.clear();
                cin.ignore(100, '\n');
            }

            tree2.insert(number);
        }

        else if (a=="10") {
            cout << tree2 << endl;
        }

        else if (a=="11") {
            tree.PreorderPrint();
            cout << endl;
        }

        else if (a=="12") {
            tree.InorderPrint();
            cout << endl;
        }

        else if (a=="13") {
            tree.PostorderPrint();
            cout << endl;
        }

        else if (a=="0") {
            return 0;
        }

        else {
            cerr << "Некорректный ввод" << endl;
        }
    }

    return 0;
}