#include <iostream>
#include <vector>
#include <memory>
#include <cstdlib>
#include <time.h>
#include "GameEntities.h"
#include <random>
#include "Display.h" //Made by Claude (visual)
#include "Introduction.h" //Made by Claude (visual)
#include <iomanip>  //Used for diplay
using namespace std;

#define CLS "\033[2J\033[H"

//I kept some functions from the previous main because they fit what I wanted to do (exemple: DisplayStatus)

void pause() {
	cout << "\nPress enter to continue..." << endl;
	string s;
	getline(cin, s);
}

void displayStatus(Player& p) { //Works as I wanted to, no need to change

	cout << p << endl;
	cout << "Inventory:" << endl;
	string s = p.getBetterInventory();
	if (s == "") cout << "none" << endl;
	else cout << s << endl;

}

void askAndUseItem(Player& p) {

	string inv = p.getBetterInventory();

	// only ask if inventory not empty
	if (inv == "") return;

	cout << "You have the following items:" << endl;
	cout << inv << endl;

	cout << "\nDo you want to use an item? [y/n]" << endl;
	string s;
	getline(cin, s);
	int leave = 0;
	while (s == "y") {
		cout << "Which item?" << endl;
		string item;
		getline(cin, item);

		if (p.use(item)) {
			cout << "\nItem used, updated player status:" << endl;
			displayStatus(p);
			s = "n"; //Leave the loop
		}
		else {
			cout << "You don't have such an item. You may want to try again or not use any item" << endl;
			leave += 1;
			leave == 2 ? s="n" : s="y";
		}
	}
}


class Casino {
	vector<vector<unique_ptr<Object>>> tableofCasinoItems_;

	int gambling(Player& p){
		stringstream sss;
		int playerMoney = p.getMoney();
		sss << playerMoney;
		cout << "\nHow much do you want to bet? You currently have: " << sss.str() << endl;
		string s;
		getline(cin,s);
		stringstream ss(s);
		int bet = 0;
		if (!(ss >> bet) || bet <= 0 || bet > p.getMoney()) { 
			cout << "\nInvalid bet\n"; 
			return 0; 
		}
		return bet;
	}

public:

	Casino() {
		unique_ptr<Food> poor_f_one = make_unique<Food>("fish&chips", 5);
		unique_ptr<Food> poor_f_two = make_unique<Food>("beens", 4);
		unique_ptr<Food> poor_f_three = make_unique<Food>("raw chicken", 3);
		unique_ptr<Food> meduim_f_one = make_unique<Food>("monster energy", 15);
		unique_ptr<Food> meduim_f_two = make_unique<Food>("chocolate", 18);
		unique_ptr<Food> gold_f = make_unique<Food>("camembert",30);
		unique_ptr<Food> legendary_f = make_unique<Food>("vodka",100);

		unique_ptr<Armour> poor_a_one = make_unique<Armour>("paper vest", 1);
		unique_ptr<Armour> poor_a_two = make_unique<Armour>("old tee shirt", 2);
		unique_ptr<Armour> poor_a_three = make_unique<Armour>("party dress", 2);
		unique_ptr<Armour> meduim_a_one = make_unique<Armour>("sign saying pls dont hurt me", 4);
		unique_ptr<Armour> meduim_a_two = make_unique<Armour>("lether vest", 3);
		unique_ptr<Armour> gold_a = make_unique<Armour>("golden vest",8);
		unique_ptr<Armour> legendary_a = make_unique<Armour>("bikini",15); //We all know that bikini are the best armour in video game

		unique_ptr<Weapon> poor_w_one = make_unique<Weapon>("stick", 2);
		unique_ptr<Weapon> poor_w_two = make_unique<Weapon>("broken stick", 1);
		unique_ptr<Weapon> poor_w_three = make_unique<Weapon>("long stick", 3);
		unique_ptr<Weapon> meduim_w_one = make_unique<Weapon>("good stick", 5);
		unique_ptr<Weapon> meduim_w_two = make_unique<Weapon>("gunlike stick", 7);
		unique_ptr<Weapon> gold_w = make_unique<Weapon>("very long and powerful stick",10);
		unique_ptr<Weapon> legendary_w = make_unique<Weapon>("godlike stick",25);

		unique_ptr<Shield> poor_s_one = make_unique<Shield>("drawing of a shield", 1); //not very usefull
		unique_ptr<Shield> poor_s_two = make_unique<Shield>("wooden shield", 2); 
		unique_ptr<Shield> poor_s_three = make_unique<Shield>("trash can lid", 2); 
		unique_ptr<Shield> meduim_s_one = make_unique<Shield>("copper shield", 5);
		unique_ptr<Shield> meduim_s_two = make_unique<Shield>("viking shield", 7);
		unique_ptr<Shield> gold_s = make_unique<Shield>("iron shield",10);
		unique_ptr<Shield> legendary_s = make_unique<Shield>("magical barrier shield",15);

		//First line of the vector is food, second line is weapon ... in order of rarity
		int rows = 4;
		int columns = 7;
		tableofCasinoItems_.resize(rows); //for the row
		for (auto& row : tableofCasinoItems_) { //for the colmuns
        row.resize(columns);
    	}
		int row = 0;

		tableofCasinoItems_[row][0]= std::move(poor_f_one);
		tableofCasinoItems_[row][1]= std::move(poor_f_two);
		tableofCasinoItems_[row][2]= std::move(poor_f_three);
		tableofCasinoItems_[row][3]= std::move(meduim_f_one);
		tableofCasinoItems_[row][4]= std::move(meduim_f_two);
		tableofCasinoItems_[row][5]= std::move(gold_f);
		tableofCasinoItems_[row][6]= std::move(legendary_f);
		row += 1;

		tableofCasinoItems_[row][0]= std::move(poor_a_one);
		tableofCasinoItems_[row][1]= std::move(poor_a_two);
		tableofCasinoItems_[row][2]= std::move(poor_a_three);
		tableofCasinoItems_[row][3]= std::move(meduim_a_one);
		tableofCasinoItems_[row][4]= std::move(meduim_a_two);
		tableofCasinoItems_[row][5]= std::move(gold_a);
		tableofCasinoItems_[row][6]= std::move(legendary_a);
		row += 1;

		tableofCasinoItems_[row][0]= std::move(poor_w_one);
		tableofCasinoItems_[row][1]= std::move(poor_w_two);
		tableofCasinoItems_[row][2]= std::move(poor_w_three);
		tableofCasinoItems_[row][3]= std::move(meduim_w_one);
		tableofCasinoItems_[row][4]= std::move(meduim_w_two);
		tableofCasinoItems_[row][5]= std::move(gold_w);
		tableofCasinoItems_[row][6]= std::move(legendary_w);
		row += 1;

		tableofCasinoItems_[row][0]= std::move(poor_s_one);
		tableofCasinoItems_[row][1]= std::move(poor_s_two);
		tableofCasinoItems_[row][2]= std::move(poor_s_three);
		tableofCasinoItems_[row][3]= std::move(meduim_s_one);
		tableofCasinoItems_[row][4]= std::move(meduim_s_two);
		tableofCasinoItems_[row][5]= std::move(gold_s);
		tableofCasinoItems_[row][6]= std::move(legendary_s);
	}

	void gamblingObject(Player& p) {
		int bet = gambling(p);
		if (bet == 0) return; //If the player didn't bet the good amount
		bool allin = (bet == p.getMoney());
		p.editMoney(-bet); //The bet is deduced
		random_device rd;
		mt19937 gen(rd()); //For randomness
		int result = 0;

		if (bet <= 5){
			cout << "\nScared of loosing?\n";
			discrete_distribution<> rarity({0.30,0.30,0.30,0.05, 0.05,0.00,0.00}); //I used stackoverflow for this because I never saw that before
			result = rarity(gen);
		}
		else if (5 < bet && bet <=15){
			cout << "\nSmall customer I see...\n";
			discrete_distribution<> rarity({0.25,0.25,0.25, 0.07, 0.07,0.10,0.01}); //I used stackoverflow for this because I never saw that before
			result = rarity(gen);
		}
		else if (15 < bet && bet <= 25){
			cout << "\nWe have a high roller!\n";
			discrete_distribution<> rarity({0.14,0.14,0.14,0.14,0.14,0.20,0.10}); //I used stackoverflow for this because I never saw that before
			result = rarity(gen);
		}
		else if (25 < bet && allin){
			cout << "\nHE WENT ALL INNNNN\n";
			discrete_distribution<> rarity({0.00,0.00,0.00,0.05,0.05,0.50,0.40}); //I used stackoverflow for this because I never saw that before
			result = rarity(gen);
		}
		else {
			cout << "\nHow did you get that much money?? Well let see what you got with this...\n";
			discrete_distribution<> rarity({0.03,0.03,0.03, 0.08, 0.08,0.60,0.15}); //I used stackoverflow for this because I never saw that before
			result = rarity(gen);
		}

		int category = rand() %2; //Either a Food or Armour
		if (p.getType() == "Fighter"){
			category = rand()%3; //Add weapon to the pool
		}
		if (p.getType() == "Tank"){
			category = rand()%4; //Add shield to the pool
		}

		if (tableofCasinoItems_[category][result] != nullptr){ //Else used item
			cout << "\nCongratulation, you won a " << tableofCasinoItems_[category][result]->getName() << endl<< endl;
			p.pickup(std::move(tableofCasinoItems_[category][result])); //Why it doesn't work? ==> Forgot the ()
			askAndUseItem(p);
		}
		else{
			cout <<"\nThis item has already been taken, better luck next time!" << endl;
		}
	}

	void gamblingMoney(Player& p){
		int bet = gambling(p);
		if (bet == 0){  //If the player didn't bet the good amount
			return;
		}
		cout << "\nLet's go gambling!\nWhat do you choose... red or black? [r/b]\n";
		string line; 
		getline(cin, line);
		char choice = line.empty() ? 'n' : line[0]; //To get only one character
		(rand()%2) ? p.editMoney(bet) : p.editMoney(-bet); //Yes choosing red or black don't change anything, the house always win ig
		stringstream sss;
		sss << p.getMoney();
		cout << "\nBecause you chose to bet on " << choice << ". You now have: " + sss.str()<< endl;
	}

};



unique_ptr<Fighter> makeGoblin(int name_number, int round){ //Only three round, getting harder an harder
	stringstream ss;
	ss << name_number;
	string name = "Goblin " + ss.str(); //Goblin 1, Goblin 2 , ...
	/*
	random_device rd;
	mt19937 gen(rd()); //For randomness
	int result = 0;
	switch (round){ //Select the probability of the race regarding the current round
		case 1:{
			discrete_distribution<> race({0.80, 0.05,0.15}); //I used stackoverflow for this because I never saw that before
			result = race(gen);
			break;}
		case 2:{
			discrete_distribution<> race({0.70, 0.10,0.20}); 
			result = race(gen);
			break;}
		case 3:{
			discrete_distribution<> race({0.50, 0.20,0.30}); 
			result = race(gen);
			break;}
		default:{}
			discrete_distribution<> race({1.00, 0.00,0.00}); 
			result = race(gen);}
	}; Don't work :( */

	vector<double> weights;
	switch (round) {
		case 1:  weights = {0.80, 0.05, 0.15}; break;
		case 2:  weights = {0.70, 0.10, 0.20}; break;
		default: weights = {0.50, 0.20, 0.30}; break; //round 3 and security
	}

	static mt19937 gen(random_device{}()); //created only one time now
	discrete_distribution<> race(weights.begin(), weights.end()); //Is in the good scope let's go
	int result = race(gen); //Now it works

	unique_ptr<Fighter> g; //Create the goblin chosen
	switch (result){
		case 0: g = make_unique<Goblin>(name, 35 + rand() % 10, 4 + rand() % 4); break;
		case 1: g = make_unique<Mage_Goblin>(name, 30 + rand() % 15, 8 + rand() % 5); break;
		case 2: g = make_unique<Doc_Goblin>(name, 25 + rand() % 10, 2 + rand() % 3, 5+rand() % 3); break;
	};

	g->pickup(make_unique<Weapon>(name + "'s dagger", ( 1+ rand()%3)));  // pickup + use 
    g->use(name + "'s dagger");
	if (round == 3 && rand()%2){ //They may have an armour on round 3
		g->pickup(make_unique<Armour>(name + "'s armour", (2 + rand()%4)));  // pickup + use 
   		g->use(name + "'s armour");
	}
    return g; //Return a goblin with a weapon and sometimes an armour, and a variation of race regarding the round
}

void oneTurn(Player& p, Casino& c) {
	if (p.getHealth() <=0) return; //Don't do anything if player's dead
	cout << CLS;
	cout << "-------------------- " << p.getName() << "'s turn --------------------" << endl;
	cout << "Player status:" << endl;
	displayStatus(p);

	cout << "\nIf you want to go gamble your money, type m.\nIf you want to gamble for an object, type o.\nIf you want to use an item, type i.\nElse type n.\n";
	string line; 
	getline(cin, line);
	char choice = line.empty() ? 'n' : line[0]; //To get only one character
	switch (choice){
		case 'm':
			c.gamblingMoney(p);
			break;
		case 'o':
			c.gamblingObject(p);
			break;
		case 'i':
			askAndUseItem(p);
			break;
		default:
			break;
	};
	pause();
}
/* BAD IMPLEMENTATION, I STARTED OVER BUT DIDNT WANT TO DELETE IN CASE I NEED TO CHECK BACK ON IT
void round(Fighter& f, Healer& h, Tank& t, Monk& m, int round, Casino& casino){
	//Goblin horde creation
	vector<unique_ptr<Fighter>> horde;
	int numberOfGoblins = round*4;
	for (int i = 0; i <  numberOfGoblins ; ++i) {
		horde.push_back(makeGoblin(i, round));
	}

	//Player's preparation
	oneTurn(f, casino);
	oneTurn(h, casino);
	oneTurn(t, casino);
	oneTurn(m, casino);

	//Player attack or heal

	//Goblin attack
	for (auto& g : horde) {
		if (g->getHealth() <= 0) continue; //Allow the function to continue even if some goblin died
		int hero = rand()%4;
		switch (hero){
			case 0:g->attack(f); break;
			case 1:g->attack(h); break;
			case 2:g->attack(t); break;
			default:g->attack(m); break;
		}
	}
}

bool end(Fighter& f, Healer& h, Tank& t, Monk& m, Boss_Goblin& b){
	return (b.getHealth() <= 0 || (f.getHealth() <=0 && h.getHealth()<=0 && t.getHealth()<=0 && m.getHealth() <= 0)); //End the game is every player is dead or the boss is dead, else play
}


int main() {

	srand(time(0));

	//Initialisation (yeah it's hardcoded but I couldn't really figure out how to properly take every data from a file by my own... sorry about that)
	Fighter f("Tenok", 75 + rand()%10, 15 + rand()%5);
	Healer h("Daar", 45 + rand()%10, 15 + rand()%10);
	Tank t("DainLeNain", 100 + rand()%20, 10 + rand()%5);
	Monk m("Lousarine", 55 + rand()%10, 10 + rand()%5);
	Boss_Goblin b("Mamacita", 300 + rand()%30 , 10 + rand()%5, 10 + rand()%5);
	Casino casino;

	while(!end(f,h,t,m,b)) {		
		
	}

	if (b.getHealth() == 0) cout << "\nYou won the game! Pépito is gonna be really happy to get his cider back :D" << endl;
	else cout << "\nYou've been defeated... What a shame, better luck next time! (Pépito is sad because of you btw)" << endl;

}
*/


//We never call attack() on a dead, always check (because if not the game crash with an exception), here check if there is at least one hero alive
bool anyAlive(const vector<Player*>& heroes) {
	for (Player* p : heroes) {
		if (p->getHealth() > 0) {
			return true;
		}
	}
	return false;
}

//Return a random hero still alive, nullptr if not found
Player* randomAliveHero(const vector<Player*>& heroes) {  
	vector<Player*> alive;
	for (Player* p : heroes){
		if (p->getHealth() > 0){
			alive.push_back(p);
		}
	}
	if (alive.empty()) {
		return nullptr; //If there is no hero alive (sad)
	}
	return alive[rand() % alive.size()]; //Return a random hero alive
}

//Same idea but for the golbin
Fighter* randomAliveGoblin(vector<unique_ptr<Fighter>>& horde) {
	vector<Fighter*> alive;
	for (auto& g : horde){
		if (g->getHealth() > 0){
			alive.push_back(g.get()); 
			//I found get() function on stackoverflow while doing some research on implementation and found it usefull here
			//allow to use unique_ptr without moving or taking the propriety
		}
	}
	if (alive.empty()){
		return nullptr;
	}
	return alive[rand() % alive.size()];
}

// &p if player's alive, else nullptr
Player* alivePtr(Player& p) { 
	return p.getHealth() > 0 ? &p : nullptr; 
}  

//Bouty in function of the goblin killed
int bountyFor(const Player& p) {
	if (p.getType() == "Goblin"){
		return 5;
	}
	if (p.getType() == "Doc_Goblin"){  
		return 10;
	}
	if (p.getType() == "Mage_Goblin"){ 
		return 15;
	}
	return 0;
}

// Fighter, Tank and Monk all have attack(Player&) ==> we can use a template 
template <typename Hero>
void strike(Hero& hero, Player* target) {
	if (target == nullptr || hero.getHealth() <= 0|| target->getHealth() <= 0 ){  //Nothing to hit or dead hero
		return;
	} 
	hero.attack(*target);
	cout <<"\n" << hero.getName() << " hits " << target->getName() << " (" << target->getHealth() << "/" << target->getMaxHealth() << ")\n";

	if (target->getHealth() <= 0) { //If it kills the goblin
		int reward = bountyFor(*target);
		cout << target->getName() << " is defeated!\n";
		if (reward > 0) {
			hero.editMoney(reward); //Ok because editMoney is public in Player
			stringstream ss;
			ss << reward;
			cout << "\n" <<hero.getName() << " killed a goblin, they earns " << ss.str() <<" gold (total: " << hero.getMoney() << ")\n";
		}
	}
}

//Heal the hero alive who has the least health
void healWeakest(Healer& h, const vector<Player*>& heroes) { 
	if (h.getHealth() <= 0){
		return;
	}
	Player* weakest = nullptr;
	for (Player* p : heroes){ //get the weakest hero
		if (p->getHealth() > 0 && (weakest == nullptr || p->getHealth() < weakest->getHealth())){ 
			weakest = p;
		}
	}
	if (weakest != nullptr && h.getHealth() >0) { //If there is one the healer (alive) heal him
		h.heal(*weakest);
		stringstream ss;
		ss << weakest->getHealth() << " / " << weakest->getMaxHealth() << " health";
		cout << "\n"<< h.getName() <<" heals " << weakest->getName() << ".\nHe now has " << ss.str() << "\n";
	}
}

//How the goblin behave for their turn (random attack on a hero alive)
void goblinsTurn(vector<unique_ptr<Fighter>>& horde, const vector<Player*>& heroes) {
	for (auto& g : horde) {
		if (g->getHealth() <= 0){
			continue; //A dead goblin can't attack
		}
		Player* target = randomAliveHero(heroes); //To be sure that the hero is alive
		
		if (target == nullptr){
			return; //If there is no longer hero alive
		}

		if (Doc_Goblin* doc = dynamic_cast<Doc_Goblin*>(g.get())) { 
			//Here I had to search for a dynamic_cast because I couldn't make it work with what I had before
			//Allow to check at the excecution timing because the other goblins don't have the heal function
			Fighter* ally = randomAliveGoblin(horde);
			if (rand() % 2 && ally != nullptr && ally->getHealth() < ally->getMaxHealth()) { 
				doc->heal(*ally); //If there condition are met, instead of attacking the doc can heal a friend of his
				cout << doc->getName() << " heals " << ally->getName() << "\n";
			}
		}
		g->attack(*target);
		cout << "\n"<< g->getName() << " hits "<< target->getName() << " (" << target->getHealth() << "/" << target->getMaxHealth() << ")\n";
	}
}

//Print the horde of goblins - Made by Claude (visual)
void displayHorde(const vector<unique_ptr<Fighter>>& horde) {
	cout << "\nGoblins:\n";
	for (const auto& g : horde) {
		string color = Color::GREEN;
		if (g->getType() == "Mage_Goblin") color = Color::MAGENTA;
		if (g->getType() == "Doc_Goblin")  color = Color::CYAN;
		cout << "  " << color << g->getName() << Color::RESET << " (" << g->getType() << ") ";
		if (g->getHealth() > 0)
			cout << healthBar(g->getHealth(), g->getMaxHealth()) << " "
			     << g->getHealth() << "/" << g->getMaxHealth() << " HP\n";
		else
			cout << "dead\n";
	}
}

//Print the hero health's for the combat - Made by Claude, visual purpose only
void displayHeroes(const vector<Player*>& heroes) {
	cout << "\nHeroes:\n";
	for (const Player* p : heroes) {                 
		string color = Color::YELLOW;
		if (p->getType() == "Healer") color = Color::GREEN;
		if (p->getType() == "Tank")   color = Color::CYAN;
		if (p->getType() == "Monk")   color = Color::MAGENTA;


		cout << "  " << color << std::left << std::setw(12) << p->getName() << Color::RESET
		     << std::setw(8) << p->getType() << " ";
		if (p->getHealth() > 0) {
			cout << healthBar(p->getHealth(), p->getMaxHealth()) << " "
			     << std::right << std::setw(3) << p->getHealth() << "/" << p->getMaxHealth() << " HP"
			     << Color::YELLOW << "  " << p->getMoney() << " gold" << Color::RESET << "\n";
		}
		else {
			cout << Color::RED << "dead" << Color::RESET << "\n";
		}
	}
	cout << std::right;
}

// ---------- A full round, return true if there is still at least one hero alive ----------
bool playRound(Fighter& f, Healer& h, Tank& t, Monk& m, int roundNumber, Casino& casino) {
	vector<Player*> heroes = {&f, &h, &t, &m}; //Easier to manage the players

	vector<unique_ptr<Fighter>> horde;
	int numberOfGoblins = 2 + (2 * roundNumber + (rand()%4)); //It gets harder as the rounds goes by (3 round before the boss)
	for (int i = 0; i < numberOfGoblins; ++i) {
		horde.push_back(makeGoblin(i + 1, roundNumber)); //i+1 so there is not a Goblin 0
	}

	cout << CLS << "\n==================== ROUND " << roundNumber << " : " << numberOfGoblins << " goblins! ====================\n";
	displayHorde(horde); //First time that there is the horde
	pause();

	while (anyAlive(heroes) && randomAliveGoblin(horde) != nullptr) {
		for (Player* p : heroes) {
			oneTurn(*p, casino);
		}

		cout << CLS << "\n--- Heroes' turn ---\n";
		displayHorde(horde);                 //Horde of goblins before the fight
		strike(f, randomAliveGoblin(horde));
		strike(t, randomAliveGoblin(horde));
		strike(m, randomAliveGoblin(horde)); //i could have done a for loop but for 3 lines...
		healWeakest(h, heroes);

		if (randomAliveGoblin(horde) != nullptr) { //Goblins play only if there is at least one alive
			cout << "\n--- Goblins' turn ---\n";
			goblinsTurn(horde, heroes);
		}
		displayHorde(horde);      //Horde of goblin after the fightf
		displayHeroes(heroes);
		pause();
	}
	return anyAlive(heroes);
}

// ---------- Return true if the boss dies - BOSS FIGHT CODING TIME ----------
bool bossFight(Fighter& f, Healer& h, Tank& t, Monk& m, Boss_Goblin& b, Casino& casino) {
	vector<Player*> heroes = {&f, &h, &t, &m};
	
	cout << CLS << "\n\n\n==================== FINAL BATTLE : " << b.getName() << " ====================\n";
	pause();

	int turn = 0;
	while (anyAlive(heroes) && b.getHealth() > 0) {
		for (Player* p : heroes) { //Each player can prepare itself one per turn
			oneTurn(*p, casino);
		}

		++turn;
		cout << CLS << "-------------------- Heroes' turn ----------\n";
		cout << "\n" << b.getName() << " HP: " << b.getHealth() << "/" << b.getMaxHealth() << "\n";
		strike(f, alivePtr(b)); //AlivePtr because the boss can potentially die at each attack hehe
		strike(t, alivePtr(b));
		strike(m, alivePtr(b));
		healWeakest(h, heroes);

		if (b.getHealth() > 0) {
			cout << "\n--- " << b.getName() << "'s turn ---\n";
			if (turn % 3 == 0) { //It heals itself once every two turns
				b.heal(b);
				cout << b.getName() << " heals himself\n";
			} 
			else {
				for (int k = 0; k < 2; ++k) { //Since it's alone it can attack twice
					Player* target = randomAliveHero(heroes);
					if (target == nullptr){ 
						break; //Also it may be late to write this but I always write my functions like this even when there is only one line sorry for the inconvenience 
					}
					b.attack(*target);
					cout << "\n" << b.getName() << " hits " << target->getName()<< " (" << target->getHealth() << "/" << target->getMaxHealth() << ")\n";
				}
			}
		}
		cout << "\n" << b.getName() << " HP: " << b.getHealth() << "/" << b.getMaxHealth() << "\n\n";
		displayHeroes(heroes);
		pause();
	}
	return b.getHealth() <= 0;
}

int main() {
	srand(time(0));
	playIntro(); //Made by Claude (visual)
	//Initialisation (Indeed it's hardcoded but I couldn't really figure out how to properly take every data from a file by my own... sorry about that)
	Fighter f("Tenok", 75 + rand()%10, 15 + rand()%5);
	Healer h("Daar", 45 + rand()%10, 15 + rand()%10);
	Tank t("DainLeNain", 100 + rand()%20, 10 + rand()%5);
	Monk m("Lousarine", 55 + rand()%10, 10 + rand()%5);
	Boss_Goblin b("Boss goblin", 250 + rand()%30 , 10 + rand()%5, 10 + rand()%5);
	Casino casino;
	vector<Player*> heroes = {&f, &h, &t, &m};

	try { //For error handling
		bool alive = true;
		for (int r = 1; r <= 3 && alive; ++r) { //Rounds
			alive = playRound(f, h, t, m, r, casino);
			if (alive && r <= 3) {
				for (Player* p : heroes)
					if (p->getHealth() > 0) {
						p->restoreHealth(p->getMaxHealth() / 4); //Between round they gain a bit of life again as they rest
					}
				cout << "\nYour heroes rest and recover some health...\n";
				pause();
			}
		}
		if (alive) {
			bossFight(f, h, t, m, b, casino);
		}
	} 
	catch (const std::exception& e) {
		cout << "Unexpected error: " << e.what() << endl;
	}

	if (b.getHealth() <= 0) cout << "\nYou won the game! The goblin boss is defeated. Pépito can enjoy his cider in peace!" << endl;
	else cout << "\nYou've been defeated... bet better next time!" << endl;
}

