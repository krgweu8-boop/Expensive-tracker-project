#include <iostream>
using namespace std;

int main()
{
    // Program title
    cout << "= EXPENSE TRACKER =\n";

    // Currency selection
    cout << "Choose your currency:\n";
    cout << "1. Dollar ($)\n";
    cout << "2. Ruble (₽)\n";
    cout << "3. Euro (€)\n";
    cout << "Enter choice (1-3): ";

    int currencyChoice;
    string currencySymbol;
    string currencyName;
    cin >> currencyChoice;

    // Set currency based on user choice
    if (currencyChoice == 1) {
        currencySymbol = "$";
        currencyName = "Dollars";
    }
    else if (currencyChoice == 2) {
        currencySymbol = "₽";
        currencyName = "Rubles";
    }
    else if (currencyChoice == 3) {
        currencySymbol = "€";
        currencyName = "Euros";
    }
    else {
        // Default to dollars if invalid input
        currencySymbol = "$";
        currencyName = "Dollars";
        cout << "Invalid choice. Defaulting to Dollars.\n";
    }

    cout << "\nSelected currency: " << currencyName << " (" << currencySymbol << ")\n\n";

    // Days of the week
    string days[7] = { "Monday", "Tuesday", "Wednesday",
                     "Thursday", "Friday", "Saturday", "Sunday" };

    double expenses[7] = { 0 };
    double total = 0;

    // Input expenses for each day
    cout << "Enter expenses for each day:\n";
    for (int i = 0; i < 7; i++) {
        cout << days[i] << ": " << currencySymbol << " ";
        cin >> expenses[i];

        // Validate input (no negative expenses)
        if (expenses[i] < 0) {
            cout << "Warning: Expense cannot be negative. Setting to 0.\n";
            expenses[i] = 0;
        }

        total += expenses[i];
    }

    // Calculate statistics
    double maxExpense = expenses[0];
    double minExpense = expenses[0];
    string maxDay = days[0];
    string minDay = days[0];

    // Find max and min expenses (CORRECTED - after input)
    for (int i = 1; i < 7; i++) {
        if (expenses[i] > maxExpense) {
            maxExpense = expenses[i];
            maxDay = days[i];
        }
        if (expenses[i] < minExpense) {
            minExpense = expenses[i];
            minDay = days[i];
        }
    }

    double average = total / 7;

    // Display all expenses
    cout << "\n= ALL EXPENSES =\n";
    for (int i = 0; i < 7; i++) {
        cout << days[i] << ": " << currencySymbol << expenses[i] << endl;
    }

    // Display statistics
    cout << "\n= STATISTICS =\n";
    cout << "Total: " << currencySymbol << total << " " << currencyName << endl;
    cout << "Daily average: " << currencySymbol << average << endl;
    cout << "Most expensive: " << maxDay << " (" << currencySymbol << maxExpense << ")\n";
    cout << "Cheapest: " << minDay << " (" << currencySymbol << minExpense << ")\n";

    // Show days above average
    cout << "\n= DAYS ABOVE AVERAGE =\n";
    bool foundAboveAverage = false;
    for (int i = 0; i < 7; i++) {
        if (expenses[i] > average) {
            cout << days[i] << ": " << currencySymbol << expenses[i]
                << " (+" << currencySymbol << (expenses[i] - average) << ")\n";
            foundAboveAverage = true;
        }
    }
    if (!foundAboveAverage) {
        cout << "No days above average.\n";
    }

    // Currency conversion option
    cout << "\n= CURRENCY CONVERSION =\n";
    cout << "Convert total to other currencies? (1=Yes, 2=No): ";

    int conversionChoice;
    cin >> conversionChoice;

    if (conversionChoice == 1) {
        double usdToRub = 80.0;  // Example exchange rates
        double usdToEur = 0.92;  // These can be updated

        // Convert based on selected currency
        double totalInUSD, totalInRUB, totalInEUR;

        if (currencySymbol == "$") {
            totalInUSD = total;
            totalInRUB = total * usdToRub;
            totalInEUR = total * usdToEur;
        }
        else if (currencySymbol == "₽") {
            totalInUSD = total / usdToRub;
            totalInRUB = total;
            totalInEUR = (total / usdToRub) * usdToEur;
        }
        else if (currencySymbol == "€") {
            totalInUSD = total / usdToEur;
            totalInRUB = (total / usdToEur) * usdToRub;
            totalInEUR = total;
        }

        cout << "\nTotal in different currencies:\n";
        cout << "USD: $" << totalInUSD << endl;
        cout << "RUB: " << totalInRUB << "₽\n";
        cout << "EUR: " << totalInEUR << "€\n";
    }

    cout << "\n= PROGRAM FINISHED =\n";
    cout << "Thank you for using Expense Tracker!\n";

    return 0;
}

