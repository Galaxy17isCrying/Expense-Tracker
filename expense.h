#ifndef EXPENSE_H
#define EXPENSE_H

#include <string>
#include <vector>

using namespace std;

struct Expense
{
    string name;
    float amount;
    string category;
    string date;
};

class ExpenseManager
{
private:
    vector<Expense> expenses;
    const string fileName = "expenses.csv";

public:
    void LoadExpenses();
    void SaveExpenses();

    void AddExpense(const Expense& expense);
    void DeleteExpense(int index);

    const vector<Expense>& GetExpenses() const;
    float GetTotalExpenses() const;
};

#endif
