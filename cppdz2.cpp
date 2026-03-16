#include <iostream>
#include <string>

using namespace std;

class Character
{
private:
    string name;
    float health;
    float max_health;
    bool is_dead;

    void UpdateIsDead()
    {
        this->is_dead = getHealth() <= 0;

        if (is_dead)
        {
            cout << this->name << " has died!" << endl;
        }
    }

public:
    Character(string name, float health)
    {
        this->name = name;
        this->health = health;
        this->max_health = health;
        UpdateIsDead();
    }

    void getInfo()
    {
        cout << "Name: " << name
             << "; Health: " << health << "/" << max_health << ";\n";
    }

    float getHealth()
    {
        return health;
    }

    string getName()
    {
        return name;
    }

    void setHealth(float health)
    {
        this->health = health;

        if (health < 0)
        {
            this->health = 0;
        }

        if (health > max_health)
        {
            this->health = max_health;
        }

        UpdateIsDead();
    }

    void heal(float heal)
    {
        setHealth(getHealth() + heal);
    }

    void damage(float damage)
    {
        setHealth(getHealth() - damage);
    }
};

class Warrior : public Character
{
private:
    float strength;

public:
    Warrior(string name, float health, float strength)
        : Character(name, health)
    {
        this->strength = strength;
    }

    void attack(Character* victim)
    {
        victim->damage(strength);
    }

    float getDamage()
    {
        return strength;
    }

    void getInfo()
    {
        cout << "Name: " << getName()
             << "; Health: " << getHealth()
             << "; Strength: " << getDamage() << ";\n";
    }
};

class Zealot : public Character
{
private:
    float mana;

public:
    Zealot(string name, float health, float mana)
        : Character(name, health)
    {
        this->mana = mana;
    }

    void heal(Character* target, float heal)
    {
        if (heal > mana)
        {
            cout << "Not enough mana!" << endl;
            return;
        }

        target->heal(heal);
        this->mana -= heal;
    }

    float getMana()
    {
        return mana;
    }

    void getInfo()
    {
        cout << "Name: " << getName()
             << "; Health: " << getHealth()
             << "; Mana: " << getMana() << ";\n";
    }
};

class Necromancer : public Zealot
{
public:
    Necromancer(string name, float health, float mana)
        : Zealot(name, health, mana) {}

    void revive(Character* target)
    {
        if (target->getHealth() > 0)
        {
            cout << target->getName() << " is not dead!" << endl;
            return;
        }

        float revive_health = 10;

        cout << getName() << " revived " << target->getName() << "!" << endl;
        target->setHealth(revive_health);
    }
};

class Thief : public Warrior
{
public:
    Thief(string name, float health, float strength)
        : Warrior(name, health, strength) {}

    void stealLife(Character* target)
    {
        float damage = getDamage() / 2;

        target->damage(damage);

        float heal_amount = damage / 2;

        heal(heal_amount);

        cout << getName() << " stole life from " << target->getName() << endl;
    }
};

int main()
{
    Warrior w1("uno", 100, 150);
    Warrior w2("dos", 100, 30);
    Zealot zealot1("tres", 100, 10);

    w1.getInfo();
    cout << endl;

    w2.getInfo();

    cout << "--------------------" << endl;

    w1.attack(&w2);
    w2.attack(&w1);

    w1.getInfo();
    cout << endl;

    w2.getInfo();

    cout << "--------------------" << endl;

    zealot1.getInfo();
    zealot1.heal(&w1, 5);

    cout << endl;
    w1.getInfo();

    cout << "--------------------" << endl;
    zealot1.getInfo();

    cout << "--------------------" << endl;

    Necromancer necro("necro", 80, 50);
    Thief thief("thief", 90, 40);

    w1.attack(&w2); 
    w1.attack(&w2); 

    necro.revive(&w2);

    w2.getInfo();

    cout << "--------------------" << endl;

    thief.stealLife(&w1);

    thief.getInfo();
    w1.getInfo();

    return 0;
}
