#include <iostream>
#include <random>
#include <chrono> // For high-precision time seeding
#include <thread>
using namespace std;

void typeText(const std::string &text, int delayMs = 35)
{
    for (char c : text)
    {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
    }
    std::cout << '\n';
}

int DiceRoll()
{
    // static ensures this initialization block only executes ONCE on the 1st call
    static mt19937 gen([]()
                       {
        // 1. Try to get a hardware value
        random_device rd;
        
        // 2. Get the current exact time in nanoseconds
        auto time_seed = chrono::high_resolution_clock::now().time_since_epoch().count();
        
        // 3. Get a unique memory address state 
        // (The OS loads the executable at a different memory slot every run)
        uintptr_t mem_address = reinterpret_cast<uintptr_t>(&time_seed);

        // 4. Blend them together using XOR (^). If rd() fails and returns a fixed 
        // number, the time and memory pointer will overwrite it with massive entropy.
        unsigned int final_seed = static_cast<unsigned int>(rd() ^ time_seed ^ mem_address);
        
        return mt19937(final_seed); }());

    uniform_int_distribution<int> distrib(1, 20);

    return distrib(gen);
}

void checkRoll()
{
    int res = DiceRoll();
    cout << res << endl;
    if (res >= 13)
    {
        cout << "Success!!" << endl;
    }
    else
    {
        cout << "Fail!!" << endl;
    }
}

class Character
{
private:
    // Static stats
    int health;
    int minDamage;
    int maxDamage;

public:
    Character(int health, int minDamage, int maxDamage)
    {
        this->health = health;
        this->minDamage = minDamage;
        this->maxDamage = maxDamage;
    };
    int GetHealth()
    {
        return health;
    }
    int DealDamage()
    {
        random_device rd;                                            // source of the random value to provide the seed.
        static mt19937 gen(rd());                                    // the engine that uses the seed to generate psuedorandom numbers squence (raw)
        uniform_int_distribution<int> distrib(minDamage, maxDamage); // converts the raw psuedorandom number sequence into a uniform distribution / range
        return distrib(gen);
    }
    void ReduceHealth(int damage)
    {
        health -= damage;
    }
};

class Player : public Character
{
private:
    // increase at start
    int stren = 8;
    int dext = 8;
    int intel = 8;

    void allocateStats()
    {
        int ptsRemaining = 2;
        while (ptsRemaining > 0)
        {
            typeText("Pick where to invest the points and enter the number of points.  1. Strength 2. Intelligence 3. Dexterity. ");
            // cout << "Pick where to invest the points and enter the number of points.  1. Strength 2. Intelligence 3. Dexterity. " << endl
            //  << endl;
            int statChoice;
            typeText("Choose your stat: 1. 2. or 3.: ");
            cin >> statChoice;
            int ptsinput;
            typeText("Enter the number of points to input 1. or 2.: ");
            cin >> ptsinput;
            if (statChoice < 1 || statChoice > 3 || ptsinput < 1 || ptsinput > 2)
            {
                cout << "invalid input" << endl
                     << endl;
            }
            else
            {
                if (ptsRemaining >= ptsinput)
                {
                    ptsRemaining -= ptsinput;

                    switch (statChoice)
                    {
                    case 1:
                        stren += ptsinput;
                        break;
                    case 2:
                        intel += ptsinput;
                        break;
                    case 3:
                        dext += ptsinput;
                        break;
                    }

                    cout << "Points Remaining: " << ptsRemaining << endl
                         << endl;
                }
                else
                {
                    cout << endl
                         << "You don't have enough points remaining!" << endl
                         << endl;
                }
            }
        }
    }

public:
    Player()
        : Character(30, 10, 15)
    {
    }
    void displayStats()
    {
        cout << endl
             << "Strength is: " << stren << endl
             << endl;
        cout << "Intelligence is: " << intel << endl
             << endl;
        cout << "Dexterity is: " << dext << endl
             << endl;
    }
    void BuildPlayer()
    {
        allocateStats();
        displayStats();
    }
    int GetIntelligence()
    {
        return intel;
    }
    int GetDexterity()
    {
        return dext;
    }
    int GetStrength()
    {
        return stren;
    }
};

class Level2
{
private:
    Player *p = nullptr;
    // bool incantationRecognized = false;
    bool KeyAcquired = false;
    bool DoorUnlocked = false;

public:
    void MassiveDoor(Player *player)
    {
        p = player;

        typeText("Your trek through the entrance area leads you to a door, upon the door you find a small lock. "
                 "A simple straight forward lock by the looks of it, if you are lucky then the key would be nearby. "
                 "What do you do?");

        bool triedKey = false;
        bool triedPick = false;
        bool triedBreak = false;

        while (!DoorUnlocked)
        {
            cout << '\n';
            if (!triedKey)
                cout << "1. Search the area for a key.\n";
            if (!triedPick)
                cout << "2. Attempt to pick the lock.\n";
            if (!triedBreak)
                cout << "3. Attempt to break the door down.\n";

            int choice;
            if (!(cin >> choice))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input.\n";
                continue;
            }

            if (choice == 1 && !triedKey)
            {
                triedKey = true;
                typeText("You start to look around and find the skeletal remains cattered in peices around the door, some of them are wearing armors identical to the elven crafstmanship, they are old and some are rusted. "
                         "Among the bones your eyes catch a glint of metal around the necks of one of the skeletons, you approach it and find a key hanging from a chain around the neck of the skeleton.");
                KeyAcquired = true;
                typeText("You take the key and walk back to the door, with a deep breath you insert the key into the lock and turn it, the lock clicks and the door opens.");
                DoorUnlocked = true;
            }
            else if (choice == 2 && !triedPick)
            {
                triedPick = true;
                cout << "\ndexterity check need 10 or higher.\n";
                int dexterityModifier = p->GetDexterity() - 8;
                cout << "Your dexterity modifier is: +" << dexterityModifier << '\n';

                int rolledNumber = DiceRoll();
                cout << "You rolled: " << rolledNumber << '\n';

                int finalRolledNumber = rolledNumber + dexterityModifier;
                cout << "After adding your modifier: +" << dexterityModifier << '\n';
                cout << "Your final rolled number is: " << finalRolledNumber << '\n';

                if (finalRolledNumber >= 10)
                {
                    cout << '\n';
                    typeText("You successfully pick the lock and the door opens.");
                    DoorUnlocked = true;
                }
                else
                {
                    cout << '\n';
                    typeText("Your pick breaks but the lock doesn't budge. You step back to reconsider your options.");
                }
            }
            else if (choice == 3 && !triedBreak)
            {
                triedBreak = true;
                cout << "\nstrength check need 12 or higher.\n";
                int strengthModifier = p->GetStrength() - 8;
                cout << "Your strength modifier is: +" << strengthModifier << '\n';

                int rolledNumber = DiceRoll();
                cout << "You rolled: " << rolledNumber << '\n';

                int finalRolledNumber = rolledNumber + strengthModifier;
                cout << "After adding your modifier: +" << strengthModifier << '\n';
                cout << "Your final rolled number is: " << finalRolledNumber << '\n';

                if (finalRolledNumber >= 12)
                {
                    cout << '\n';
                    typeText("You grab a nearby stone and smash it on the old lock successfully breaking it down and the door opens.");
                    DoorUnlocked = true;
                }
                else
                {
                    cout << '\n';
                    typeText("You try to lift the nearby rock but it is too heavy and you fail to break the lock. You step back to reconsider your options.");
                }
            }
            else
            {
                cout << "Invalid or unavailable choice. Pick from the remaining options.\n";
            }
        }
    }
    void Passageway(Player *player)
    {
        p = player;
        typeText("As the door creak open you feel a chill down your spine as you hear some whispers in old elvish tounge hit your ears... "
                 "You take a deep breath, regarding the whispers as just a gust of wind and paranoia and walk ahead. "
                 "The passageway is dark but your torch lights the way to show you the architecture, beneath the cobwebs, the runnle and the dust the walls depict some beautifully drawn carvings of promineat elven figures. From gods to warriors to kings and queens. Even in the dark there is beauty."
                 "You soon find yourself standing in front of a starnge structure.. on the ceiling is a circle of runes and the ground contains a mirror."
                 "You step a little closer and a ghostly spectre appears before you, he speaks in the same elvish tounge as the whispers had earlier. You recongnize them and convey the same in the natrual touge.");
        if (KeyAcquired == true)
        {
            typeText("The key in your pocket vibrates and you remove it, after seeing it the spectre calms and says something to you. which you do not understand but you see the spectre extend his hand"
                     "you show him the key and then the spectre nods and gestures you to pass ahead.");
        }
        else
        {
            typeText("The spectre simply coldly materializes a staff in his hand and says: INTUDER!");
            typeText("your actions: "
                     "1. speak an incantation to banish the spectre (Intelligence check)"
                     "2. Tip toe around to dodge the spectre's attacks (Dexterity check)"
                        "Make a pick (1 or 2): ");
            int choice;
            cin >> choice;
            if (choice == 1)
            {
                int intelligenceModifier = p->GetIntelligence() - 8;
                cout << endl
                     << "Intelligence Roll: need 14 or higher." << endl
                     << "Your Intelligence modifier is: +" << intelligenceModifier << endl;

                int rolledNumber = DiceRoll();

                cout << endl
                     << "You rolled: " << rolledNumber << endl;

                int finalRolledNumber = rolledNumber + intelligenceModifier;

                cout << "After adding your modifier: +" << intelligenceModifier << endl;
                cout << "Your final rolled number is: " << finalRolledNumber << endl;

                if (finalRolledNumber < 14)
                {
                    cout << endl
                         << "Your current health is: " << p->GetHealth() << endl;
                    p->ReduceHealth(2);
                    typeText("The incantation fails and the spectre attacks you for 2 points of damage.");
                    cout << endl
                         << "your health is: " << p->GetHealth();
                    typeText("the spectre then vanishes below the mirror.");
                }
                else
                {
                    cout << endl
                         << "you chant the incantation as the spectre recoils and swears in old elvish tounge, it lights up and dematrializes as you keep on chanting the old incantation. And finally it disappears into small fragments of dust." << endl;
                }
            }
            else if (choice == 2)
            {
                int dexterityModifier = p->GetDexterity() - 8;
                cout << endl
                     << "Dexterity Roll: need 14 or higher." << endl
                     << "Your Dexterity modifier is: +" << dexterityModifier << endl;

                int rolledNumber = DiceRoll();

                cout << endl
                     << "You rolled: " << rolledNumber << endl;

                int finalRolledNumber = rolledNumber + dexterityModifier;

                cout << "After adding your modifier: +" << dexterityModifier << endl;
                cout << "Your final rolled number is: " << finalRolledNumber << endl;

                if (finalRolledNumber < 14)
                {
                    cout << endl
                         << "Your current health is: " << p->GetHealth() << endl;
                    p->ReduceHealth(2);
                    typeText("You try your best to move around the narrow passgeway but the projectiles manage to find you dealing 2 points of damage.");
                    cout << endl
                         << "your health is: " << p->GetHealth();
                    typeText("the spectre then vanishes below the mirror.");
                }
                else
                {
                    typeText("You skillfully dodge the projectiles being fired to your back with you sharp senses and intuition and manage to endure long enough that they stop firing as the spectre disappears.");
                }
            }
        }
    }
};

class Game
{
private:
    Player player;
    // Enemy enemy;
    // TutorialRoom room;
    Level2 lvl2;

public:
    void StartGame()
    {
        // Building the character
        cout << endl;
        typeText("Welcome to the Text RPG Game!");
        cout << endl;
        typeText("To start off please build your character: ");
        player.BuildPlayer();

        // level 2.
        lvl2.MassiveDoor(&player);
        lvl2.Passageway(&player);
    }
};

int main()
{
    Game game;
    game.StartGame();
    // game.StartTutorial();
    return 0;
}