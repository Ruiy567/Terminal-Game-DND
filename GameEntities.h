#ifndef GAMEENTITIES_H_
#define GAMEENTITIES_H_

#include <iostream>
#include <string>
#include <memory>
#include <map> //Added by me for the objects
#include <sstream> //For stringstream
#include <stdexcept> //For error handling
#include <algorithm> //For max and other operations
using std::string;
using std::unique_ptr;
using std::map;
using std::stringstream;

class Player; // forward declaration so that Object can refer to Player

// ------------------ Object and its subclasses -------------------

class Object {
public:
	// Constructor, specifying the name and the value of an object
	Object(const string& name, int value);

	// Destructor
	virtual ~Object();

	// Return the name of the object
	string getName() const;

	// Return the value of the object
	int getValue() const;

	// Return a string giving details of the object
	string print() const;

	// Use this object on the given player
	virtual void use(Player& player) = 0;

	// Add any member functions if needed

	virtual string getType() const = 0; //Allow to get the type of the object and pure virtual to make object abstact

	virtual bool isConsumable() const; // To know if we need to remove it from the inventory

	// Add any protected/private member variables if needed

protected: 
	string name_;
	int value_;

// Overloaded output stream redirection operator, printing the object to
// the output stream
friend std::ostream& operator<<(std::ostream& os, const Object& o);

//friend void Player::pickup(unique_ptr<Object> o); //Would that work? ==> No

// You can also "friend" other classes

};

class Food : public Object {
public:
	// Constructor
	Food(const string& name, int value);

	// Destructor
	~Food();

	// Add any member functions if needed

	void use(Player& player) override;

	string getType() const override;

	bool isConsumable() const override;
	
	// Add any protected/private member variables if needed

};

class Weapon : public Object {
public:
	// Constructor
	Weapon(const string& name, int value);

	// Destructor
	~Weapon();

	// Add any member functions if needed

	void use(Player& player) override;

	string getType() const override;

	//void effect(Player& player); //How do I do that?? ==> maybe for magic
	// Add any protected/private member variables if needed

};

class Armour : public Object {
public:
	// Constructor
	Armour(const string& name, int value);

	// Destructor
	~Armour();

	// Add any member functions if needed

	void use(Player& player) override;

	string getType() const override;

	// Add any protected/private member variables if needed

};

//New class Shield

class Shield : public Object {
public:
	//Constructor
	Shield(const string&name, int value);

	//Destructor
	~Shield();

	void use(Player& player) override;

	string getType() const override;
};

// ----------------- Player and its subclasses --------------------

class Player {
public:
	// Constructor, specifying the name and max health of the player
	Player(const string& name, int maxHealth);

	// Destructor
	virtual ~Player(); //To make it work with the childs classes

	// Return the name of the player
	string getName() const;

	// Return the current health of the player
	int getHealth() const;

	// Return the max health of the player
	int getMaxHealth() const;

	// Return a string giving details of a player
	virtual string print() const;

	// Return a string listing all objects this player owns
	string getInventory() const;

	string getBetterInventory() const;

	//Return a int of how much money a player has
	int getMoney() const;

	//Change player's money
	void editMoney(int newmoney);

	// Add the object pointed to by the unique pointer to the
	// inventory of objects this player carries.
	// As this is a unique pointer, it has to be "moved" into this
	// function using std::move().
	void pickup(unique_ptr<Object> obj); //Can I make this one pure virtual? ==> No cause same for everyone

	// Use the object with the given name
	//Do I want/need to make it specific to each type of player?
	bool use(const string& name, Player& player);
	bool use(const string& name);

	// Add any member functions if needed

	virtual void recieveDamage(int damage, bool armour); //bool armour because some attack don't take into account the armour

	void restoreHealth(int health);

	virtual void setWeapon(Weapon * w);

	void setArmour(Armour * a);

	virtual void setShield(Shield * s); //Use for the tank

	//virtual void setShield(Shield * s); //Only a Tank can have a shield

	virtual string getType() const = 0; //Allow to get the type of the object and pure virtual to make object abstact

	// Add any protected or private member variables
protected:
	int health_;
	int max_health_;
	string name_;
	map <string, unique_ptr<Object>> inventory_; //map for the inventory management
	Weapon * weapon_; //For the weapon in use, start with nothing
	Armour * armour_; //For the armour in use, start with nothing
	int money_; // For gambling purpose only

// Overloaded stream redirection operator, printing the player to
// the given output stream
friend std::ostream& operator<<(std::ostream& os, const Player& p);

// You can "friend" other classes
};

class Fighter : public Player {
public:
	// Constructor
	Fighter(const string& name, int maxHealth, int attackingPower);

	// Destructor
	~Fighter();

	// Return the attacking power of the player
	int getAttackingPower() const;

	// Attack the specified player, he can carry 2 weapons
	virtual void attack(Player& other);

	// Add any other functions if needed

	string getType() const override;

	void setWeapon(Weapon * w) override; 

	// Return a string giving details of a player
	string print() const override;
	// Add any protected/private member variables if needed
protected:
	int attack_; //Give the attack power of the FIghter

private:
	Weapon * second_weapon_; //Only a fighter can have 2 weapons

};

class Healer : public Player {
public:
	// Constructor
	Healer(const string& name, int maxHealth, int healingPower);

	// Destructor
	~Healer();

	// Return the healing power of the player
	int getHealingPower() const;

	// Heal the specified player
	void heal(Player& other);

	// Add any other functions if needed

	string getType() const override;

	// Return a string giving details of a player
	string print() const override;

	// Add any protected/private member variables if needed
private:
	int healing_; //Give the healing power of the Healer
};


class Tank : public Player {
public:
	// Constructor
	Tank(const string& name, int maxHealth, int attackingPower);

	// Destructor
	~Tank();

	//Get the type
	string getType() const override;

	//Get the attack_power
	int getAttackingPower() const;

	//Set the shield
	void setShield(Shield * s) override;

	//He can attack like the fighter
	void attack(Player& player);

	//He can attack like the fighter but he can also block. While blocking if an ennemy attacks him he has a shield (if he holds it) as an additional damage reduction
	bool blocking() const;

	void recieveDamage(int damage, bool armour) override;

	// Return a string giving details of a player
	string print() const override;

private:
	int attack_;
	Shield * shield_; //Only a tank can carry a shield
};

class Monk : public Player {
public:
	//Constructor 
	Monk(const string&name, int maxHealth, int faith);

	//Destructor
	~Monk();

	//Get the faith of the monk
	int getFaith() const;

	//Attack of the monk - faith don't take into account the armour but he can't carry a weapon
	void attack(Player& player);

	//Get the type
	string getType() const override;

	// Return a string giving details of a player
	string print() const override;

private:
	int faith_;
};

//--------------------------------- Ennemy class control ---------------------------------
//They will all have weapon and armour already equiped (or not).

class Goblin : public Fighter { //DPS but weak
public:
	//Constructor
	Goblin(const string&name, int maxHealth, int attack);

	//Destructor
	~Goblin();

	//GetType
	string getType() const override;

	//Attacks basic, can only use one weapon
	void attack(Player& p) override;
};

class Mage_Goblin : public Fighter{ //weak and attacks pierece through armor? ==>sure
public:
	//Constructor
	Mage_Goblin(const string&name, int maxHealth, int attack);

	//Destructor
	~Mage_Goblin();

	//Get type
	string getType() const override;

	//Attacks that piereces through ennemy armour
	void attack(Player& p) override;
};

class Doc_Goblin : public Fighter{ //Heal his friends goblin (so cuteeee) and he can attack
public:
	//Constructor
	Doc_Goblin(const string&name, int maxHealth, int attack, int healing);

	//Destructor
	~Doc_Goblin();

	//Can heal others
	void heal(Player& p);

	//GetType
	string getType() const override;

	//Attacks basic, can only use one weapon
	void attack(Player& p) override;

	//Give the healing power
	int getHealingPower() const;
private:
	int healing_;
};

class Boss_Goblin : public Fighter{ //Last boss of the adventure, can do everything that the others goblin do (only heal himself)
public:
	//Constructor
	Boss_Goblin(const string&name, int maxHealth, int attack, int healing);

	//Destructor
	~Boss_Goblin();

	//GetType
	string getType() const override;

	//SuperAttck;
	void attack(Player& p) override;

	//Can heal as well
	void heal(Player& p);

	//Give the healing power
	int getHealingPower() const;

private:
	int healing_;
};

#endif /* GAMEENTITIES_H_ */
