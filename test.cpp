#include <iostream>
#include "testPlayer.h"
#include "testDice.h"
using namespace std;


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