#include "LogicTestHelpers.h"

TEST_F(GameTest, Hint_With9TurnsLeftIsRefused)
{
    StartGameWithKnownSecret();
    GuessWrong(1);

    EXPECT_EQ(game->StartSpecialEvent(), "Too Many Lives");
    EXPECT_EQ(game->GetRemainingTurns(), 9);
}

TEST_F(GameTest, Hint_With8TurnsLeftReturnsTheLastCategoryAndCosts2Turns)
{
    StartGameWithKnownSecret();
    GuessWrong(2);

    EXPECT_EQ(game->StartSpecialEvent(), "Brown");
    EXPECT_EQ(game->GetRemainingTurns(), 6);
}

TEST_F(GameTest, Hint_With3TurnsLeftIsStillGiven)
{
    StartGameWithKnownSecret();
    GuessWrong(7);

    EXPECT_EQ(game->StartSpecialEvent(), "Brown");
    EXPECT_EQ(game->GetRemainingTurns(), 1);
}

TEST_F(GameTest, Hint_With2TurnsLeftIsRefused)
{
    StartGameWithKnownSecret();
    GuessWrong(8);

    EXPECT_EQ(game->StartSpecialEvent(), "Not Enough Lives");
    EXPECT_EQ(game->GetRemainingTurns(), 2);
}

TEST_F(GameTest, Compare_CorrectGuessGetsYesEverywhere)
{
    StartGameWithKnownSecret();
    game->GuessItem("Oak Planks");

    EXPECT_EQ(LastGuessStatuses(), (std::vector<Status>{ YES, YES, YES }));
}

TEST_F(GameTest, Compare_SameGameButOtherPropertiesAndPlace)
{
    StartGameWithKnownSecret();
    game->GuessItem("Cobblestone");

    EXPECT_EQ(LastGuessStatuses(), (std::vector<Status>{ YES, NO, NO }));
}

TEST_F(GameTest, Compare_OneCommonPropertyGivesIntermediary)
{
    StartGameWithKnownSecret();
    game->GuessItem("Dirt");

    EXPECT_EQ(LastGuessStatuses(), (std::vector<Status>{ YES, INTERMEDIARY, YES }));
}

TEST_F(GameTest, Compare_OtherGameWithOneCommonProperty)
{
    StartGameWithKnownSecret();
    game->GuessItem("Glowstone");

    EXPECT_EQ(LastGuessStatuses(), (std::vector<Status>{ NO, INTERMEDIARY, NO }));
}

TEST_F(GameTest, Compare_ExtraPropertyStillCountsAsYes)
{
    StartGameWithKnownSecret();
    game->GuessItem("Oak Log");

    EXPECT_EQ(LastGuessStatuses(), (std::vector<Status>{ YES, YES, YES }));
    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::STARTED);
}

TEST_F(GameTest, State_NewGameIsInStandby)
{
    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::STANDBY);
    EXPECT_EQ(game->GetRemainingTurns(), 0);
    EXPECT_EQ(game->GetTotalTurns(), 10);
    EXPECT_EQ(game->GetMaxSaves(), 10);
}

TEST_F(GameTest, State_StartGameGives10TurnsAndPicksASecret)
{
    StartGameWithKnownSecret();

    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::STARTED);
    EXPECT_EQ(game->GetRemainingTurns(), 10);
    EXPECT_TRUE(game->GetGuessedItems().empty());
    ASSERT_NE(game->GetMainItem(), nullptr);
    EXPECT_EQ(game->GetMainItem()->GetName(), "Oak Planks");
}

TEST_F(GameTest, State_CorrectGuessWinsAndAddsTheItemToTheInventory)
{
    StartGameWithKnownSecret();
    game->GuessItem("Oak Planks");

    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::WON);
    EXPECT_EQ(game->GetRemainingTurns(), 0);
    auto inventory = game->GetPlayer()->GetHistory()->GetItems();
    ASSERT_EQ(inventory.size(), 1u);
    EXPECT_EQ(inventory[0]->GetName(), "Oak Planks");
}

TEST_F(GameTest, State_LoadItemsReplacesThePreviousList)
{
    game->LoadItems(allItemsFile);
    ASSERT_EQ(game->GetItems().size(), 5u);

    game->LoadItems(secretItemFile);

    EXPECT_EQ(game->GetItems().size(), 1u);
    EXPECT_TRUE(game->GetItems().contains("Oak Planks"));
}

TEST_F(GameTest, State_LoadItemsReadsTheCategoryNames)
{
    game->LoadItems(allItemsFile);

    size_t second = 1;
    EXPECT_EQ(game->GetCategories(), (std::vector<std::string>{ "Dimension", "Tools", "Color" }));
    EXPECT_EQ(game->GetCategory(second), "Tools");
}

TEST_F(GameTest, State_ItemWithADifferentNumberOfCategoriesIsIgnored)
{
    StartGameWithKnownSecret();
    const std::string oddItemsFile = (testFolder / "odd.json").make_preferred().string();
    WriteFile(oddItemsFile,
        R"({"categories":["Dimension","Tools","Color"],"items":[)"
        R"(["Oak Planks",["Overworld","Axe, Hand","Brown"]],)"
        R"(["TNT",["Overworld","Pickaxe"]]]})");
    game->LoadItems(oddItemsFile);

    game->GuessItem("TNT");

    EXPECT_EQ(game->GetRemainingTurns(), 10);
    EXPECT_TRUE(game->GetGuessedItems().empty());
}

TEST_F(GameTest, Scenario_LostGameWithPlayerMistakes)
{
    game->LoadItems(allItemsFile);
    game->GuessItem("Cobblestone");
    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::STANDBY);
    EXPECT_TRUE(game->GetGuessedItems().empty());

    game->LoadItems(secretItemFile);
    StartGameWithKnownSecret();

    game->GuessItem("Diamond Ore");
    EXPECT_EQ(game->GetRemainingTurns(), 10);
    EXPECT_TRUE(game->GetGuessedItems().empty());

    game->GuessItem("Cobblestone");
    EXPECT_EQ(game->GetRemainingTurns(), 9);
    ASSERT_EQ(game->GetGuessedItems().size(), 1u);
    EXPECT_EQ(game->GetGuessedItems()[0]->GetName(), "Cobblestone");
    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::STARTED);

    GuessWrong(9);
    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::LOST);
    EXPECT_EQ(game->GetRemainingTurns(), 0);
    EXPECT_TRUE(game->GetPlayer()->GetHistory()->GetItems().empty());

    game->GuessItem("Oak Planks");
    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::LOST);
    EXPECT_EQ(game->GetGuessedItems().size(), 10u);
}

TEST_F(GameTest, Scenario_PlayerAsksForTheHintTooOften)
{
    StartGameWithKnownSecret();
    EXPECT_EQ(game->StartSpecialEvent(), "Too Many Lives");
    EXPECT_EQ(game->GetRemainingTurns(), 10);
    EXPECT_FALSE(game->GetHintWasUsed());

    GuessWrong(2);
    EXPECT_EQ(game->StartSpecialEvent(), "Brown");
    EXPECT_EQ(game->GetRemainingTurns(), 6);
    EXPECT_TRUE(game->GetHintWasUsed());

    EXPECT_NE(game->StartSpecialEvent(), "Brown");
    EXPECT_EQ(game->GetRemainingTurns(), 6);

    game->LoadItems(secretItemFile);
    StartGameWithKnownSecret();
    EXPECT_FALSE(game->GetHintWasUsed());

    GuessWrong(2);
    EXPECT_EQ(game->StartSpecialEvent(), "Brown");
    EXPECT_EQ(game->GetRemainingTurns(), 6);
}

TEST_F(GameTest, Scenario_FullSessionLoseThenWinThenReopen)
{
    StartGameWithKnownSecret();
    GuessWrong(2);
    EXPECT_EQ(game->GetRemainingTurns(), 8);

    EXPECT_EQ(game->StartSpecialEvent(), "Brown");
    EXPECT_EQ(game->GetRemainingTurns(), 6);

    GuessWrong(6);
    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::LOST);
    EXPECT_TRUE(game->GetPlayer()->GetHistory()->GetItems().empty());

    game->LoadItems(secretItemFile);
    StartGameWithKnownSecret();
    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::STARTED);
    EXPECT_EQ(game->GetRemainingTurns(), 10);
    EXPECT_TRUE(game->GetGuessedItems().empty());
    EXPECT_FALSE(game->GetHintWasUsed());

    game->GuessItem("Cobblestone");
    EXPECT_EQ(LastGuessStatuses(), (std::vector<Status>{ YES, NO, NO }));

    game->GuessItem("Dirt");
    EXPECT_EQ(LastGuessStatuses(), (std::vector<Status>{ YES, INTERMEDIARY, YES }));

    game->GuessItem("Oak Log");
    EXPECT_EQ(LastGuessStatuses(), (std::vector<Status>{ YES, YES, YES }));
    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::STARTED);
    EXPECT_EQ(game->GetRemainingTurns(), 7);

    game->GuessItem("Oak Planks");
    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::WON);
    EXPECT_EQ(game->GetGuessedItems().size(), 4u);
    auto inventory = game->GetPlayer()->GetHistory()->GetItems();
    ASSERT_EQ(inventory.size(), 1u);
    EXPECT_EQ(inventory[0]->GetName(), "Oak Planks");

    game->GuessItem("Cobblestone");
    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::WON);
    EXPECT_EQ(game->GetGuessedItems().size(), 4u);

    Game reopenedGame(savesFolder);
    reopenedGame.LoadPlayers();
    auto players = reopenedGame.GetPlayers();
    ASSERT_EQ(players.size(), 1u);
    EXPECT_EQ(players[0].first, "Ana");

    reopenedGame.SetPlayer(0);
    auto loadedInventory = reopenedGame.GetPlayer()->GetHistory()->GetItems();
    ASSERT_EQ(loadedInventory.size(), 1u);
    EXPECT_EQ(loadedInventory[0]->GetName(), "Oak Planks");

    reopenedGame.LoadItems(allItemsFile);
    reopenedGame.StartGame();
    EXPECT_EQ(reopenedGame.GetStatus(), IGame::GameStatus::STARTED);
    EXPECT_EQ(reopenedGame.GetRemainingTurns(), 10);
    EXPECT_TRUE(reopenedGame.GetGuessedItems().empty());
    EXPECT_NE(reopenedGame.GetMainItem()->GetName(), "Oak Planks");
    EXPECT_EQ(reopenedGame.GetItems().size(), 4u);
}
