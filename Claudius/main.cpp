#include "Game.h"
#include <print>
#include <iostream> //for std::cerr
#include <stdexcept>
#undef main

int main(){
	try{
		Game game{};
		game.run();
	} catch(const std::runtime_error& e){
		std::println(std::cerr, "Exception: %s", e.what());
	} catch(const std::exception& e){
		std::println(std::cerr, "Exception: %s", e.what());
	} catch(...){
		std::println(std::cerr, "Unknown exception occurred.");
	}
	return 0;
}