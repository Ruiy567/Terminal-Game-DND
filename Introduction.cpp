//MADE BY CLAUDE (visual)

#include "Introduction.h"
#include "Display.h"
#include <iostream>
#include <string>

using std::cout;
using std::string;


static const string TITLE = R"(
  ==================================================
        T H E   G O B L I N   H O R D E
  ==================================================
)";

static const string GOBLIN_ART = R"(
      /\_           _/\
     /   \_________/   \
    |   (o)       (o)   |
     \        ^        /
      \    \_____/    /
       '-.___________.-' (he is a bad goblin bouhhhh)
)";

static void waitEnter() {
	cout << "\n(press enter)";
	string s;
	std::getline(std::cin, s);
	cout << "\n";
}

void playIntro() {
	cout << "\033[2J\033[H";
	cout << Color::YELLOW << TITLE << Color::RESET;

	cout << "\nSkip the introduction? [y/n] ";
	string answer;
	std::getline(std::cin, answer);
	if (!answer.empty() && (answer[0] == 'y' || answer[0] == 'Y')) return;

	cout << "\033[2J\033[H";
	typewriter("Night falls over the quiet valley...\n\n");
	sleepMs(1500);
	typewriter("You and your friends are chatting in the local pub.\n"
                "Pépito, Tenok, Daar, DainLeNain and Lousarine are all here...\n");
	sleepMs(2000);
	typewriter("But suddenly a horde of goblin raids the New Road Inn \nand steals its most precious treasure: \nPépito's cider!!!!\n\n");
	sleepMs(2000);
	typewriter("Your mission, if you accept it: \nIs to get to the Boss Goblin to get back the cider before it becomes too warm!\n\n");
	cout << Color::GREEN << GOBLIN_ART << Color::RESET;
	sleepMs(2500);
	waitEnter();

	cout << "\033[2J\033[H";
	typewriter("Our four heroes answer the call:\n"
	           "A fighter - Tenok\n"
               "A healer - Daar\n" 
               "A tank - DainLeNain\n"
               "And a monk - Lousarine.\n\n");
	sleepMs(1500);
	typewriter("But before getting to the boss, they will have to cross three waves of goblins!\n");
	cout << Color::RED << Color::BOLD;
	typewriter("Good luck adventurer. You will need it.\n");
	cout << Color::RESET;
	waitEnter();
}