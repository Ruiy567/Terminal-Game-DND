#include "GameEntities.h"

// -------------------- Object class ----------------------

Object::Object(const string& name, int value) : name_(name), value_(value) {
	if (value <= 0){
		throw std::invalid_argument("Can't have a negative value for an object");
	}
}

Object::~Object() {
	//No need to implement something since map, string and unique_ptr auto handle their destruction
}

string Object::getName() const {
	return name_;
}

int Object::getValue() const {
	return value_;
}

string Object::print() const{
	string s;
	stringstream ss;
	ss << value_;
	s = name_ + ", type: " + getType() + ", value: " + ss.str();
	return s;
}

std::ostream& operator<<(std::ostream& os, const Object& o) {
	//os << Object::print(); //Does that work? ==>No, need to do like the other functions
	os << o.print(); //Should work, need to test
	return os;
}

bool Object::isConsumable() const {
	return false;
}

// ------------------- Food class ----------------------

Food::Food(const string& name, int value) : Object(name, value) {}

Food::~Food() {
}

string Food::getType() const{
	return "Food";
}

void Food::use(Player& player){
	if (player.getHealth() <= 0){
		throw std::logic_error("Player's dead");
	}
	player.restoreHealth(value_); //How can I make this work? ==> Let's goooo, a public member function does the job
	//Should the code here make it disapper from the inventoy? ==> Need to test the following
}

bool Food::isConsumable() const {
	return true;
}

// ------------------- Weapon class ----------------------

Weapon::Weapon(const string& name, int value) : Object(name, value) {}

Weapon::~Weapon() {
}

void Weapon::use(Player& player){	
	if (player.getHealth() <= 0){
		throw std::logic_error("Player's dead");
	}
	player.setWeapon(this);
}

string Weapon::getType() const{
	return "Weapon";
}

// ------------------- Armour class ----------------------

Armour::Armour(const string& name, int value) : Object(name, value) {}

Armour::~Armour() {
}

string Armour::getType() const{
	return "Armour";
}

void Armour::use(Player& player){
	if (player.getHealth() <= 0){
		throw std::logic_error("Player's dead");
	}
	player.setArmour(this);
}

// ------------------- Shield class ----------------------

Shield::Shield(const string&name, int value): Object(name, value){}

Shield::~Shield(){
}

string Shield::getType() const{
	return "Shield";
}

void Shield::use(Player& player){
	if (player.getHealth() <= 0){
		throw std::logic_error("Player's dead");
	}
	if (player.getType() == "Tank"){
		player.setShield(this);
	}
}

// ------------------- Player class ----------------------

Player::Player(const string& name, int maxHealth) : health_(maxHealth), max_health_(maxHealth),  name_(name), weapon_(nullptr), armour_(nullptr), money_(50){
	if (maxHealth <= 0){
		throw std::invalid_argument("Can't have a negative max health for a player");
	}
}

Player::~Player() {
}

string Player::getName() const {
	return name_;
}

int Player::getHealth() const {
	return health_;
}

int Player::getMaxHealth() const {
	return max_health_;
}

string Player::getInventory() const {
	string s = "";
	for (map <string, unique_ptr<Object>>::const_iterator i = inventory_.begin(); i != inventory_.end(); ++i){ //const_iterator cause const in the definition
		if (!s.empty()){
			s += "\n"; //Allow to add a separation only if there is a line before, as requested in the assigment 
		}
		s += i->second->print(); //Should give all object's info
	}
	return s;
}

string Player::getBetterInventory() const {
	string s = "";
	for (map <string, unique_ptr<Object>>::const_iterator i = inventory_.begin(); i != inventory_.end(); ++i){ //const_iterator cause const in the definition
		if (!s.empty()){
			s += "\n"; //Allow to add a separation only if there is a line before, as requested in the assigment 
		}
		s += "	-" + i->second->print(); //Should give all object's info
	}
	return s;
}

int Player::getMoney() const{
	return money_;
}

void Player::editMoney(int newmoney){
	money_ += newmoney;
}

string Player::print() const { //I would have overwrite it in my subclass but it's not allowed (I think), so I endede up with this function ==> No I can virtual it
	string s;
	stringstream ss;
	ss << health_ << "/" << max_health_;
	s = "Name: " + name_ + "\nType: " + getType() + "\nHealth: " + ss.str();
	/*BAD CODE BUT I KEEP IT IN MIND
	if (getType() != "Healer" || getType() != "Monk"){
		s += "\nWeapon in use: ";
		s += (weapon_ != nullptr) ? weapon_->getName() : "none"; //Trying the ? notation here, not a fan but it works
		if (getType() == "Fighter"){ //Only for the fighter class
			s += (second_weapon_ != nullptr) ? "\nSecond weapon in use: " + second_weapon->getName() : "\nSecond weapon in use:  none";
		}
	}
	if (weapon_ != nullptr && getType() != "Healer"){
		s += "\nWeapon in use: " + weapon_->getName(); //Why is is inaccessible ==> Because I didn't use the functions
	}
	else if (getType() != "Healer"){
		s += "\nWeapon in use: none";
	}
	s += "\nArmour is use: ";
	s += (armour_ != nullptr) ? armour_->getName() : "none";

	if (getType() == "Tank"){ //Only for the Tank class;
		s+= (getType() == "Tank" && shield_ != nullptr) ? "\nShield in use: " + shield->getName() : "\nShield in use: none";
	}
	*/
	return s;
}

std::ostream& operator<<(std::ostream& os, const Player& p) {
	os << p.print();
	return os;
}

void Player::pickup(unique_ptr<Object> p) {
	if (health_ <= 0){
		throw std::logic_error("Can't have a dead player pickup an Object");
	}
	//inventory_[p->getName()] = p; //How can I make this work? ==> Use functions public ==> No cause it's an unique_ptr so move
	string key = p->getName();
	inventory_[key] = std::move(p); //So the proriety of the unique_ptr goes to the map and p is deleted
}

bool Player::use(const string& name, Player& player) {
	if (health_ <= 0){
		throw std::logic_error("Can't have a dead player use an Object");
	}
	auto iterator = inventory_.find(name); //returns map.end() if false, ask if the object is mapped
	if (iterator == inventory_.end()){ //If the player don't have the item
		return false; 
	}
	else{
		iterator->second->use(player); //The object with the correct name is called with its use function for the given player
		if(iterator->second->isConsumable()){ //The object needs to be consumed? If so destroy it here cause Player manages the inventory
			inventory_.erase(iterator);
		}
	}
	return true;
}

bool Player::use(const string& name) {
	// This one is done for you ==> Thx
	return use(name, *this); // call the 2-paramater version above
}

void Player::recieveDamage(int damage, bool armour){
	if (armour_ != nullptr && armour){
		damage = std::max(0, damage - armour_->getValue()); //Makes the armour tank damage if he has one,
		damage = (damage == 0) ?  5 : damage; //if attack doesn't do damage, it will still make 5 to reward attacking 
	}
	health_ = std::max(0, getHealth() - damage); //0 to not have negative health
}

void Player::restoreHealth(int health){
	health_ += health;
	if (getHealth() > getMaxHealth()){
		health_ = getMaxHealth();
	}
}

void Player::setWeapon(Weapon * w){
	weapon_ = w;
}

void Player::setArmour(Armour * a){
	armour_ = a;
}

void Player::setShield(Shield * s){}

// ------------------- Fighter class ----------------------

Fighter::Fighter(const string& name, int maxHealth, int attackingPower) : Player(name, maxHealth), attack_(attackingPower), second_weapon_(nullptr){
	if (attackingPower <= 0){
		throw std::invalid_argument("Can't have a null or negative attacking power");
	}
}

Fighter::~Fighter() {
}

string Fighter::print() const {
	string s;
	stringstream ss;
	ss << health_ << "/" << max_health_;
	s = "\nName: " + name_ + "\nType: " + getType() + "\nHealth: " + ss.str();
	s += "\nWeapon in use: ";
	s += (weapon_ != nullptr) ? weapon_->getName() : "none"; //Trying the ? notation here, not a fan but it works
	s += (second_weapon_ != nullptr) ? "\nSecond weapon in use: " + second_weapon_->getName() : "\nSecond weapon in use:  none";

	s += "\nArmour in use: ";
	s += (armour_ != nullptr) ? armour_->getName() : "none";
	ss.str(""); //To empty the stringsteam
	ss.clear();
	ss << getAttackingPower();
	s += "\nAttacking power is: " + ss.str() + "\n";
	ss.str(""); //To empty the stringsteam
	ss.clear();
	ss << getMoney();
	s += name_ + " currently has: " + ss.str() + " gold.\n";
	return s;
}
int Fighter::getAttackingPower() const {
	return attack_;
}

void Fighter::setWeapon(Weapon * w) {
	if (weapon_ != nullptr && w != weapon_){ //Check if he already has a weapon
		second_weapon_ = w;
	}
	else{
		weapon_ = w;
	}
}

void Fighter::attack(Player& other) {
	if (other.getHealth() <= 0){
		throw std::logic_error("Stop! Stop! " + other.getName() + " is already dead."); //How can I make xxx be other.getName() ==> Easy enough it works like string
	}
	if (getHealth() <= 0){
		throw std::logic_error("Can't have a dead player attacking, we are not playing plant vs zombie");
	}
	int damage = getAttackingPower();
	if (weapon_ != nullptr){
		damage += weapon_->getValue(); //Weapon makes the attack stronger only if he carry one 
	}
	if (second_weapon_ != nullptr){
		damage += second_weapon_->getValue(); //He can carry and use two weapons
	}
	bool armour = true; //the ennemy armour is taken into account for the damage
	other.recieveDamage(damage, armour); //How can I make this affect the other player? ==> No need cause it's the other's function so it's ok
}

string Fighter::getType() const{
	return "Fighter";
}

// ------------------- Healer class ----------------------

Healer::Healer(const string& name, int maxHealth, int healingPower) : Player(name, maxHealth), healing_(healingPower){
	if (healingPower <= 0){
		throw std::invalid_argument("Can't have a null or negative healing power");
	}
}

Healer::~Healer() {
}

string Healer::print() const{
	string s;
	stringstream ss;
	ss << health_ << "/" << max_health_;
	s = "\nName: " + name_ + "\nType: " + getType() + "\nHealth: " + ss.str();
	s += "\nArmour in use: ";
	s += (armour_ != nullptr) ? armour_->getName() : "none";
	ss.str(""); //To empty the stringsteam
	ss.clear();
	ss << getHealingPower();
	s += "\nHealing power is: " + ss.str() + "\n";
	ss.str(""); //To empty the stringsteam
	ss.clear();
	ss << getMoney();
	s += name_ + " currently has: " + ss.str() + " gold.\n";
	return s;
}

int Healer::getHealingPower() const {
	return healing_;
}

void Healer::heal(Player& other) {
	if (getHealth() <=0 || other.getHealth() <= 0){
		throw std::logic_error("Dead players can't play the game fahhhh");
	}
	other.restoreHealth(getHealingPower()); //How can I make this work? ==> It does now
}

string Healer::getType() const{
	return "Healer";
}

// ------------------- Tank class ----------------------

Tank::Tank(const string& name, int maxHealth, int attackingPower) : Player(name, maxHealth), attack_(attackingPower), shield_(nullptr){}

Tank::~Tank() {
}

string Tank::print() const{
	string s;
	stringstream ss;
	ss << health_ << "/" << max_health_;
	s = "\nName: " + name_ + "\nType: " + getType() + "\nHealth: " + ss.str();
	s += "\nWeapon in use: ";
	s += (weapon_ != nullptr) ? weapon_->getName() : "none"; //Trying the ? notation here, not a fan but it works
	
	s += "\nArmour in use: ";
	s += (armour_ != nullptr) ? armour_->getName() : "none";

	s+= (shield_ != nullptr) ? "\nShield in use: " + shield_->getName() : "\nShield in use: none";
	ss.str(""); //To empty the stringsteam
	ss.clear();
	ss << getAttackingPower();
	s += "\nAttacking power is: " + ss.str() + "\n";

	ss.str(""); //To empty the stringsteam
	ss.clear();
	ss << getMoney();
	s += name_ + " currently has: " + ss.str() + " gold.\n";
	
	return s;
}

void Tank::setShield(Shield * s){
	shield_ = s;
}

void Tank::recieveDamage(int damage, bool armour){
	if (armour_ != nullptr && armour){
		damage = std::max(0, damage - armour_->getValue()); //Makes the armour tank damage if he has one,
		damage = (damage == 0) ?  5 : damage; //if attack doesn't do damage, it will still make 5 to reward attacking 
	}	
	if (blocking()){
		damage = std::max(0, damage - shield_->getValue()); //Make the shield tank the rest of the damage, now 0 min damage
	}
	health_ = std::max(0, getHealth() - damage); //0 to not have negative health
}

int Tank::getAttackingPower() const {
	return attack_;
}

void Tank::attack(Player& other){
	if (other.getHealth() <= 0){
		throw std::logic_error("Stop! Stop! " + other.getName() + " is already dead."); //How can I make xxx be other.getName() ==> Easy enough it works like string
	}
	if (getHealth() <= 0){
		throw std::logic_error("Can't have a dead player attacking, we are not playing plant vs zombie");
	}
	int damage = getAttackingPower();
	if (weapon_ != nullptr){
		damage += weapon_->getValue(); //Weapon makes the attack stronger only if he carry one 
	}
	bool armour = true; //the ennemy armour is taken into account for the damage
	other.recieveDamage(damage, armour); //How can I make this affect the other player? ==> No need cause it's the other's function so it's ok
}

bool Tank::blocking() const{
	return (shield_ != nullptr); //If he carries a shield of not
}

string Tank::getType() const{
	return "Tank";
}

// ------------------- Monk class ----------------------

Monk::Monk(const string& name, int maxHealth, int faith) : Player(name, maxHealth), faith_ (faith){}

Monk::~Monk() {
}

string Monk::print() const{
	string s;
	stringstream ss;
	ss << health_ << "/" << max_health_;
	s = "\nName: " + name_ + "\nType: " + getType() + "\nHealth: " + ss.str();
	s += "\nWeapon in use: ";
	s += (weapon_ != nullptr) ? weapon_->getName() : "none"; //Trying the ? notation here, not a fan but it works
	
	s += "\nArmour in use: ";
	s += (armour_ != nullptr) ? armour_->getName() : "none";
	ss.str(""); //To empty the stringsteam
	ss.clear();
	ss << getFaith();
	s += "\nFaith is: " + ss.str() + "\n";

	ss.str(""); //To empty the stringsteam
	ss.clear();
	ss << getMoney();
	s += name_ + " currently has: " + ss.str() + " gold.\n";

	return s;
}

int Monk::getFaith() const{
	return faith_;
}

void Monk::attack(Player& other) {
	if (other.getHealth() <= 0){
		throw std::logic_error("Stop! Stop! " + other.getName() + " is already dead."); //How can I make xxx be other.getName() ==> Easy enough it works like string
	}
	if (getHealth() <= 0){
		throw std::logic_error("Can't have a dead player attacking, we are not playing plant vs zombie");
	}
	int damage = getFaith();
	bool armour = false; //the ennemy armour isn't taken into account for the damage
	other.recieveDamage(damage, armour);
}

string Monk::getType() const{
	return "Monk";
}


// ------------------- Goblin class ----------------------

Goblin::Goblin(const string&name, int maxHealth, int attack) : Fighter(name,maxHealth, attack){
	//I would like to give them a weapon here, is that possible? ==> I don't think so
}

Goblin::~Goblin(){};

string Goblin::getType() const{
	return "Goblin";
}

void Goblin::attack(Player& p){
	if (p.getHealth() <= 0){
		throw std::logic_error("Stop! Stop! " + p.getName() + " is already dead."); //How can I make xxx be other.getName() ==> Easy enough it works like string
	}
	if (getHealth() <= 0){
		throw std::logic_error("Can't have a dead goblin attacking, we are not playing plant vs zombie");
	}
	int damage = getAttackingPower(); //Use of weapon in the main
	if (weapon_ != nullptr){
		damage += weapon_->getValue(); //Weapon makes the attack stronger only if he carry one 
	}
	bool armour = true; //the ennemy armour is taken into account for the damage
	p.recieveDamage(damage, armour);
}

// ------------------- Mage_Goblin class ----------------------
Mage_Goblin::Mage_Goblin(const string&name, int maxHealth, int attack) : Fighter(name,maxHealth, attack){ 
}

Mage_Goblin::~Mage_Goblin(){};

string Mage_Goblin::getType() const{
	return "Mage_Goblin";
}

void Mage_Goblin::attack(Player& p){
	if (p.getHealth() <= 0){
		throw std::logic_error("Stop! Stop! " + p.getName() + " is already dead."); //How can I make xxx be other.getName() ==> Easy enough it works like string
	}
	if (getHealth() <= 0){
		throw std::logic_error("Can't have a dead goblin attacking, we are not playing plant vs zombie");
	}
	int damage = getAttackingPower(); //Use of weapon in the main
	bool armour = false; //the ennemy armour is NOT taken into account for the damage (magic)
	//No use of weapon for him because he is already strong enough
	p.recieveDamage(damage, armour);
}


// ------------------- Doc_Goblin class ----------------------
//Works the same way as the healer but he can attack as well

Doc_Goblin::Doc_Goblin(const string&name, int maxHealth, int attack, int healing) : Fighter(name,maxHealth,attack), healing_(healing){ 
}

Doc_Goblin::~Doc_Goblin(){};

string Doc_Goblin::getType() const{
	return "Doc_Goblin";
}

void Doc_Goblin::attack(Player& p){
	if (p.getHealth() <= 0){
		throw std::logic_error("Stop! Stop! " + p.getName() + " is already dead."); //How can I make xxx be other.getName() ==> Easy enough it works like string
	}
	if (getHealth() <= 0){
		throw std::logic_error("Can't have a dead goblin attacking, we are not playing plant vs zombie");
	}
	int damage = getAttackingPower() ;
	if (weapon_ != nullptr){
		damage += weapon_->getValue(); //Weapon makes the attack stronger only if he carry one 
	}
	bool armour = true; //the ennemy armour is taken into account for the damage (magic)
	p.recieveDamage(damage, armour);
}

int Doc_Goblin::getHealingPower() const{
	return healing_;
}

void Doc_Goblin::heal(Player & p){
	if (getHealth() <=0 || p.getHealth() <= 0){
		throw std::logic_error("Dead goblin can't play the game fahhhh");
	}
	p.restoreHealth(getHealingPower());
}



// ------------------- Boss_Goblin class ----------------------
//Has every goblin capacity
Boss_Goblin::Boss_Goblin(const string&name, int maxHealth, int attack, int healing) : Fighter(name,maxHealth,attack), healing_(healing){ 
}

Boss_Goblin::~Boss_Goblin(){};

string Boss_Goblin::getType() const{
	return "Boss_Goblin";
}

void Boss_Goblin::attack(Player& p){
	if (p.getHealth() <= 0){
		throw std::logic_error("Stop! Stop! " + p.getName() + " is already dead."); //How can I make xxx be other.getName() ==> Easy enough it works like string
	}
	if (getHealth() <= 0){
		throw std::logic_error("Can't have a dead goblin attacking, we are not playing plant vs zombie");
	}
	int damage = getAttackingPower();
	bool armour = false; //the ennemy armour is NOT taken into account for the damage (magic)
	p.recieveDamage(damage, armour);
}

int Boss_Goblin::getHealingPower() const{
	return healing_;
}

void Boss_Goblin::heal(Player & p){
	if (getHealth() <=0 || p.getHealth() <= 0){
		throw std::logic_error("Dead goblin can't play the game fahhhh");
	}
	p.restoreHealth(getHealingPower());
}
