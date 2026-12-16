#include "LogicTestHelpers.h"

TEST_F(GameTest, Defect_LoadingAMissingItemsFileThrows)
{
    EXPECT_THROW(game->LoadItems("this_file_does_not_exist.json"), std::exception);
}

TEST_F(GameTest, Defect_LoadingAnItemsFileInTheOldFormatThrows)
{
    const std::string oldFormatFile = (testFolder / "old.json").make_preferred().string();
    WriteFile(oldFormatFile, R"([["Oak Planks",["Overworld","Axe, Hand","Brown"]]])");

    EXPECT_THROW(game->LoadItems(oldFormatFile), std::exception);
}

TEST_F(GameTest, Defect_SameWrongGuessManyTimesStillEndsAfter10)
{
    StartGameWithKnownSecret();
    for (int i = 0; i < 50; i++)
        game->GuessItem("Cobblestone");

    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::LOST);
    EXPECT_EQ(game->GetGuessedItems().size(), 10u);
    EXPECT_EQ(game->GetRemainingTurns(), 0);
}

TEST_F(GameTest, Defect_AskingForAnUnknownItemDoesNotAddIt)
{
    game->LoadItems(allItemsFile);
    const size_t sizeBefore = game->GetItems().size();

    EXPECT_EQ(game->GetItem("Diamond Ore"), nullptr);
    EXPECT_EQ(game->GetItems().size(), sizeBefore);
}

TEST_F(GameTest, Defect_LastTurnWithAllGreenButWrongItemIsALoss)
{
    StartGameWithKnownSecret();
    GuessWrong(9);
    game->GuessItem("Oak Log");

    EXPECT_EQ(game->GetStatus(), IGame::GameStatus::LOST);
    EXPECT_TRUE(game->GetPlayer()->GetHistory()->GetItems().empty());
}

TEST(Logic_Defects, SplitOfAnEmptyTextReturnsAnEmptySet)
{
    auto result = Item::Split("", ", ");
    EXPECT_TRUE(result.empty());
}

TEST_F(GameTest, Defect_RemovingAListenerThatWasNeverAddedIsSafe)
{
    auto registered = std::make_shared<MockListener>();
    auto stranger = std::make_shared<MockListener>();
    game->AddListener(registered);

    game->RemoveListener(stranger);

    EXPECT_CALL(*registered, OnChange()).Times(1);
    game->NotifyAll();
}

TEST(Logic_Defects, StartGameWithoutAPlayerDoesNotStart)
{
    Game gameWithoutPlayer(".");
    gameWithoutPlayer.StartGame();
    EXPECT_EQ(gameWithoutPlayer.GetStatus(), IGame::GameStatus::STANDBY);
}

TEST_F(GameTest, Defect_StartGameWhenEveryItemWasWonDoesNotStart)
{
    StartGameWithKnownSecret();
    game->GuessItem("Oak Planks");

    game->LoadItems(secretItemFile);
    game->StartGame();

    EXPECT_NE(game->GetStatus(), IGame::GameStatus::STARTED);
}