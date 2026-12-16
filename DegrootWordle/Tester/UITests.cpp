#include <gtest/gtest.h>

#include "MainWindow.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

class MainWindowTestAccess
{
public:
    static Color GuessCellColor(MainWindow& window, int state)
    {
        return window.GetGuessCellColor(state);
    }

    static bool IsInside(MainWindow& window, Vector2 point, Rectangle rectangle)
    {
        return window.IsInsideRectangle(point, rectangle);
    }

    static std::string ToLower(MainWindow& window, const std::string& text)
    {
        return window.ToLower(text);
    }

    static std::vector<std::string> Suggestions(MainWindow& window,
        const std::unordered_map<std::string, std::shared_ptr<IItem>>& items, const std::string& text,
        const std::vector<std::shared_ptr<IGuessedItem>>& guesses)
    {
        return window.FindItemSuggestions(items, text, guesses);
    }
};

static bool SameColor(Color first, Color second)
{
    return first.r == second.r && first.g == second.g &&
           first.b == second.b && first.a == second.a;
}

static std::shared_ptr<IItem> MakeItem(const std::string& name)
{
    std::vector<std::string> categories = { "Overworld" };
    size_t size = categories.size();
    return std::make_shared<Item>(name, categories, size);
}

static std::shared_ptr<IGuessedItem> MakeGuess(const std::string& name)
{
    std::vector<std::string> categories = { "Overworld" };
    size_t size = categories.size();
    return std::make_shared<GuessedItem>(name, categories, size);
}

TEST(UI_GuessCellColor, ReturnsTheColorThatMatchesTheStatus)
{
    MainWindow window;
    const Color green  = { 61, 133, 69, 255 };
    const Color yellow = { 185, 143, 48, 255 };
    const Color red    = { 142, 59, 54, 255 };

    EXPECT_TRUE(SameColor(MainWindowTestAccess::GuessCellColor(window, IGuessedItem::YES), green));
    EXPECT_TRUE(SameColor(MainWindowTestAccess::GuessCellColor(window, IGuessedItem::INTERMEDIARY), yellow));
    EXPECT_TRUE(SameColor(MainWindowTestAccess::GuessCellColor(window, IGuessedItem::NO), red));
    EXPECT_TRUE(SameColor(MainWindowTestAccess::GuessCellColor(window, 7), red));
    EXPECT_TRUE(SameColor(MainWindowTestAccess::GuessCellColor(window, -1), red));
}

TEST(UI_InsideRectangle, DetectsPointsInsideOnTheEdgeAndOutside)
{
    MainWindow window;
    const Rectangle button = { 100.0f, 50.0f, 200.0f, 40.0f };

    EXPECT_TRUE(MainWindowTestAccess::IsInside(window, { 200.0f, 70.0f }, button));
    EXPECT_TRUE(MainWindowTestAccess::IsInside(window, { 100.0f, 50.0f }, button));
    EXPECT_TRUE(MainWindowTestAccess::IsInside(window, { 300.0f, 90.0f }, button));
    EXPECT_TRUE(MainWindowTestAccess::IsInside(window, { 300.0f, 70.0f }, button));

    EXPECT_FALSE(MainWindowTestAccess::IsInside(window, { 99.0f, 70.0f }, button));
    EXPECT_FALSE(MainWindowTestAccess::IsInside(window, { 301.0f, 70.0f }, button));
    EXPECT_FALSE(MainWindowTestAccess::IsInside(window, { 200.0f, 49.0f }, button));
    EXPECT_FALSE(MainWindowTestAccess::IsInside(window, { 200.0f, 91.0f }, button));
}

TEST(UI_ItemSuggestions, SuggestsMatchingItemsThatWereNotGuessedYet)
{
    MainWindow window;
    std::unordered_map<std::string, std::shared_ptr<IItem>> items = {
        { "Oak Planks", MakeItem("Oak Planks") },
        { "Oak Log", MakeItem("Oak Log") },
        { "Cobblestone", MakeItem("Cobblestone") }
    };
    std::vector<std::shared_ptr<IGuessedItem>> noGuesses = {};
    std::vector<std::shared_ptr<IGuessedItem>> oakLogGuessed = { MakeGuess("Oak Log") };

    EXPECT_EQ(MainWindowTestAccess::ToLower(window, "GrAsS BlOcK"), "grass block");

    EXPECT_TRUE(MainWindowTestAccess::Suggestions(window, items, "", noGuesses).empty());
    EXPECT_TRUE(MainWindowTestAccess::Suggestions(window, items, "diamond", noGuesses).empty());

    EXPECT_EQ(MainWindowTestAccess::Suggestions(window, items, "plank", noGuesses),
              (std::vector<std::string>{ "Oak Planks" }));
    EXPECT_EQ(MainWindowTestAccess::Suggestions(window, items, "PLANK", noGuesses),
              (std::vector<std::string>{ "Oak Planks" }));
    EXPECT_EQ(MainWindowTestAccess::Suggestions(window, items, "stone", noGuesses),
              (std::vector<std::string>{ "Cobblestone" }));

    auto withOak = MainWindowTestAccess::Suggestions(window, items, "oak", noGuesses);
    EXPECT_EQ(withOak.size(), 2u);

    auto withOakAfterGuess = MainWindowTestAccess::Suggestions(window, items, "oak", oakLogGuessed);
    EXPECT_EQ(withOakAfterGuess, (std::vector<std::string>{ "Oak Planks" }));
}
