#include "ui.h"
#include "raylib.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <ctime>

namespace
{
    const Color Background{244, 247, 251, 255};
    const Color Ink{31, 41, 55, 255};
    const Color Muted{125, 137, 153, 255};
    const Color Navy{25, 35, 54, 255};
    const Color Blue{67, 111, 230, 255};
    const Color Border{231, 236, 243, 255};
    const Color CategoryColors[5] =
    {
        {69, 139, 230, 255},
        {37, 166, 145, 255},
        {230, 166, 64, 255},
        {177, 105, 220, 255},
        {120, 139, 161, 255}
    };

    void DrawCard(Rectangle bounds)
    {
        DrawRectangleRounded(
            Rectangle{bounds.x + 2, bounds.y + 4, bounds.width, bounds.height},
            0.12f, 10, Color{24, 39, 65, 14});
        DrawRectangleRounded(bounds, 0.12f, 10, RAYWHITE);
    }

    int GetCategoryIndex(const char* category)
    {
        const char* names[] = {"Food", "Transport", "Bills", "Shopping", "Others"};
        for (int i = 0; i < 5; ++i)
        {
            if (strcmp(category, names[i]) == 0)
                return i;
        }
        return 4;
    }
}

void ExpenseUI::Update(ExpenseManager& manager)
{
    if (IsKeyPressed(KEY_N))
        showAddForm = !showAddForm;

    HandleAddForm(manager);
    HandleDeleteExpense(manager);
}

void ExpenseUI::Draw(const ExpenseManager& manager)
{
    ClearBackground(Background);
    DrawSidebar();

    if (showAddForm)
        DrawAddForm();
    else
    {
        DrawDashboard(manager);
        DrawExpenseList(manager);
    }
}

void ExpenseUI::DrawSidebar()
{
    DrawRectangle(0, 0, 220, GetScreenHeight(), Navy);
    DrawRectangle(0, 0, 5, GetScreenHeight(), Blue);

    DrawCircle(42, 43, 17, Blue);
    DrawText("$", 34, 30, 25, RAYWHITE);
    DrawText("Pennywise", 70, 30, 21, RAYWHITE);
    DrawText("PERSONAL FINANCE", 24, 82, 11, Color{155, 169, 190, 255});

    DrawText("WORKSPACE", 24, 126, 11, Color{155, 169, 190, 255});
    DrawRectangleRounded(Rectangle{14, 148, 192, 46}, 0.18f, 8, Color{48, 65, 94, 255});
    DrawRectangleRounded(Rectangle{14, 158, 3, 26}, 0.5f, 6, Blue);
    DrawText("Dashboard", 44, 162, 16, RAYWHITE);

    Rectangle addButton{16, 215, 188, 46};
    bool hovered = CheckCollisionPointRec(GetMousePosition(), addButton);
    DrawRectangleRounded(addButton, 0.18f, 8, hovered ? Color{83, 126, 242, 255} : Blue);
    DrawText("+", 32, 225, 24, RAYWHITE);
    DrawText("Add expense", 60, 230, 15, RAYWHITE);
    if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        showAddForm = true;

    DrawText("Press N to quickly open the form", 22, GetScreenHeight() - 34, 11,
             Color{155, 169, 190, 255});
}

void ExpenseUI::DrawDashboard(const ExpenseManager& manager)
{
    DrawRectangle(220, 0, GetScreenWidth() - 220, 86, RAYWHITE);
    DrawLine(220, 85, GetScreenWidth(), 85, Border);
    DrawText("Dashboard", 250, 20, 25, Ink);
    DrawText("A clear view of where your money goes.", 250, 53, 13, Muted);

    const vector<Expense>& expenses = manager.GetExpenses();
    float total = manager.GetTotalExpenses();
    float average = expenses.empty() ? 0.0f : total / static_cast<float>(expenses.size());

    const Rectangle cards[] =
    {
        {250, 108, 220, 100},
        {488, 108, 220, 100},
        {726, 108, 224, 100}
    };
    for (Rectangle card : cards)
        DrawCard(card);

    DrawText("TOTAL SPENT", 270, 127, 11, Muted);
    char amountText[64];
    snprintf(amountText, sizeof(amountText), "$%.2f", total);
    DrawText(amountText, 270, 151, 26, Ink);
    DrawCircle(435, 157, 17, Color{232, 240, 255, 255});
    DrawText("$", 429, 146, 21, Blue);

    DrawText("RECORDED EXPENSES", 508, 127, 11, Muted);
    char countText[32];
    snprintf(countText, sizeof(countText), "%d", static_cast<int>(expenses.size()));
    DrawText(countText, 508, 151, 26, Ink);
    DrawCircle(673, 157, 17, Color{230, 247, 241, 255});
    DrawText("#", 666, 146, 21, Color{37, 166, 145, 255});

    DrawText("AVERAGE PER ITEM", 746, 127, 11, Muted);
    snprintf(amountText, sizeof(amountText), "$%.2f", average);
    DrawText(amountText, 746, 151, 26, Ink);
    DrawCircle(915, 157, 17, Color{255, 244, 225, 255});
    DrawText("~", 908, 145, 22, Color{210, 145, 38, 255});

    DrawCard(Rectangle{250, 226, 700, 96});
    DrawText("Spending by category", 270, 240, 15, Ink);

    float categoryTotals[5] = {};
    for (const Expense& expense : expenses)
        categoryTotals[GetCategoryIndex(expense.category.c_str())] += expense.amount;
    float maxCategory = *max_element(categoryTotals, categoryTotals + 5);

    for (int i = 0; i < 5; ++i)
    {
        float x = 270.0f + i * 133.0f;
        DrawCircle(static_cast<int>(x + 5), 278, 4, CategoryColors[i]);
        DrawText(categories[i], static_cast<int>(x + 15), 270, 12, Muted);

        char categoryAmount[32];
        snprintf(categoryAmount, sizeof(categoryAmount), "$%.0f", categoryTotals[i]);
        DrawText(categoryAmount, static_cast<int>(x), 289, 14, Ink);

        DrawRectangleRounded(Rectangle{x, 310, 112, 4}, 0.5f, 4, Border);
        float ratio = maxCategory > 0.0f ? categoryTotals[i] / maxCategory : 0.0f;
        if (ratio > 0.0f)
            DrawRectangleRounded(Rectangle{x, 310, 112 * ratio, 4}, 0.5f, 4, CategoryColors[i]);
    }
}

void ExpenseUI::DrawExpenseList(const ExpenseManager& manager)
{
    const vector<Expense>& expenses = manager.GetExpenses();
    DrawCard(Rectangle{250, 340, 700, 286});

    DrawText("Recent expenses", 270, 355, 16, Ink);
    char countLabel[40];
    snprintf(countLabel, sizeof(countLabel), "%d items", static_cast<int>(expenses.size()));
    DrawText(countLabel, 855, 358, 12, Muted);

    DrawRectangleRounded(Rectangle{266, 386, 668, 27}, 0.2f, 6, Background);
    DrawText("DESCRIPTION", 278, 394, 10, Muted);
    DrawText("CATEGORY", 520, 394, 10, Muted);
    DrawText("DATE", 650, 394, 10, Muted);
    DrawText("AMOUNT", 762, 394, 10, Muted);

    const int visibleCount = min(static_cast<int>(expenses.size()), 8);
    for (int i = 0; i < visibleCount; ++i)
    {
        const Expense& expense = expenses[i];
        int y = 419 + i * 24;
        if (i > 0)
            DrawLine(276, y - 3, 924, y - 3, Color{240, 243, 247, 255});

        string name = expense.name;
        if (name.length() > 25)
            name = name.substr(0, 22) + "...";
        DrawText(name.c_str(), 278, y, 13, Ink);

        int categoryIndex = GetCategoryIndex(expense.category.c_str());
        DrawCircle(525, y + 8, 3, CategoryColors[categoryIndex]);
        DrawText(expense.category.c_str(), 534, y, 12, Muted);
        DrawText(expense.date.c_str(), 650, y, 12, Muted);

        char rowAmount[32];
        snprintf(rowAmount, sizeof(rowAmount), "$%.2f", expense.amount);
        DrawText(rowAmount, 762, y, 13, Ink);

        Rectangle deleteButton{874, static_cast<float>(y - 3), 50, 20};
        bool hovered = CheckCollisionPointRec(GetMousePosition(), deleteButton);
        DrawRectangleRounded(deleteButton, 0.25f, 6,
                             hovered ? Color{255, 232, 232, 255} : Color{255, 243, 243, 255});
        DrawText("Delete", 881, y + 1, 10, Color{195, 74, 74, 255});
    }

    if (expenses.empty())
    {
        DrawCircle(600, 486, 23, Color{238, 243, 251, 255});
        DrawText("$", 592, 472, 27, Blue);
        DrawText("No expenses yet", 536, 519, 15, Ink);
        DrawText("Choose Add expense to record your first one.", 478, 541, 12, Muted);
    }
    else if (expenses.size() > 8)
    {
        DrawText("Showing the 8 most recent entries", 270, 613, 10, Muted);
    }
}

void ExpenseUI::DrawAddForm()
{
    DrawRectangle(220, 0, GetScreenWidth() - 220, GetScreenHeight(), Background);
    DrawRectangle(220, 0, GetScreenWidth() - 220, 86, RAYWHITE);
    DrawLine(220, 85, GetScreenWidth(), 85, Border);
    DrawText("Add an expense", 250, 20, 25, Ink);
    DrawText("Enter the details below, then save your entry.", 250, 53, 13, Muted);

    DrawCard(Rectangle{250, 108, 700, 500});
    DrawText("Expense details", 278, 132, 17, Ink);
    DrawText("NAME", 280, 181, 11, Muted);
    DrawText("AMOUNT", 600, 181, 11, Muted);

    Rectangle nameBox{280, 204, 290, 46};
    Rectangle amountBox{600, 204, 315, 46};
    DrawRectangleRounded(nameBox, 0.15f, 8, RAYWHITE);
    DrawRectangleRounded(amountBox, 0.15f, 8, RAYWHITE);
    DrawRectangleRoundedLines(nameBox, 0.15f, 8, editingAmount ? Border : Blue);
    DrawRectangleRoundedLines(amountBox, 0.15f, 8, editingAmount ? Blue : Border);
    DrawText(expenseName[0] ? expenseName : "e.g. Coffee with a friend", 295, 218, 14,
             expenseName[0] ? Ink : Muted);
    DrawText(expenseAmount[0] ? expenseAmount : "0.00", 615, 218, 14,
             expenseAmount[0] ? Ink : Muted);

    if (editingAmount && ((static_cast<int>(GetTime() * 2) % 2) == 0))
    {
        int textWidth = MeasureText(expenseAmount, 14);
        DrawLine(615 + textWidth + 2, 214, 615 + textWidth + 2, 237, Blue);
    }
    else if (!editingAmount && ((static_cast<int>(GetTime() * 2) % 2) == 0))
    {
        int textWidth = MeasureText(expenseName, 14);
        DrawLine(295 + textWidth + 2, 214, 295 + textWidth + 2, 237, Blue);
    }

    DrawText("CATEGORY", 280, 282, 11, Muted);
    for (int i = 0; i < 5; ++i)
    {
        Rectangle chip{280.0f + i * 126.0f, 307.0f, 112.0f, 42.0f};
        bool selected = i == selectedCategory;
        bool hovered = CheckCollisionPointRec(GetMousePosition(), chip);
        DrawRectangleRounded(chip, 0.18f, 8,
                             selected ? Color{232, 240, 255, 255} :
                             (hovered ? Background : RAYWHITE));
        DrawRectangleRoundedLines(chip, 0.18f, 8, selected ? Blue : Border);
        DrawCircle(static_cast<int>(chip.x + 17), 328, 4, CategoryColors[i]);
        DrawText(categories[i], static_cast<int>(chip.x + 28), 321, 12,
                 selected ? Blue : Ink);
    }

    DrawRectangleRounded(Rectangle{280, 386, 635, 55}, 0.12f, 8, Color{247, 249, 252, 255});
    DrawText("TIP", 296, 396, 10, Blue);
    DrawText("Click a field to edit it. Press Tab to switch fields; Enter to save.", 296, 414, 12, Muted);

    Rectangle cancel{665, 520, 112, 42};
    Rectangle save{790, 520, 125, 42};
    bool cancelHover = CheckCollisionPointRec(GetMousePosition(), cancel);
    bool saveHover = CheckCollisionPointRec(GetMousePosition(), save);
    DrawRectangleRounded(cancel, 0.18f, 8, cancelHover ? Background : RAYWHITE);
    DrawRectangleRoundedLines(cancel, 0.18f, 8, Border);
    DrawText("Cancel", 696, 533, 14, Muted);
    DrawRectangleRounded(save, 0.18f, 8, saveHover ? Color{83, 126, 242, 255} : Blue);
    DrawText("Save expense", 808, 533, 13, RAYWHITE);
}

void ExpenseUI::HandleAddForm(ExpenseManager& manager)
{
    if (!showAddForm)
        return;

    Rectangle nameBox{280, 204, 290, 46};
    Rectangle amountBox{600, 204, 315, 46};
    Vector2 mouse = GetMousePosition();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (CheckCollisionPointRec(mouse, nameBox))
            editingAmount = false;
        else if (CheckCollisionPointRec(mouse, amountBox))
            editingAmount = true;

        for (int i = 0; i < 5; ++i)
        {
            Rectangle chip{280.0f + i * 126.0f, 307.0f, 112.0f, 42.0f};
            if (CheckCollisionPointRec(mouse, chip))
                selectedCategory = i;
        }

        if (CheckCollisionPointRec(mouse, Rectangle{665, 520, 112, 42}))
        {
            showAddForm = false;
            saveRequested = false;
        }
        if (CheckCollisionPointRec(mouse, Rectangle{790, 520, 125, 42}))
            saveRequested = true;
    }

    if (IsKeyPressed(KEY_TAB))
        editingAmount = !editingAmount;

    char* field = editingAmount ? expenseAmount : expenseName;
    int maxLength = editingAmount ? 31 : 63;
    int fieldLength = static_cast<int>(strlen(field));
    int key = GetCharPressed();
    while (key > 0)
    {
        bool validAmountCharacter = !editingAmount ||
            ((key >= '0' && key <= '9') || (key == '.' && strchr(field, '.') == nullptr));
        if (fieldLength < maxLength && validAmountCharacter)
        {
            field[fieldLength++] = static_cast<char>(key);
            field[fieldLength] = '\0';
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && fieldLength > 0)
        field[fieldLength - 1] = '\0';
    if (IsKeyPressed(KEY_ENTER))
        saveRequested = true;
    if (!saveRequested)
        return;

    saveRequested = false;
    if (expenseName[0] == '\0' || expenseAmount[0] == '\0')
        return;

    try
    {
        Expense expense;
        expense.name = expenseName;
        expense.amount = stof(expenseAmount);
        if (expense.amount < 0.0f)
            return;
        expense.category = categories[selectedCategory];

        time_t now = time(nullptr);
        tm localTime{};
        localtime_s(&localTime, &now);
        char date[11];
        strftime(date, sizeof(date), "%Y-%m-%d", &localTime);
        expense.date = date;

        manager.AddExpense(expense);
        expenseName[0] = '\0';
        expenseAmount[0] = '\0';
        selectedCategory = 0;
        editingAmount = false;
        showAddForm = false;
    }
    catch (...)
    {
    }
}

void ExpenseUI::HandleDeleteExpense(ExpenseManager& manager)
{
    if (showAddForm || !IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return;

    Vector2 mouse = GetMousePosition();
    const vector<Expense>& expenses = manager.GetExpenses();
    const int visibleCount = min(static_cast<int>(expenses.size()), 8);
    for (int i = 0; i < visibleCount; ++i)
    {
        Rectangle button{874, 416.0f + i * 24.0f, 50, 20};
        if (CheckCollisionPointRec(mouse, button))
        {
            manager.DeleteExpense(i);
            break;
        }
    }
}
