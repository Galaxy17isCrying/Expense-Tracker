
#include "expense.h"

#include <fstream>
#include <sstream>

using namespace std;

void ExpenseManager::LoadExpenses()
{
    expenses.clear();

    ifstream file(fileName);
    string line;

    while (getline(file, line))
    {
        stringstream stream(line);

        Expense expense;
        string amount;

        getline(stream, expense.name, ',');
        getline(stream, amount, ',');
        getline(stream, expense.category, ',');
        getline(stream, expense.date);

        if (!expense.name.empty() && !amount.empty())
        {
            try
            {
                expense.amount = stof(amount);
                expenses.push_back(expense);
            }
            catch (...)
            {
            }
        }
    }

    file.close();
}

void ExpenseManager::SaveExpenses()
{
    ofstream file(fileName);

    for (const Expense& expense : expenses)
    {
        file << expense.name << ","
             << expense.amount << ","
             << expense.category << ","
             << expense.date << "\n";
    }

    file.close();
}

void ExpenseManager::AddExpense(const Expense& expense)
{
    expenses.push_back(expense);
    SaveExpenses();
}

void ExpenseManager::DeleteExpense(int index)
{
    if (index >= 0 && index < static_cast<int>(expenses.size()))
    {
        expenses.erase(expenses.begin() + index);
        SaveExpenses();
    }
}

const vector<Expense>& ExpenseManager::GetExpenses() const
{
    return expenses;
}

float ExpenseManager::GetTotalExpenses() const
{
    float total = 0.0f;

    for (const Expense& expense : expenses)
    {
        total += expense.amount;
    }

    return total;
}
