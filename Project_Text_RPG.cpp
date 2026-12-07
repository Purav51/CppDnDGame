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
class Enemy : public Character
{
public:
    Enemy()
        : Character(40, 10, 20)
    {
    }
};
class TutorialRoom
{
private:
    Player *player = nullptr; // decalration of a pointer that later on will point to the respective player.
public:
    void BeginRoomTutorial(Player *CurrPlayer)
    {
        this->player = CurrPlayer;
        cout << "You wake up in a dark room illuminated by a few candlelights, hanging in the air. Your vision that was blurry starts to settle. What do you do?" << endl
             << endl;
        cout << "1. Get up and Look around" << endl
             << "2. Check yourself" << endl;
        ProcessChoice1();
        cout << "Around the room you notice 3 things along with a bed, a chest, a book and a small shiv stuck inside a jar. What do you do?" << endl
             << endl;
        cout << "1. Go to bed. " << endl
             << "2. Try to open the chest" << endl
             << "3. Examine the book." << endl
             << "4. Try to remove the shiv" << endl;
        ProcessChoice2();
    }
    void ProcessChoice1()
    {
        bool TutFinished = false;

        // a while loop that runs infinitely until the player picks the right choice
        while (TutFinished != true)
        {
            int Choice;
            cin >> Choice;
            switch (Choice)
            {
            case 1:
                cout << "You try to jolt up normally but an ache in the backside of your head prevents you from sudden movements,you slowly move up and stand on your feet." << endl;
                TutFinished = true;
                break;
            case 2:
                player->displayStats();
                cout << endl
                     << "You seem to be fine for the most part, other than a headache you don't feel particularly bad. What do you do? 1. Get up and look around." << endl
                     << "Make a pick (1 or 2): ";
                break;
            default:
                cout << "please enter 1 or 2.";
                break;
            }
        }
    }
    void ProcessChoice2()
    {
        bool TutFinished = false;
        while (TutFinished != true)
        {
            int Choice;
            cin >> Choice;

            switch (Choice)
            {
            case 1:
            {
                cout << "You slowly move and lie down face first on the bed. "
                     << "Within a few seconds your eyes shut."
                     << endl;

                TutFinished = true;
                break;
            }

            case 2:
            {
                cout << endl
                     << "Strength Check: need to roll 12 or higher"
                     << endl;

                int result = DiceRoll();

                cout << "You rolled: " << result << endl;

                if (result >= 12)
                {
                    cout << "Success!" << endl;
                    cout << "The chest opens and you find a bottle of water "
                         << "and some clean clothes inside."
                         << endl;
                }
                else
                {
                    cout << "The chest doesn't budge." << endl;
                }

                cout << endl
                     << "What do you do now?"
                     << endl
                     << "1. Go to bed"
                     << endl
                     << "3. Examine the book"
                     << endl
                     << "4. Try to remove the shiv"
                     << endl;

                cin >> Choice;

                if (Choice == 1 || Choice == 3 || Choice == 4)
                {
                    TutFinished = true;
                    break;
                }
                else
                {
                    cout << "Please pick 1, 3 or 4."
                         << endl;
                }

                break;
            }
            case 3:
            {
                cout << endl
                     << "Intelligence Check: need to roll 12 or higher"
                     << endl;

                int result = DiceRoll();
                cout << "You rolled: " << result << endl;

                if (result >= 12)
                {
                    cout << "Success!" << endl;
                    cout << "The book is a famous tome containing the history of the land. You pass the pages and  find the mention of a paladin's dungeon where a legendary sword was burried." << endl;
                }
                else
                {
                    cout << "You aren't able to figure out everything but you do see a map and a location marked with a red crossed and the name of the place called The Paladin's Rest." << endl;
                }
                cout << endl
                     << "What do you do now?"
                     << endl
                     << "1. Go to bed"
                     << endl
                     << "2. Try to Open the Chest"
                     << endl
                     << "4. Try to remove the shiv"
                     << endl;

                cin >> Choice;

                if (Choice == 1 || Choice == 2 || Choice == 4)
                {
                    TutFinished = true;
                    break;
                }
                else
                {
                    cout << "Please pick 1, 2 or 4."
                         << endl;
                }
                break;
            }
            default:
            {
                cout << "Please enter 1, 2, 3 or 4."
                     << endl;

                break;
            }
            }
        }
    }
};
void TrapMechanic(Player &player)
{
    cout << endl
         << "Trap fired!! Dexterity saving throw needed" << endl;
    int dexterityModifier = player.GetDexterity() - 8;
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
             << "Your current health is: " << player.GetHealth() << endl;
        player.ReduceHealth(2);
        cout << endl
             << "The trap hits you and does 2 points of damage." << endl
             << "your health is: " << player.GetHealth();
    }
    else
    {
        cout << endl
             << "You avoid the trap sucessfuly." << endl;
    }
}
class Level1
{
private:
    Player *p = nullptr;
    bool incantationRecognized = false;
    void Trap(Player *player)
    {
        TrapMechanic(*p);
    }

public:
    void Entrance(Player *player)
    {
        this->p = player;

        cout << endl;
        typeText("You find yourself staring at the mouth of a giant cave. "
                 "According to the map you recovered from the chest in that tavern, "
                 "this is where the sword of the king's paladin is kept, along with his treasures.");

        cout << endl;
        typeText("What do you do?");
        cout << "1. Enter the cave." << endl
             << "2. Look around." << endl;

        int choice;
        cin >> choice;

        if (choice == 1)
        {
            cout << endl;
            typeText("You grip your torch, check your gear, take a breath and...");
            incantationRecognized = false;
        }

        if (choice == 2)
        {
            int intelligenceModifier = p->GetIntelligence() - 8;
            cout << endl
                 << "Intelligence roll: need 14 or higher." << endl
                 << "Your intelligence modifier is: +" << intelligenceModifier << endl;

            int rolledNumber = DiceRoll();

            cout << endl
                 << "You rolled: " << rolledNumber << endl;

            int finalRolledNumber = rolledNumber + intelligenceModifier;

            cout << "After adding your modifier: +" << intelligenceModifier << endl;
            cout << "Your final rolled number is: " << finalRolledNumber << endl;

            if (finalRolledNumber >= 14)
            {
                cout << endl;
                typeText("You notice a carving on the wall, written in a strange language, "
                         "but you recognize a few words written in elven script that read as an incantation of sorts. This can be useful.");
                incantationRecognized = true;
            }
            else
            {
                cout << endl;
                typeText("You notice a carving on the wall, written in a strange language, "
                         "but you can't recognize it.");
                incantationRecognized = false;
            }
        }

        cout << endl;
        typeText("You venture forth.");
        // End of Entrance area
    }
    void CaveArea(Player *player)
    {
        this->p = player;
        // inside the cave:
        cout << endl;
        typeText("You walk through the cave, the walls are damp and the air is thick.");
        typeText("Your torch seems to be the only light source as you descend deeper into the cave."
                 "After a certain point, the mouth of the cave had become a distant small point far away."
                 "As your eyes adjust to the dark you start to notice some broken statues on the floor. They seem to be of some sort of elven warriors, but they are broken and shattered. You notice a few more statues sorrunding the area");
        typeText("Would you like to examine the statues more closely? 1. Yes 2. No");
        int choice;
        cin >> choice;

        if (choice == 1)
        {
            cout << endl;
            typeText("You examine the statues and notice that they are all broken and shattered, You hear a click beneath your foot and a trap is triggered.");
            typeText("You notice some words in elvish floating before you, asking for an incantation to be spoken.");
            if (incantationRecognized == true)
            {
                cout << endl;
                typeText("You speak the incantation you recognized earlier and the words fade away and the quiet return");
                //  << "You speak the incantation you recognized earlier and the words fade away and the quiet return" << endl;
            }
            else
            {
                Trap(player);
            }
        }
        else
        {
            cout << endl;
            typeText("You decide to ignore the statues and continue on your way.");
        }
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

        typeText("Your trek through the entrance area leads you to a door, upon the door you find a small lock. \n"
                 "A simple straight forward lock by the looks of it, if you are lucky then the key would be nearby. \n"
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
                typeText("You start to look around and find the skeletal remains cattered in peices around the door, some of them are wearing armors identical to the elven crafstmanship, they are old and some are rusted. \n"
                         "Among the bones your eyes catch a glint of metal around the necks of one of the skeletons, you approach it and find a key hanging from a chain around the neck of the skeleton. \n");
                KeyAcquired = true;
                typeText("You take the key and walk back to the door, with a deep breath you insert the key into the lock and turn it, the lock clicks and the door opens. \n");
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
                    typeText("You successfully pick the lock and the door opens. \n");
                    DoorUnlocked = true;
                }
                else
                {
                    cout << '\n';
                    typeText("Your pick breaks but the lock doesn't budge. You step back to reconsider your options. \n");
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
                    typeText("You grab a nearby stone and smash it on the old lock successfully breaking it down and the door opens. \n");
                    DoorUnlocked = true;
                }
                else
                {
                    cout << '\n';
                    typeText("You try to lift the nearby rock but it is too heavy and you fail to break the lock. You step back to reconsider your options. \n");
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
        typeText("As the door creak open you feel a chill down your spine as you hear some whispers in old elvish tounge hit your ears... \n"
                 "You take a deep breath, regarding the whispers as just a gust of wind and paranoia and walk ahead. \n"
                 "The passageway is dark but your torch lights the way to show you the architecture, beneath the cobwebs, the runnle and the dust the walls depict some beautifully drawn carvings of promineat elven figures. From gods to warriors to kings and queens. Even in the dark there is beauty. \n"
                 "You soon find yourself standing in front of a starnge structure.. on the ceiling is a circle of runes and the ground contains a mirror. \n"
                 "You step a little closer and a ghostly spectre appears before you, he speaks in the same elvish tounge as the whispers had earlier. You do not understand them and convey the same in the natrual touge. \n");
        if (KeyAcquired == true)
        {
            typeText("The key in your pocket vibrates and you remove it, after seeing it the spectre calms and says something to you. which you do not understand but you see the spectre extend his hand \n"
                     "you show him the key and then the spectre nods and gestures you to pass ahead. \n");
        }
        else
        {
            typeText("The spectre simply coldly materializes a staff in his hand and says: INTUDER! \n");
            typeText("your actions: "
                     "1. speak an incantation to banish the spectre (Intelligence check) \n"
                     "2. Tip toe around to dodge the spectre's attacks (Dexterity check) \n"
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
                    typeText("The incantation fails and the spectre attacks you for 2 points of damage. \n");
                    cout << endl
                         << "your health is: " << p->GetHealth();
                    typeText("the spectre then vanishes below the mirror. \n");
                }
                else
                {
                    typeText("you chant the incantation as the spectre recoils and swears in old elvish tounge, it lights up and dematrializes as you keep on chanting the old incantation. And finally it disappears into small fragments of dust. \n");
                    cout << endl;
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
                    typeText("You try your best to move around the narrow passgeway but the projectiles manage to find you dealing 2 points of damage. \n");
                    cout << endl
                         << "your health is: " << p->GetHealth();
                    typeText("the spectre then vanishes below the mirror. \n");
                }
                else
                {
                    typeText("You skillfully dodge the projectiles being fired to your back with you sharp senses and intuition and manage to endure long enough that they stop firing as the spectre disappears. \n");
                }
            }
        }
    }
};
class Game
{
private:
    Player player;
    Enemy enemy;
    TutorialRoom room;
    Level1 lvl1;
    Level2 lvl2;

public:
    void StartGame()
    {
        // Building the character
        cout << endl;
        typeText("Welcome to the Text RPG Game!");
        //  << "Welcome!!" << endl
        //  << endl;
        cout << endl;
        typeText("To start off please build your character: ");
        //  << "to start off please build your character: " << endl
        //  << endl;
        player.BuildPlayer();

        //  level 1.
        lvl1.Entrance(&player);
        lvl1.CaveArea(&player);

        // level 2.
        lvl2.MassiveDoor(&player);
        lvl2.Passageway(&player);
    }

    // Combat Mechanics
    void AttackPlayer()
    {
        int damage = enemy.DealDamage();
        cout << "Player health is: " << player.GetHealth() << endl;
        player.ReduceHealth(damage);
        cout << "Enemy attacked the player for "
             << damage << " damage." << endl;
        cout << "Player health is now: "
             << player.GetHealth() << endl;
    }
    void AttackEnemy()
    {
        int damage = player.DealDamage();
        cout << "Enemy health is: " << enemy.GetHealth() << endl;
        enemy.ReduceHealth(damage);
        cout << "Player attacked enemy for " << damage << " damage." << endl;
        cout << "Enemy health is now: " << enemy.GetHealth() << endl;
    }
    void StartTutorial()
    {
        room.BeginRoomTutorial(&player);
    }
};

int main()
{
    Game game;
    game.StartGame();
    // game.StartTutorial();
    return 0;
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
