#include "InventoryWindow.h"
#include <cassert>
#include <iostream>

int main()
{
    InitWindow(800, 600, "Inventory test");
    SetTraceLogLevel(LOG_INFO);

    const std::string saveFile =
        "D:/Faculta/AN3_SEM1/IS/DegrootWordle/Resources/Saves/Inventory1.json";

    const std::vector<Texture2D> textures = LoadInventoryWindow(saveFile);

    // Check that the JSON contained items.
    assert(!textures.empty());

    // Check that every texture was loaded successfully.
    for (const Texture2D& texture : textures)
    {
        assert(texture.id != 0);
    }

    std::cout << "Loaded " << textures.size()
              << " inventory textures successfully.\n";

    for (const Texture2D& texture : textures)
    {
        UnloadTexture(texture);
    }

    CloseWindow();

    std::cout << "Inventory test passed.\n";
    return 0;
}