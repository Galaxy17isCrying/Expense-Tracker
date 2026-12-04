
#ifndef UI_H
#define UI_H

#include "expense.h"

using namespace std;

class ExpenseUI
{
private:
    bool showAddForm = false;
    bool editingAmount = false;
    bool saveRequested = false;

    char expenseName[64] = "";
    char expenseAmount[32] = "";

    int selectedCategory = 0;

    const char* categories[5] =
    {
        "Food",
        "Transport",
        "Bills",
        "Shopping",
        "Others"
    };

    void DrawSidebar();
    void DrawDashboard(const ExpenseManager& manager);
    void DrawExpenseList(const ExpenseManager& manager);
    void DrawAddForm();

    void HandleAddForm(ExpenseManager& manager);
    void HandleDeleteExpense(ExpenseManager& manager);

public:
    void Update(ExpenseManager& manager);
    void Draw(const ExpenseManager& manager);
};

#endif
