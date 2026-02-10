#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

struct Item {
    std::string name;
    int weight;
    int value;

    Item(const std::string& n, int w, int v) : name(n), weight(w), value(v) {}
};

std::pair<int, std::vector<Item>> knapsack(const std::vector<Item>& items, int maxWeight) {
    int n = items.size();

    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(maxWeight + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= maxWeight; w++) {
            dp[i][w] = dp[i - 1][w];

            if (items[i - 1].weight <= w) {
                int valueWithItem = dp[i - 1][w - items[i - 1].weight] + items[i - 1].value;
                dp[i][w] = std::max(dp[i][w], valueWithItem);
            }
        }
    }

    std::vector<Item> selectedItems;
    int w = maxWeight;
    for (int i = n; i > 0 && w > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            selectedItems.push_back(items[i - 1]);
            w -= items[i - 1].weight;
        }
    }

    return { dp[n][maxWeight], selectedItems };
}

std::vector<Item> generateItems() {
    std::vector<Item> items;

    items.push_back(Item("Ноутбук", 3, 2000));
    items.push_back(Item("Телефон", 1, 800));
    items.push_back(Item("Планшет", 2, 1200));
    items.push_back(Item("Камера", 2, 1500));
    items.push_back(Item("Наушники", 1, 300));
    items.push_back(Item("Книга", 1, 50));
    items.push_back(Item("Вода", 2, 10));
    items.push_back(Item("Еда", 3, 100));
    items.push_back(Item("Одежда", 4, 200));
    items.push_back(Item("Аптечка", 1, 150));

    return items;
}

void printItems(const std::vector<Item>& items) {
    std::cout << "\nДоступные предметы:\n";
    std::cout << std::string(60, '-') << "\n";
    std::cout << std::left << std::setw(20) << "Название"
        << std::setw(15) << "Вес (кг)"
        << std::setw(15) << "Цена (руб)" << "\n";
    std::cout << std::string(60, '-') << "\n";

    for (const auto& item : items) {
        std::cout << std::left << std::setw(20) << item.name
            << std::setw(15) << item.weight
            << std::setw(15) << item.value << "\n";
    }
    std::cout << std::string(60, '-') << "\n\n";
}

void printResult(const std::vector<Item>& selectedItems, int maxValue, int maxWeight) {
    std::cout << "\nРезультат:\n";
    std::cout << std::string(60, '=') << "\n";
    std::cout << "Максимальная вместимость рюкзака: " << maxWeight << " кг\n";
    std::cout << "Максимальная стоимость: " << maxValue << " руб\n\n";

    if (selectedItems.empty()) {
        std::cout << "Рюкзак пуст.\n";
    }
    else {
        int totalWeight = 0;
        std::cout << "Выбранные предметы:\n";
        std::cout << std::string(60, '-') << "\n";
        std::cout << std::left << std::setw(20) << "Название"
            << std::setw(15) << "Вес (кг)"
            << std::setw(15) << "Цена (руб)" << "\n";
        std::cout << std::string(60, '-') << "\n";

        for (const auto& item : selectedItems) {
            std::cout << std::left << std::setw(20) << item.name
                << std::setw(15) << item.weight
                << std::setw(15) << item.value << "\n";
            totalWeight += item.weight;
        }

        std::cout << std::string(60, '-') << "\n";
        std::cout << std::left << std::setw(20) << "ИТОГО:"
            << std::setw(15) << totalWeight
            << std::setw(15) << maxValue << "\n";
        std::cout << std::string(60, '=') << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << "=== Задача о рюкзаке ===\n";

    std::vector<Item> items = generateItems();

    printItems(items);

    int maxWeight = 10;

    std::cout << "Введите максимальную вместимость рюкзака (кг) [по умолчанию: "
        << maxWeight << "]: ";

    std::string input;
    std::getline(std::cin, input);

    if (!input.empty()) {
        try {
            maxWeight = std::stoi(input);
            if (maxWeight <= 0) {
                std::cout << "Вместимость должна быть положительной. Используется значение по умолчанию: 10\n";
                maxWeight = 10;
            }
        }
        catch (...) {
            std::cout << "Неверный ввод. Используется значение по умолчанию: 10\n";
            maxWeight = 10;
        }
    }

    auto result = knapsack(items, maxWeight);
    int maxValue = result.first;
    std::vector<Item> selectedItems = result.second;

    printResult(selectedItems, maxValue, maxWeight);

    return 0;
}
