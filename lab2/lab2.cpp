#include <iostream>
#include <cstring>
using namespace std;

class Product 
{
    char Name[50];
    double Price; // цена
    int ShelfLife; // в днях
    
public:
    static int counter; // Счетчик созданных объектов класса
    static bool permission; // Разрешение печати значения первой в конструкторах и деструкторе

    // конструктор без параметров
    Product()
    {
        Name[0] = '\0';
        Price = 0;
        ShelfLife = 0; 

        counter++;
        if (permission)
        {
            cout << "Конструктор без параметров. Количество объектов: " << counter << endl;
        }
    }

    // Конструктор с параметрами
    Product(const char* nameP, double priceP, int shelflifeP)
    {
        strcpy(Name, nameP);
        Price = priceP;
        ShelfLife = shelflifeP;

        counter++;
        if (permission)
        {
            cout << "Конструктор с параметрами. Количество объектов: " << counter << endl;
        }
    }
    
    // Деструктор
    ~Product()
    {
        counter--;
        if (permission)
        {
            cout << "Деструктор. Количество объектов: " << counter << endl;
        }
    }

    // Сеттеры
    void set_Name(const char* nameP) { strcpy(Name, nameP); }
    void set_Price(double priceP) { Price = priceP; }
    void set_ShelfLife(int shelflifeP) { ShelfLife = shelflifeP; } 

    // Геттеры
    const char* get_Name() const { return Name; }  
    double get_Price() const { return Price; }      
    int get_ShelfLife() const { return ShelfLife; } 

    // Дружественные методы
    friend void show_Name(Product product);
    friend void show_Price(Product product);
    friend void show_ShelfLife(Product product);

    // Дружественная функция
    friend void print_product(Product products[], int size);

    // Метод show()
    void show() const 
    {
        cout << "Наименование: " << Name << ", Цена: " << Price << ", Срок хранения: " << ShelfLife << " дней\n";
    }
};

// Инициализация статических переменных
int Product::counter = 0;
bool Product::permission = true;

// Функция сортировки товаров по наименованию
void sortProductsByName(Product* products, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (strcmp(products[j].get_Name(), products[j + 1].get_Name()) > 0) {
                swap(products[j], products[j + 1]);
            }
        }
    }
}

// Функция поиска товаров по наименованию и цене
void listProductsByNameAndPrice(Product* products, int size, const char* targetName, double maxPrice) {
    bool found = false;
    for (int i = 0; i < size; i++) {
        if (strcmp(products[i].get_Name(), targetName) == 0 && products[i].get_Price() <= maxPrice) {
            products[i].show();
            found = true;
        }
    }
    if (!found) cout << "Товары не найдены!\n";
}

// Функция поиска товаров по сроку хранения
void listProductsByShelfLife(Product* products, int size, int minShelfLife) {
    bool found = false;
    for (int i = 0; i < size; i++) {
        if (products[i].get_ShelfLife() > minShelfLife) {
            products[i].show();
            found = true;
        }
    }
    if (!found) cout << "Товары не найдены!\n";
}

// Функция, принимающая объект по значению
void processProduct(Product product)
{
    cout << "Наименование: " << product.get_Name() << endl;
    cout << "Цена: " << product.get_Price() << endl;
    cout << "Срок годности: " << product.get_ShelfLife() << endl;
}

// Функция, возвращающая объект
Product returnProduct() {
    Product newProduct("Печенье", 50.0, 6);
    return newProduct;
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void waitForEnter() {
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

int main() {
    Product products[] = {
        Product("Чёрный чай", 85.5, 60),
        Product("Хлеб", 45.0, 3),
        Product("Колбаса", 320.0, 10),
        Product("Печенье", 120.0, 14),
        Product("Стейк", 450.0, 7)
    };
    int numProducts = sizeof(products) / sizeof(products[0]);

    int choice;
    do {
        clearScreen();
        cout << "\nМеню:\n";
        cout << "1) Показать все товары\n";
        cout << "2) Сортировать товары по наименованию\n";
        cout << "3) Найти товары по наименованию и цене\n";
        cout << "4) Найти товары с большим сроком хранения\n";
        cout << "5) Проверка счетчика объектов\n";
        cout << "6) Выход\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            clearScreen();
            cout << "\n=== Все товары ===\n";
            for (int i = 0; i < numProducts; i++) {
                products[i].show();
            }
            break;
        }

        case 2: {
            clearScreen();
            sortProductsByName(products, numProducts);
            cout << "\n=== Товары после сортировки ===\n";
            for (int i = 0; i < numProducts; i++) {
                products[i].show();
            }
            break;
        }

        case 3: {
            clearScreen();
            char targetName[50];
            double maxPrice;
            cout << "Введите наименование товара: ";
            cin.ignore(); // Clear the newline from previous input
            cin.getline(targetName, 50);
            cout << "Введите максимальную цену: ";
            cin >> maxPrice;
            listProductsByNameAndPrice(products, numProducts, targetName, maxPrice);
            break;
        }

        case 4: {
            clearScreen();
            int minShelfLife;
            cout << "Введите минимальный срок хранения: ";
            cin >> minShelfLife;
            listProductsByShelfLife(products, numProducts, minShelfLife);
            break;
        }

        case 5: {
            clearScreen();
            cout << "\n=== Проверка счетчика объектов ===\n";
            cout << "Текущее количество объектов: " << Product::counter << endl;
            
            {
                cout << "\n--- Создание объектов в блоке ---\n";
                Product prodAuto("Автоматический", 200, 10);
                prodAuto.show();
                cout << "Объектов после создания prodAuto: " << Product::counter << endl;

                processProduct(prodAuto);
                cout << "Объектов после processProduct: " << Product::counter << endl;

                Product prodReturned = returnProduct();
                prodReturned.show();
                cout << "Объектов после returnProduct: " << Product::counter << endl;

                // динамическое распределение памяти
                Product* prodDyn = new Product("Йогурт", 95.0, 6);
                prodDyn->show();
                cout << "Объектов после new Product: " << Product::counter << endl;
                delete prodDyn;
                cout << "Объектов после delete: " << Product::counter << endl;

                Product productsStatic[2];
                cout << "Объектов после создания статического массива: " << Product::counter << endl;
            }
            
            cout << "\n=== Конец блока ===\n";
            cout << "Итоговое количество объектов: " << Product::counter << endl;
            break;
        }

        case 6:
            cout << "Выход из программы...\n";
            break;

        default:
            cout << "Некорректный выбор! Попробуйте снова.\n";
        }

        if (choice != 6) {
            waitForEnter();
        }
    } while (choice != 6);

    return 0;
}