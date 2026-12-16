#include "LogicTestHelpers.h"

TEST(Logic_Item, ReturnsTheDataGivenInTheConstructor)
{
    std::vector<std::string> categories = { "Overworld", "Axe, Hand", "Brown" };
    size_t size = categories.size();

    Item item("Oak Planks", categories, size);

    size_t first = 0;
    size_t last = 2;
    EXPECT_EQ(item.GetName(), "Oak Planks");
    EXPECT_EQ(item.GetCategoriesSize(), 3u);
    EXPECT_EQ(item.GetCategories(), categories);
    EXPECT_EQ(item.GetCategory(first), "Overworld");
    EXPECT_EQ(item.GetCategory(last), "Brown");
}

TEST(Logic_Item, SplitWorksForSequencesOfDifferentSizes)
{
    auto three = Item::Split("Axe, Pickaxe, Shovel", ", ");
    EXPECT_EQ(three.size(), 3u);
    EXPECT_TRUE(three.contains("Axe"));
    EXPECT_TRUE(three.contains("Pickaxe"));
    EXPECT_TRUE(three.contains("Shovel"));

    auto one = Item::Split("Brown", ", ");
    EXPECT_EQ(one.size(), 1u);
    EXPECT_TRUE(one.contains("Brown"));

    auto duplicates = Item::Split("Axe, Axe", ", ");
    EXPECT_EQ(duplicates.size(), 1u);
}

TEST(Logic_GuessedItem, KeepsTheStatusOfEveryCategory)
{
    std::vector<std::string> categories = { "Overworld", "Pickaxe", "Gray" };
    size_t size = categories.size();
    std::vector<Status> statuses = { YES, INTERMEDIARY, NO };

    GuessedItem guess("Cobblestone", categories, size, statuses);

    size_t first = 0, second = 1, third = 2;
    EXPECT_EQ(guess.GetName(), "Cobblestone");
    EXPECT_EQ(guess.GetCategoriesSize(), 3u);
    EXPECT_EQ(guess.GetGuessedCategoriesStatus(), statuses);
    EXPECT_EQ(guess.GetGuessedCategoryStatus(first), YES);
    EXPECT_EQ(guess.GetGuessedCategoryStatus(second), INTERMEDIARY);
    EXPECT_EQ(guess.GetGuessedCategoryStatus(third), NO);
}

TEST(Logic_GuessedItem, KeepsCategoriesAndGuessedProperties)
{
    std::vector<std::string> categories = { "Overworld", "Axe, Hand", "Brown" };
    size_t size = categories.size();
    std::vector<std::string> properties = { "Axe", "Hand" };
    std::vector<Status> statuses = { YES, YES, YES };

    GuessedItem guess("Oak Planks", categories, size, properties, statuses);

    size_t first = 0, second = 1, last = 2;
    EXPECT_EQ(guess.GetCategory(first), "Overworld");
    EXPECT_EQ(guess.GetCategory(last), "Brown");
    EXPECT_EQ(guess.GetGuessedProperties(), properties);
    EXPECT_EQ(guess.GetGuessedProperty(first), "Axe");
    EXPECT_EQ(guess.GetGuessedProperty(second), "Hand");
}

TEST(Logic_GuessedItem, SavingToJsonAndLoadingBackKeepsAllData)
{
    std::vector<std::string> categories = { "Overworld", "Pickaxe", "Gray" };
    size_t size = categories.size();
    std::vector<std::string> properties = { "Pickaxe" };
    std::vector<Status> statuses = { YES, INTERMEDIARY, NO };
    GuessedItem original("Cobblestone", categories, size, properties, statuses);

    json saved;
    original.to_json(saved, original);
    std::vector<std::string> noCategories = {};
    size_t noSize = 0;
    GuessedItem loaded("", noCategories, noSize);
    loaded.from_json(saved, loaded);

    EXPECT_EQ(loaded.GetName(), "Cobblestone");
    EXPECT_EQ(loaded.GetCategories(), categories);
    EXPECT_EQ(loaded.GetGuessedProperties(), properties);
    EXPECT_EQ(loaded.GetGuessedCategoriesStatus(), statuses);
}

TEST(Logic_Inventory, StartsEmptyAndKeepsAddedItemsInOrder)
{
    Inventory inventory;
    EXPECT_TRUE(inventory.GetItems().empty());

    std::vector<std::string> categories = { "Overworld" };
    size_t size = 1;
    auto first = std::make_shared<GuessedItem>("Oak Planks", categories, size);
    auto second = std::make_shared<GuessedItem>("Oak Log", categories, size);

    inventory.AddItem(first);
    inventory.AddItem(second);

    size_t position0 = 0, position1 = 1;
    EXPECT_EQ(inventory.GetItems().size(), 2u);
    EXPECT_EQ(inventory.GetItem(position0), first);
    EXPECT_EQ(inventory.GetItem(position1), second);
}

TEST(Logic_Inventory, SavingToJsonAndLoadingBackKeepsAllData)
{
    std::vector<std::string> categories = { "Overworld", "Axe, Hand", "Brown" };
    size_t size = categories.size();
    std::vector<std::string> properties = {};
    std::vector<Status> statuses = { YES, YES, YES };
    Inventory original;
    original.AddItem(std::make_shared<GuessedItem>("Oak Planks", categories, size, properties, statuses));

    json saved;
    original.to_json(saved, original);
    Inventory loaded;
    loaded.from_json(saved, loaded);

    ASSERT_EQ(loaded.GetItems().size(), 1u);
    auto item = loaded.GetItems()[0];
    EXPECT_EQ(item->GetName(), "Oak Planks");
    EXPECT_EQ(item->GetCategories(), categories);
    EXPECT_EQ(item->GetGuessedCategoriesStatus(), statuses);
}

TEST(Logic_Player, AddToHistoryForwardsTheItemToTheHistory)
{
    auto history = std::make_shared<MockHistory>();
    Player player("Ana", history, "Saves\\Ana.json");

    std::vector<std::string> categories = { "Overworld" };
    size_t size = 1;
    std::shared_ptr<IGuessedItem> item = std::make_shared<GuessedItem>("Oak Planks", categories, size);

    EXPECT_CALL(*history, AddItem(item)).Times(1);

    player.AddToHistory(item);
}

TEST(Logic_Player, ReturnsNameSavePathAndHistory)
{
    auto history = std::make_shared<MockHistory>();
    Player player("Ana", history, "Saves\\Ana.json");

    EXPECT_EQ(player.GetName(), "Ana");
    EXPECT_EQ(player.GetSavePath(), "Saves\\Ana.json");
    EXPECT_EQ(player.GetHistory(), history);
}
