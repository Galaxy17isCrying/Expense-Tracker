
#include "raylib.h"

#include "expense.h"
#include "ui.h"

using namespace std;

int main()
{
    const int screenWidth = 1000;
    const int screenHeight = 650;

    InitWindow(
        screenWidth,
        screenHeight,
        "Personal Expense Tracker"
    );

    SetTargetFPS(60);

    ExpenseManager manager;
    ExpenseUI ui;

    manager.LoadExpenses();

    while (!WindowShouldClose())
    {
        ui.Update(manager);

        BeginDrawing();

        ui.Draw(manager);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
