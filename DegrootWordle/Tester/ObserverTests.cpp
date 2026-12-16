#include "LogicTestHelpers.h"

using ::testing::AtLeast;

TEST_F(GameTest, Observer_ListenerIsNotifiedOnce)
{
    auto listener = std::make_shared<MockListener>();
    game->AddListener(listener);

    EXPECT_CALL(*listener, OnChange()).Times(1);

    game->NotifyAll();
}

TEST_F(GameTest, Observer_AllListenersAreNotified)
{
    auto mainWindow = std::make_shared<MockListener>();
    auto inventoryWindow = std::make_shared<MockListener>();
    game->AddListener(mainWindow);
    game->AddListener(inventoryWindow);

    EXPECT_CALL(*mainWindow, OnChange()).Times(1);
    EXPECT_CALL(*inventoryWindow, OnChange()).Times(1);

    game->NotifyAll();
}

TEST_F(GameTest, Observer_RemovedListenerIsNoLongerNotified)
{
    auto stays = std::make_shared<MockListener>();
    auto leaves = std::make_shared<MockListener>();
    game->AddListener(stays);
    game->AddListener(leaves);

    game->RemoveListener(leaves);

    EXPECT_CALL(*stays, OnChange()).Times(1);
    EXPECT_CALL(*leaves, OnChange()).Times(0);

    game->NotifyAll();
}

TEST_F(GameTest, Observer_NoListenersIsNotAProblem)
{
    EXPECT_NO_THROW(game->NotifyAll());
}

TEST_F(GameTest, Observer_GuessNotifiesTheListeners)
{
    StartGameWithKnownSecret();
    auto listener = std::make_shared<MockListener>();
    game->AddListener(listener);

    EXPECT_CALL(*listener, OnChange()).Times(AtLeast(1));

    game->GuessItem("Cobblestone");
}

TEST_F(GameTest, Observer_StartGameNotifiesTheListeners)
{
    auto listener = std::make_shared<MockListener>();
    game->AddListener(listener);

    EXPECT_CALL(*listener, OnChange()).Times(AtLeast(1));

    game->StartGame();
}

TEST_F(GameTest, Observer_HintNotifiesTheListeners)
{
    StartGameWithKnownSecret();
    GuessWrong(2);
    auto listener = std::make_shared<MockListener>();
    game->AddListener(listener);

    EXPECT_CALL(*listener, OnChange()).Times(AtLeast(1));

    game->StartSpecialEvent();
}

TEST_F(GameTest, Observer_LoadingItemsNotifiesTheListeners)
{
    auto listener = std::make_shared<MockListener>();
    game->AddListener(listener);

    EXPECT_CALL(*listener, OnChange()).Times(AtLeast(1));

    game->LoadItems(allItemsFile);
}
