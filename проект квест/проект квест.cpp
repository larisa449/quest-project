
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

// Класс для характеристик игрока  
class Player {
    setlocale(LC_ALL, "RU");
public:
    string name;
    int health;
    int maxHealth;
    int strength;
    int agility;
    int luck;
    vector<string> inventory;

    Player(string n) : name(n), health(100), maxHealth(100), strength(10), agility(10), luck(5) {
        inventory.push_back("Маленький меч");
        inventory.push_back("Лечебное зелье");
    }

    void showStats() {
        cout << "\n=== Характеристики ===" << endl;
        cout << "Имя: " << name << endl;
        cout << "Здоровье: " << health << "/" << maxHealth << endl;
        cout << "Сила: " << strength << endl;
        cout << "Ловкость: " << agility << endl;
        cout << "Удача: " << luck << endl;
    }

    void showInventory() {
        cout << "\n=== Инвентарь ===" << endl;
        if (inventory.empty()) {
            cout << "Инвентарь пуст!" << endl;
        }
        else {
            for (int i = 0; i < inventory.size(); i++) {
                cout << i + 1 << ". " << inventory[i] << endl;
            }
        }
    }

    void useItem(int index) {
        if (index < 1 || index > inventory.size()) {
            cout << "Неверный номер предмета!" << endl;
            return;
        }

        string item = inventory[index - 1];
        if (item == "Лечебное зелье") {
            health = min(maxHealth, health + 30);
            cout << "Вы восстановили 30 здоровья!" << endl;
        }
        else if (item == "Силовое зелье") {
            strength += 5;
            cout << "Ваша сила увеличилась на 5!" << endl;
        }
        else {
            cout << "Этот предмет нельзя использовать!" << endl;
            return;
        }

        inventory.erase(inventory.begin() + index - 1);
    }
};

// Функция для очистки ввода  
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Главная функция игры  
void startGame() {
    srand(time(nullptr));

    cout << "=== Добро пожаловать в консольный RPG квест! ===" << endl;
    cout << "Введите имя вашего персонажа: ";
    string name;
    getline(cin, name);

    Player player(name);
    int gameState = 0; // 0 - начало, 1 - в процессе, 2 - завершено  
    string currentLocation = "Начальная деревня";

    while (true) {
        if (gameState == 0) {
            cout << "\nВы находитесь в " << currentLocation << endl;
            cout << "1. Поговорить со старейшиной" << endl;
            cout << "2. Осмотреться вокруг" << endl;
            cout << "3. Проверить характеристики" << endl;
            cout << "4. Открыть инвентарь" << endl;
            cout << "Выберите действие: ";

            int choice;
            cin >> choice;
            clearInput();

            switch (choice) {
            case 1: {
                cout << "\nСтарейшина говорит: \"Привет, " << player.name
                    << "! Наша деревня в опасности. Монстры атакуют нас с севера. Поможешь нам?\"" << endl;
                cout << "1. Согласиться помочь" << endl;
                cout << "2. Отказаться" << endl;
                cout << "Выберите вариант: ";

                int elderChoice;
                cin >> elderChoice;
                clearInput();

                if (elderChoice == 1) {
                    cout << "\nСтарейшина благодарит вас и дает карту и зелье силы." << endl;
                    player.inventory.push_back("Карта");
                    player.inventory.push_back("Силовое зелье");
                    currentLocation = "Дорога на север";
                    gameState = 1;
                }
                else {
                    cout << "\nСтарейшина разочарованно качает головой. Вы остаетесь в деревне." << endl;
                }
                break;
            }
            case 2: {
                cout << "\nВы осматриваетесь вокруг и находите несколько монет и яблоко." << endl;
                player.inventory.push_back("Монеты");
                player.inventory.push_back("Яблоко");
                break;
            }
            case 3: {
                player.showStats();
                break;
            }
            case 4: {
                player.showInventory();
                cout << "Использовать предмет? (введите номер или 0 чтобы отменить): ";
                int itemChoice;
                cin >> itemChoice;
                clearInput();
                if (itemChoice != 0) {
                    player.useItem(itemChoice);
                }
                break;
            }
            default: {
                cout << "Неверный выбор!" << endl;
                break;
            }
            }
        }
        else if (gameState == 1) {
            // Здесь можно продолжить сюжетные ветки  
            // Пример простого продолжения:
            cout << "\nВы на дороге на север. Впереди развилка." << endl;
            cout << "1. Пойти налево, в темный лес" << endl;
            cout << "2. Пойти направо, к горам" << endl;
            cout << "3. Вернуться в деревню" << endl;
            cout << "Выберите направление: ";

            int direction;
            cin >> direction;
            clearInput();

            // Простой пример ветвления  
            if (direction == 1) {
                cout << "\nВы вошли в темный лес и встретили разбойников!" << endl;
                // Здесь можно добавить битву и т.д.
                cout << "Пока это конец демо-версии." << endl;
                gameState = 2;
            }
            else if (direction == 2) {
                cout << "\nВы поднялись в горы и нашли древний артефакт!" << endl;
                player.inventory.push_back("Древний артефакт");
                cout << "Пока это конец демо-версии." << endl;
                gameState = 2;
            }
            else if (direction == 3) {
                currentLocation = "Начальная деревня";
                gameState = 0;
            }
        }
        else if (gameState == 2) {
            cout << "\nИгра завершена! Хотите сыграть еще раз?" << endl;
            cout << "1. Да" << endl;
            cout << "2. Нет" << endl;
            cout << "Выберите вариант: ";

            int restartChoice;
            cin >> restartChoice;
            clearInput();

            if (restartChoice == 1) {
                startGame(); // Перезапускаем игру  
                return;
            }
            else {
                cout << "Спасибо за игру! До свидания!" << endl;
                break;
            }
        }

        // Проверка на смерть игрока  
        if (player.health <= 0) {
            cout << "\nВы погибли! Игра окончена." << endl;
            gameState = 2;
        }
    }
}

int main() {
    startGame();
    return 0;
}


