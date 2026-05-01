#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <clocale>

using namespace std;

struct Dish {
    int id;
    string name;
    double price;
};

struct User {
    int id;
    string name;
    string phone;
    string address;
};

struct Order {
    int id;
    int userId;
    string dishIds;
    string status;
    double total;
};

// Получить следующий ID
int getNextId(const string& type, int& u, int& d, int& o) {
    if (type == "user") { u++; return u; }
    if (type == "dish") { d++; return d; }
    if (type == "order") { o++; return o; }
    return 1;
}

// Загрузка блюд
vector<Dish> loadDishes() {
    vector<Dish> dishes;
    ifstream file("dishes.txt");
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string idStr, name, priceStr;
        getline(ss, idStr, '|');
        getline(ss, name, '|');
        getline(ss, priceStr, '|');
        dishes.push_back({ stoi(idStr), name, stod(priceStr) });
    }
    return dishes;
}

// Сохранение блюда
void saveDish(const Dish& d) {
    ofstream file("dishes.txt", ios::app);
    file << d.id << "|" << d.name << "|" << d.price << endl;
}

// Загрузка пользователей
vector<User> loadUsers() {
    vector<User> users;
    ifstream file("users.txt");
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string idStr, name, phone, addr;
        getline(ss, idStr, '|');
        getline(ss, name, '|');
        getline(ss, phone, '|');
        getline(ss, addr, '|');
        users.push_back({ stoi(idStr), name, phone, addr });
    }
    return users;
}

// Сохранение пользователя
void saveUser(const User& u) {
    ofstream file("users.txt", ios::app);
    file << u.id << "|" << u.name << "|" << u.phone << "|" << u.address << endl;
}

// Загрузка заказов
vector<Order> loadOrders() {
    vector<Order> orders;
    ifstream file("orders.txt");
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string idStr, uidStr, dids, status, totalStr;
        getline(ss, idStr, '|');
        getline(ss, uidStr, '|');
        getline(ss, dids, '|');
        getline(ss, status, '|');
        getline(ss, totalStr, '|');
        orders.push_back({ stoi(idStr), stoi(uidStr), dids, status, stod(totalStr) });
    }
    return orders;
}

// Сохранение заказа
void saveOrder(const Order& o) {
    ofstream file("orders.txt", ios::app);
    file << o.id << "|" << o.userId << "|" << o.dishIds << "|" << o.status << "|" << o.total << endl;
}

// Обновление всех заказов
void updateOrders(const vector<Order>& orders) {
    ofstream file("orders.txt");
    for (const auto& o : orders) {
        file << o.id << "|" << o.userId << "|" << o.dishIds << "|" << o.status << "|" << o.total << endl;
    }
}

int main() {
    // ВКЛЮЧАЕМ РУССКИЙ ЯЗЫК (теперь правильно - внутри main)
    setlocale(LC_ALL, "Russian");

    // Создаём пустые файлы если их нет
    ofstream("dishes.txt", ios::app).close();
    ofstream("users.txt", ios::app).close();
    ofstream("orders.txt", ios::app).close();

    int userId = 0, dishId = 0, orderId = 0;

    // Загружаем существующие ID
    for (const auto& u : loadUsers()) if (u.id > userId) userId = u.id;
    for (const auto& d : loadDishes()) if (d.id > dishId) dishId = d.id;
    for (const auto& o : loadOrders()) if (o.id > orderId) orderId = o.id;

    int choice;
    do {
        cout << "\n========== ДОСТАВКА ЕДЫ ==========\n";
        cout << "1. Показать меню\n";
        cout << "2. Добавить блюдо\n";
        cout << "3. Регистрация\n";
        cout << "4. Сделать заказ\n";
        cout << "5. Мои заказы\n";
        cout << "6. Обновить статус заказа\n";
        cout << "0. Выход\n";
        cout << "> ";
        cin >> choice;

        if (choice == 1) {
            auto dishes = loadDishes();
            if (dishes.empty()) cout << "Меню пусто\n";
            for (const auto& d : dishes) {
                cout << d.id << ". " << d.name << " - " << d.price << " руб.\n";
            }
        }
        else if (choice == 2) {
            string name;
            double price;
            cout << "Название: ";
            cin.ignore();
            getline(cin, name);
            cout << "Цена: ";
            cin >> price;
            dishId++;
            saveDish({ dishId, name, price });
            cout << "Блюдо добавлено!\n";
        }
        else if (choice == 3) {
            string name, phone, addr;
            cout << "Имя: ";
            cin.ignore();
            getline(cin, name);
            cout << "Телефон: ";
            getline(cin, phone);
            cout << "Адрес: ";
            getline(cin, addr);
            userId++;
            saveUser({ userId, name, phone, addr });
            cout << "Регистрация успешна! Ваш ID: " << userId << "\n";
        }
        else if (choice == 4) {
            int uid;
            cout << "Ваш ID: ";
            cin >> uid;

            auto users = loadUsers();
            bool exists = false;
            for (const auto& u : users) if (u.id == uid) exists = true;
            if (!exists) {
                cout << "Пользователь не найден!\n";
                continue;
            }

            auto dishes = loadDishes();
            if (dishes.empty()) {
                cout << "Меню пусто!\n";
                continue;
            }

            cout << "Меню:\n";
            for (const auto& d : dishes) {
                cout << d.id << ". " << d.name << " - " << d.price << " руб.\n";
            }

            cout << "ID блюд через запятую (1,2,3): ";
            string input;
            cin.ignore();
            getline(cin, input);

            double total = 0;
            stringstream ss(input);
            string did;
            while (getline(ss, did, ',')) {
                int id = stoi(did);
                for (const auto& d : dishes) {
                    if (d.id == id) total += d.price;
                }
            }

            orderId++;
            saveOrder({ orderId, uid, input, "new", total });
            cout << "Заказ #" << orderId << " создан! Сумма: " << total << " руб.\n";
        }
        else if (choice == 5) {
            int uid;
            cout << "Ваш ID: ";
            cin >> uid;

            auto orders = loadOrders();
            bool found = false;
            for (const auto& o : orders) {
                if (o.userId == uid) {
                    cout << "Заказ #" << o.id << ": " << o.status << ", " << o.total << " руб.\n";
                    found = true;
                }
            }
            if (!found) cout << "Нет заказов\n";
        }
        else if (choice == 6) {
            auto orders = loadOrders();
            if (orders.empty()) {
                cout << "Нет заказов\n";
                continue;
            }

            cout << "Список заказов:\n";
            for (const auto& o : orders) {
                cout << "#" << o.id << " | пользователь " << o.userId << " | статус: " << o.status << "\n";
            }

            int oid;
            cout << "Номер заказа: ";
            cin >> oid;

            bool found = false;
            for (auto& o : orders) {
                if (o.id == oid) {
                    cout << "Новый статус (new/cooking/delivering/completed): ";
                    string newStatus;
                    cin >> newStatus;
                    if (newStatus == "new" || newStatus == "cooking" ||
                        newStatus == "delivering" || newStatus == "completed") {
                        o.status = newStatus;
                        updateOrders(orders);
                        cout << "Статус обновлён!\n";
                    }
                    else {
                        cout << "Неверный статус!\n";
                    }
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Заказ не найден\n";
        }

    } while (choice != 0);

    cout << "До свидания!\n";
    return 0;
}