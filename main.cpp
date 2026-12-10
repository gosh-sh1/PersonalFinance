#include <iostream>
#include <string>
#include <iomanip>
#include <clocale>
#include <fstream>

using namespace std;

const int ROWS = 5;
const int COLS = 4;

// Класс транзакции
class Transaction
{
private:
    string type;
    string category;
    string date;
    string description;
    double amount = 0;

public:
    // Методы изменения полей
    void setType(const string& value)
    {
        type = value;
    }

    void setCategory(const string& value)
    {
        category = value;
    }

    void setDate(const string& value)
    {
        date = value;
    }

    void setDescription(const string& value)
    {
        description = value;
    }

    void setAmount(double value)
    {
        amount = value;
    }

    // Методы получения значений полей
    string getType() const
    {
        return type;
    }

    string getCategory() const
    {
        return category;
    }

    string getDate() const
    {
        return date;
    }

    string getDescription() const
    {
        return description;
    }

    double getAmount() const
    {
        return amount;
    }
};

// Проверка ввода целого числа
int readInt(const string& message)
{
    int number;

    cout << message;
    cin >> number;

    while (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');

        cout << "Ошибка! Введите целое число: ";
        cin >> number;
    }

    return number;
}

// Проверка ввода вещественного числа
double readDouble(const string& message)
{
    double number;

    cout << message;
    cin >> number;

    while (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');

        cout << "Ошибка! Введите число: ";
        cin >> number;
    }

    return number;
}

// Расширение динамического массива объектов
void resizeArrays(
    Transaction*& transactions,
    long long count,
    int& capacity)
{
    int newCapacity = capacity * 2;

    Transaction* newTransactions =
        new Transaction[newCapacity];

    for (int i = 0; i < count; i++)
    {
        newTransactions[i] = transactions[i];
    }

    delete[] transactions;

    transactions = newTransactions;

    capacity = newCapacity;

    cout << "Размер массива увеличен до "
         << capacity << " записей." << endl;
}

// Вывод одной транзакции
void showRecord(
    int index,
    Transaction* transactions)
{
    cout << "\nТранзакция №" << index + 1 << endl;
    cout << "Тип: "
         << transactions[index].getType() << endl;
    cout << "Категория: "
         << transactions[index].getCategory() << endl;
    cout << "Дата: "
         << transactions[index].getDate() << endl;
    cout << "Описание: "
         << transactions[index].getDescription() << endl;
    cout << "Сумма: " << fixed << setprecision(2)
         << transactions[index].getAmount() << endl;
}

// Добавление транзакции
void addRecord(
    const string& type,
    Transaction*& transactions,
    long long& count,
    int& capacity)
{
    // Проверка заполненности массива
    if (count >= capacity)
    {
        resizeArrays(
            transactions,
            count,
            capacity
        );
    }

    transactions[count].setType(type);

    string category;
    string date;
    string description;
    double amount;

    cin.ignore(10000, '\n');

    cout << "Введите категорию: ";
    getline(cin, category);
    transactions[count].setCategory(category);

    cout << "Введите дату: ";
    getline(cin, date);
    transactions[count].setDate(date);

    cout << "Введите описание: ";
    getline(cin, description);
    transactions[count].setDescription(description);

    amount = readDouble("Введите сумму: ");

    if (amount < 0)
    {
        cout << "Сумма не может быть отрицательной!" << endl;
        return;
    }

    transactions[count].setAmount(amount);

    count++;

    cout << "Транзакция успешно добавлена!" << endl;
}

// Вывод всех транзакций с использованием арифметики указателей
void showAll(
    Transaction* transactions,
    long long count)
{
    if (count == 0)
    {
        cout << "Список транзакций пуст!" << endl;
        return;
    }

    Transaction* transactionPtr = transactions;

    for (int i = 0; i < count; i++)
    {
        cout << "\nТранзакция №" << i + 1 << endl;
        cout << "Тип: "
             << transactionPtr->getType() << endl;
        cout << "Категория: "
             << transactionPtr->getCategory() << endl;
        cout << "Дата: "
             << transactionPtr->getDate() << endl;
        cout << "Описание: "
             << transactionPtr->getDescription() << endl;
        cout << "Сумма: " << fixed << setprecision(2)
             << transactionPtr->getAmount() << endl;

        transactionPtr++;
    }
}

// Поиск транзакции с возвратом указателя на найденный объект
Transaction* findRecord(
    Transaction* transactions,
    long long count)
{
    if (count == 0)
    {
        cout << "Список транзакций пуст!" << endl;
        return nullptr;
    }

    string searchText;

    cin.ignore(10000, '\n');

    cout << "Введите текст для поиска: ";
    getline(cin, searchText);

    Transaction* transactionPtr = transactions;

    for (int i = 0; i < count; i++)
    {
        if (transactionPtr->getType().find(searchText) != string::npos ||
            transactionPtr->getCategory().find(searchText) != string::npos ||
            transactionPtr->getDate().find(searchText) != string::npos ||
            transactionPtr->getDescription().find(searchText) != string::npos)
        {
            cout << "\nНайдена транзакция!" << endl;
            cout << "Тип: "
                 << transactionPtr->getType() << endl;
            cout << "Категория: "
                 << transactionPtr->getCategory() << endl;
            cout << "Дата: "
                 << transactionPtr->getDate() << endl;
            cout << "Описание: "
                 << transactionPtr->getDescription() << endl;
            cout << "Сумма: " << fixed << setprecision(2)
                 << transactionPtr->getAmount() << endl;

            return transactionPtr;
        }

        transactionPtr++;
    }

    cout << "Транзакция не найдена!" << endl;

    return nullptr;
}

// Сохранение транзакций в файл
void saveToFile(
    Transaction* transactions,
    long long count)
{
    ofstream file("transactions.txt");

    if (!file.is_open())
    {
        cout << "Ошибка открытия файла!" << endl;
        return;
    }

    file << count << endl;

    for (int i = 0; i < count; i++)
    {
        file << transactions[i].getType() << endl;
        file << transactions[i].getCategory() << endl;
        file << transactions[i].getDate() << endl;
        file << transactions[i].getDescription() << endl;
        file << transactions[i].getAmount() << endl;
    }

    file.close();

    cout << "Данные успешно сохранены!" << endl;
}

// Загрузка транзакций из файла
void loadFromFile(
    Transaction*& transactions,
    long long& count,
    int& capacity)
{
    ifstream file("transactions.txt");

    if (!file.is_open())
    {
        cout << "Файл не найден!" << endl;
        return;
    }

    long long loadedCount;

    file >> loadedCount;
    file.ignore(10000, '\n');

    if (file.fail() || loadedCount < 0)
    {
        cout << "Ошибка чтения файла!" << endl;
        return;
    }

    // Увеличение массива, если загружаемых записей больше вместимости
    while (loadedCount > capacity)
    {
        resizeArrays(
            transactions,
            count,
            capacity
        );
    }

    count = 0;

    for (int i = 0; i < loadedCount; i++)
    {
        string type;
        string category;
        string date;
        string description;
        double amount;

        getline(file, type);
        getline(file, category);
        getline(file, date);
        getline(file, description);

        file >> amount;
        file.ignore(10000, '\n');

        if (file.fail())
        {
            cout << "Ошибка чтения данных!" << endl;
            break;
        }

        transactions[i].setType(type);
        transactions[i].setCategory(category);
        transactions[i].setDate(date);
        transactions[i].setDescription(description);
        transactions[i].setAmount(amount);

        count++;
    }

    file.close();

    cout << "Загружено транзакций: " << count << endl;
}

// Вывод баланса
void showBalance(
    Transaction* transactions,
    long long count)
{
    double income = 0;
    double expense = 0;

    for (int i = 0; i < count; i++)
    {
        if (transactions[i].getType() == "Доход")
        {
            income += transactions[i].getAmount();
        }
        else if (transactions[i].getType() == "Расход")
        {
            expense += transactions[i].getAmount();
        }
    }

    cout << "\nОбщая сумма доходов: "
         << fixed << setprecision(2) << income << endl;

    cout << "Общая сумма расходов: " << expense << endl;

    cout << "Текущий баланс: " << income - expense << endl;
}

// Таблица стоимости
void showPriceTable()
{
    string products[] = {
        "Продукты",
        "Транспорт",
        "Жилье",
        "Развлечения",
        "Прочее"
    };

    double prices[] = {
        5000,
        2000,
        15000,
        3000,
        1000
    };

    cout << "\nТаблица примерных расходов" << endl;
    cout << "-----------------------------------" << endl;
    cout << left << setw(20) << "Категория"
         << "Сумма" << endl;

    for (int i = 0; i < 5; i++)
    {
        cout << left << setw(20) << products[i]
             << fixed << setprecision(2) << prices[i] << endl;
    }
}

// Ввод матрицы расходов
void inputMatrix(
    double (&monthlyExpenses)[ROWS][COLS],
    const string (&categories)[ROWS],
    const string (&months)[12])
{
    cout << "\nВведите расходы по категориям за 4 месяца." << endl;

    for (int i = 0; i < ROWS; i++)
    {
        cout << "\nКатегория: " << categories[i] << endl;

        for (int j = 0; j < COLS; j++)
        {
            monthlyExpenses[i][j] = readDouble(
                "Введите расходы за " + months[j] + ": "
            );
        }
    }

    cout << "Матрица расходов заполнена!" << endl;
}

// Вывод матрицы
void showMatrix(
    const double (&monthlyExpenses)[ROWS][COLS],
    const string (&categories)[ROWS],
    const string (&months)[12])
{
    cout << "\nМатрица расходов" << endl;

    cout << left << setw(20) << "Категория";

    for (int j = 0; j < COLS; j++)
    {
        cout << setw(15) << months[j];
    }

    cout << endl;

    for (int i = 0; i < ROWS; i++)
    {
        cout << left << setw(20) << categories[i];

        for (int j = 0; j < COLS; j++)
        {
            cout << setw(15) << fixed << setprecision(2)
                 << monthlyExpenses[i][j];
        }

        cout << endl;
    }
}

// Поиск минимального и максимального элементов матрицы
void findMatrixMinMax(
    const double (&monthlyExpenses)[ROWS][COLS],
    const string (&categories)[ROWS],
    const string (&months)[12])
{
    double minValue = monthlyExpenses[0][0];
    double maxValue = monthlyExpenses[0][0];

    int minRow = 0;
    int minCol = 0;
    int maxRow = 0;
    int maxCol = 0;

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (monthlyExpenses[i][j] < minValue)
            {
                minValue = monthlyExpenses[i][j];
                minRow = i;
                minCol = j;
            }

            if (monthlyExpenses[i][j] > maxValue)
            {
                maxValue = monthlyExpenses[i][j];
                maxRow = i;
                maxCol = j;
            }
        }
    }

    cout << "\nМинимальный расход: " << minValue << endl;
    cout << "Категория: " << categories[minRow] << endl;
    cout << "Месяц: " << months[minCol] << endl;

    cout << "\nМаксимальный расход: " << maxValue << endl;
    cout << "Категория: " << categories[maxRow] << endl;
    cout << "Месяц: " << months[maxCol] << endl;
}

// Суммы расходов по строкам и столбцам
void showMatrixSums(
    const double (&monthlyExpenses)[ROWS][COLS],
    const string (&categories)[ROWS],
    const string (&months)[12])
{
    cout << "\nСуммы расходов по категориям:" << endl;

    for (int i = 0; i < ROWS; i++)
    {
        double sum = 0;

        for (int j = 0; j < COLS; j++)
        {
            sum += monthlyExpenses[i][j];
        }

        cout << categories[i] << ": " << sum << endl;
    }

    cout << "\nСуммы расходов по месяцам:" << endl;

    for (int j = 0; j < COLS; j++)
    {
        double sum = 0;

        for (int i = 0; i < ROWS; i++)
        {
            sum += monthlyExpenses[i][j];
        }

        cout << months[j] << ": " << sum << endl;
    }
}

// Редактирование элемента матрицы
void editMatrixElement(double (&monthlyExpenses)[ROWS][COLS])
{
    int row = readInt("Введите номер строки (1-5): ");
    int col = readInt("Введите номер столбца (1-4): ");

    if (row < 1 || row > ROWS || col < 1 || col > COLS)
    {
        cout << "Неверные координаты!" << endl;
        return;
    }

    monthlyExpenses[row - 1][col - 1] =
        readDouble("Введите новое значение: ");

    cout << "Элемент успешно изменен!" << endl;
}

// Меню работы с матрицей
void matrixMenu(
    double (&monthlyExpenses)[ROWS][COLS],
    const string (&categories)[ROWS],
    const string (&months)[12],
    bool& matrixFilled)
{
    int choice;

    do
    {
        cout << "\n===== МЕНЮ МАТРИЦЫ =====" << endl;
        cout << "1. Заполнить матрицу" << endl;
        cout << "2. Вывести матрицу" << endl;
        cout << "3. Найти минимум и максимум" << endl;
        cout << "4. Суммы по строкам и столбцам" << endl;
        cout << "5. Изменить элемент" << endl;
        cout << "0. Назад" << endl;

        choice = readInt("Выберите действие: ");

        switch (choice)
        {
        case 1:
            inputMatrix(monthlyExpenses, categories, months);
            matrixFilled = true;
            break;

        case 2:
            if (matrixFilled)
            {
                showMatrix(monthlyExpenses, categories, months);
            }
            else
            {
                cout << "Сначала заполните матрицу!" << endl;
            }
            break;

        case 3:
            if (matrixFilled)
            {
                findMatrixMinMax(monthlyExpenses, categories, months);
            }
            else
            {
                cout << "Сначала заполните матрицу!" << endl;
            }
            break;

        case 4:
            if (matrixFilled)
            {
                showMatrixSums(monthlyExpenses, categories, months);
            }
            else
            {
                cout << "Сначала заполните матрицу!" << endl;
            }
            break;

        case 5:
            if (matrixFilled)
            {
                editMatrixElement(monthlyExpenses);
            }
            else
            {
                cout << "Сначала заполните матрицу!" << endl;
            }
            break;

        case 0:
            cout << "Возврат в главное меню." << endl;
            break;

        default:
            cout << "Неверный пункт меню!" << endl;
        }

    } while (choice != 0);
}

// Обмен двух транзакций
void swap(
    int first,
    int second,
    Transaction* transactions)
{
    Transaction temp;

    temp = transactions[first];
    transactions[first] = transactions[second];
    transactions[second] = temp;
}

// Сортировка транзакций по сумме
void sortRecords(
    Transaction* transactions,
    long long count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (transactions[j].getAmount() >
                transactions[j + 1].getAmount())
            {
                swap(
                    j,
                    j + 1,
                    transactions
                );
            }
        }
    }

    cout << "Транзакции отсортированы по сумме!" << endl;
}

// Главное меню
void showMenu()
{
    cout << "\n========== PERSONAL FINANCE ==========" << endl;
    cout << "1. Добавить доход" << endl;
    cout << "2. Добавить расход" << endl;
    cout << "3. Показать баланс" << endl;
    cout << "4. Таблица стоимости" << endl;
    cout << "5. Показать все транзакции" << endl;
    cout << "6. Найти транзакцию" << endl;
    cout << "7. Работа с матрицей расходов" << endl;
    cout << "8. Сохранить данные в файл" << endl;
    cout << "9. Загрузить данные из файла" << endl;
    cout << "10. Сортировать транзакции" << endl;
    cout << "0. Выход" << endl;
    cout << "======================================" << endl;
}

// Главная функция
int main()
{
    setlocale(LC_ALL, "Russian");

    // Начальная вместимость динамического массива
    int capacity = 10;

    // Создание динамического массива объектов класса Transaction
    Transaction* transactions = new Transaction[capacity];

    long long count = 0;

    string categories[ROWS] = {
        "Продукты",
        "Транспорт",
        "Жилье",
        "Развлечения",
        "Прочее"
    };

    string months[12] = {
        "Январь",
        "Февраль",
        "Март",
        "Апрель",
        "Май",
        "Июнь",
        "Июль",
        "Август",
        "Сентябрь",
        "Октябрь",
        "Ноябрь",
        "Декабрь"
    };

    double monthlyExpenses[ROWS][COLS] = {};
    bool matrixFilled = false;

    // Указатели на основные переменные
    long long* countPtr = &count;
    int* capacityPtr = &capacity;
    double (*matrixPtr)[ROWS][COLS] = &monthlyExpenses;
    bool* matrixFilledPtr = &matrixFilled;

    int choice;

    do
    {
        showMenu();

        choice = readInt("Выберите пункт меню: ");

        switch (choice)
        {
        case 1:
            addRecord(
                "Доход",
                transactions,
                *countPtr,
                *capacityPtr
            );
            break;

        case 2:
            addRecord(
                "Расход",
                transactions,
                *countPtr,
                *capacityPtr
            );
            break;

        case 3:
            showBalance(
                transactions,
                *countPtr
            );
            break;

        case 4:
            showPriceTable();
            break;

        case 5:
            showAll(
                transactions,
                *countPtr
            );
            break;

        case 6:
        {
            Transaction* foundTransaction = findRecord(
                transactions,
                *countPtr
            );

            if (foundTransaction != nullptr)
            {
                cout << "\nНайденная сумма через указатель: "
                     << foundTransaction->getAmount() << endl;

                int index = foundTransaction - transactions;

                cout << "Номер элемента массива: "
                     << index + 1 << endl;

                showRecord(
                    index,
                    transactions
                );
            }

            break;
        }

        case 7:
            matrixMenu(
                *matrixPtr,
                categories,
                months,
                *matrixFilledPtr
            );
            break;

        case 8:
            saveToFile(
                transactions,
                *countPtr
            );
            break;

        case 9:
            loadFromFile(
                transactions,
                *countPtr,
                *capacityPtr
            );
            break;

        case 10:
            sortRecords(
                transactions,
                *countPtr
            );
            break;

        case 0:
            cout << "Программа завершена." << endl;
            break;

        default:
            cout << "Неверный пункт меню! Попробуйте снова." << endl;
        }

    } while (choice != 0);

    // Освобождение динамической памяти
    delete[] transactions;

    return 0;
}