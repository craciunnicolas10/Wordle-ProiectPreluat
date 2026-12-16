#pragma once

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <filesystem>
#include <fstream>
#include <memory>
#include <string>

#include "Game.h"
#include "Item.h"
#include "GuessedItem.h"
#include "Inventory.h"
#include "Player.h"

class MockListener : public IListener
{
public:
    MOCK_METHOD(void, OnChange, (), (override));
};

class MockHistory : public IHistory
{
public:
    MOCK_METHOD(std::vector<std::shared_ptr<IGuessedItem>>, GetItems, (), (override));
    MOCK_METHOD(std::shared_ptr<IGuessedItem>, GetItem, (size_t& position), (override));
    MOCK_METHOD(void, AddItem, (std::shared_ptr<IGuessedItem> item), (override));
};

class GameTest : public ::testing::Test
{
protected:
    std::filesystem::path testFolder;
    std::string savesFolder;
    std::string secretItemFile;
    std::string allItemsFile;
    std::unique_ptr<Game> game;

    void SetUp() override
    {
        const std::string testName =
            ::testing::UnitTest::GetInstance()->current_test_info()->name();
        testFolder = std::filesystem::temp_directory_path() / "DegrootWordleTests" / testName;
        std::filesystem::remove_all(testFolder);
        std::filesystem::create_directories(testFolder / "Saves");

        savesFolder = (testFolder / "Saves").make_preferred().string();
        secretItemFile = (testFolder / "secret.json").make_preferred().string();
        allItemsFile = (testFolder / "all.json").make_preferred().string();

        WriteFile(secretItemFile,
            R"({"categories":["Dimension","Tools","Color"],"items":[)"
            R"(["Oak Planks",["Overworld","Axe, Hand","Brown"]]]})");
        WriteFile(allItemsFile,
            R"({"categories":["Dimension","Tools","Color"],"items":[)"
            R"(["Oak Planks",["Overworld","Axe, Hand","Brown"]],)"
            R"(["Cobblestone",["Overworld","Pickaxe","Gray"]],)"
            R"(["Dirt",["Overworld","Shovel, Hand","Brown"]],)"
            R"(["Glowstone",["Nether","Pickaxe, Hand","Yellow"]],)"
            R"(["Oak Log",["Overworld","Axe, Hand","Brown, Beige"]]]})");

        game = std::make_unique<Game>(savesFolder);
        game->LoadItems(secretItemFile);
        game->AddPlayer("Ana");
    }

    void TearDown() override
    {
        game.reset();
        std::error_code ignored;
        std::filesystem::remove_all(testFolder, ignored);
    }

    void StartGameWithKnownSecret()
    {
        game->StartGame();
        game->LoadItems(allItemsFile);
    }

    void GuessWrong(int count)
    {
        for (int i = 0; i < count; i++)
            game->GuessItem("Cobblestone");
    }

    std::vector<IGuessedItem::GuessStatus> LastGuessStatuses()
    {
        return game->GetGuessedItems().back()->GetGuessedCategoriesStatus();
    }

    static void WriteFile(const std::string& path, const std::string& content)
    {
        std::ofstream file(path);
        file << content;
    }
};

using Status = IGuessedItem::GuessStatus;
constexpr Status YES = IGuessedItem::GuessStatus::YES;
constexpr Status NO = IGuessedItem::GuessStatus::NO;
constexpr Status INTERMEDIARY = IGuessedItem::GuessStatus::INTERMEDIARY;