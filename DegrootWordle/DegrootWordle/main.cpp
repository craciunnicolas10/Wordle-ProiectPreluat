//#include "Game.h"
//#include "GuessedItem.h"
//
//int main() {
//	std::string path = ".";
//	std::string itemsPath = ".\\Items.json";
//	Game game(path);
//	std::string name = "Tataie";
//	game.LoadItems(itemsPath);
//	game.LoadPlayers();
//
//	auto players=game.GetPlayers();
//
//	size_t position = 1;
//
//	//for (auto player : players) {
//	//	std::cout << player.first;
//	//}
//
//	game.SetPlayer(position);
//
//	std::cout << game.GetPlayer().get()->GetName()<<"\n";
//
//	game.StartGame();
//
//	for (int i = 0;i < 9;i++) {
//		game.GuessItem("test1");
//		std::cout << game.GetRemainingTurns()<<"\n";
//	}
//
//	std::cout<<game.StartSpecialEvent()<<"\n"<<game.GetRemainingTurns()<<"\n\n";
//
//	std::cout << game.GetMainItem().get()->GetName()<<" "<<"test" << "\n";
//
//	std::cout << game.GetStatus();
//	return 0;
//
//}