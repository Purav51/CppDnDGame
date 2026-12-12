#include <iostream>
#include "testPlayer.h"
#include "testDice.h"
#include "Levels.h"
using namespace std;

class Level3
{
    Player *p = nullptr;
    bool pickedUpMarble = false;

public:
    void OldHall(Player *player)
    {
        p = player;
        int choice;
        bool correctOptionInput = false;
        typeText("After walking within the dark you notice a ray of light pouring inside through the cracks on the cave walls. \n"
                 "You see more murals and depictions of elven culture, they were a mix of known and unknown traditions.\n"
                 "Along with these you also see some collapsed pillars. the Room itself feels a little bigger than the usual ones. You then look down to notice something beneath the dust... \n"
                 "Broken and cracked but still visible... white, with outlines of certain yellow coloured marble. If sold to the right buyer this could sell for quite the high price. \n");
        typeText("1. leave it, this could be cursed. \n"
                 "2. Pocket the marble, no harm in making some extra coin.");
        while (correctOptionInput == false)
        {
            cin >> choice;
            if (choice == 1)
            {
                typeText("The marble sure has an exquisite look to it, but with what ou've had to expereince in this cave so far... it may be better to leave it.");
                pickedUpMarble = false;
                correctOptionInput = true;
            }
            else if (choice == 2)
            {
                typeText("You slip the mable in your bag while looking around, you wonder why? there is noone other than you in this cave........ \n"
                         "right?");
                pickedUpMarble = true;
                correctOptionInput = true;
            }
            else
            {
                cout << endl
                     << "incorrect choice please pick between 1 or 2" << endl;
                correctOptionInput = false;
            }
        }
    }
    void FinalGaurdian(Player *player)
    {
        int choice;
        bool feetPlanted = false;
        bool PaladinConvinced = false;
        p = player;
        typeText("You see at the edge of the room an outline of what seems like a massive statue. \n"
                 "As you approach the light from your torch makes it clear that it is indeed a statue of the King's paladin himself. \n"
                 "The pose of the statue depicts the paladin standing straight with his legendary sword held firmly in his hand, his head wearing his helm looking down as if straight at you, Even on a statue made of rocks the details on the armor portions are impressive you walk around the statue to examine it's make when you feel a small rumble in your feet. \n"
                 "Your turn to see a rock wall slowly opening up behind you to reveal what you have been seeking since the start of this little adventure. \n"
                 "Tucked within a rock formation, the sword of the king's paladin lay shining bright by reflecting the bounding light hitting through the cracks and on the base of that rock is the chest filled with gold and gemstones of elven make. \n");
        typeText("What wold you like to do? \n"
                 "1. Check the doorway for traps \n"
                 "2. Go and get the tressure ofcourse! \n");
        cin >> choice;
        // while (choice != 1 && choice != 2)
        // {
        //     cout << endl
        //          << "incorrect option please pick between 1 or 2.";
        // }
        if (choice == 1)
        {
            cout << endl
                 << "Intelligence Check (7 or higher)" << endl;
            int intelligenceModifier = p->GetIntelligence() - 8;
            cout << endl
                 << "Intelligence Roll: need 7 or higher." << endl
                 << "Your Intelligence modifier is: +" << intelligenceModifier << endl;

            int rolledNumber = DiceRoll();

            cout << endl
                 << "You rolled: " << rolledNumber << endl;

            int finalRolledNumber = rolledNumber + intelligenceModifier;

            cout << "After adding your modifier: +" << intelligenceModifier << endl;
            cout << "Your final rolled number is: " << finalRolledNumber << endl;
            if (finalRolledNumber >= 7)
            {
                typeText("No traps... but you do see a faint glimpse of runes placed upon the chests, whatever they must be connected to the sword. \n");
                feetPlanted = false;
            }
            else
            {
                typeText("You don't notice any traps.\n");
                feetPlanted = false;
            }
        }
        else if (choice == 2)
        {
            typeText("You walk up to the chest but as you get closer yo unotice the outlines of some runes, you feel a small sense of static current on your feet and then you can't move them around. \n");
            feetPlanted = true;
        }

        typeText("the cave starts to rubble and as you look behind you you see the walls start to crack and the light starts to enter the cave and hits the statue... \n it starts to crack and crumble and then it bursts... \n out comes a tall figure weilding a spectral sword that looks just like the one on the rock formation. \n he dives straight at you with grace and does a wild swing of his sword. \n");

        if (feetPlanted == true)
        {
            typeText("You are unable to move your feet and the spectral sword hits you for 22 points of damage. \n");
            p->ReduceHealth(22);
            cout << endl
                 << "your health is: " << p->GetHealth();
        }
        else
        {
            typeText("You dive to the side and avoid the swing but it does manage to conenct to the cloth of your shoulder ripping it but you manage to avoid to avoid the strike. \n");
        }

        typeText("The paladin then stands straight and speaks \n"
                 "A human. You managed to find this place and you even bothered to check inside, very commendable. \n"
                 "So.. Do you need the sword or the treasure? \n");
        int choice2;
        cout << endl
             << "1. Sword." << endl
             << "2. Treasure" << endl
             << "3. None" << endl;
        cin >> choice2;
        // while (choice2 != 1 || choice != 2 || choice != 3)
        // {
        //     cout << "pick between 1, 2 or 3";
        // }
        switch (choice2)
        {
        case 1:
        {
            typeText("Ahh.. well then let us see how good you are in combat.");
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
                typeText("despite only carring a simple knife, you manage to parry the incoming blow and with the right timing you swing the dagger to hit the paladin. \n The paladin recoils and returns to his original stance. \n he looks at you and says: \n"
                         "well struck Human. Ateast you are good with a blade. \n");
            }
            else
            {
                typeText("You take your dagger out but the impact from the sword was too great dealing 2 points of damage.");
                p->ReduceHealth(2);
                cout << "your health is: " << p->GetHealth();
            }
            PaladinConvinced = true;
            break;
        }

        case 2:
        {
            if (pickedUpMarble == true)
            {
                typeText("A theif... well I am not surprised. You did pick up the last remnants of this beatuiful hall. \n Let us see if your footwork is as good as your greed. \n");
            }
            else
            {
                typeText("A theif... Let us see if your footwork is as good as your greed. \n");
            }
            cout << "\ndexterity check need 12 or higher.\n";
            int dexterityModifier = p->GetDexterity() - 8;
            cout << "Your dexterity modifier is: +" << dexterityModifier << '\n';

            int rolledNumber2 = DiceRoll();
            cout << "You rolled: " << rolledNumber2 << '\n';

            int finalRolledNumber2 = rolledNumber2 + dexterityModifier;
            cout << "After adding your modifier: +" << dexterityModifier << '\n';
            cout << "Your final rolled number is: " << finalRolledNumber2 << '\n';

            if (finalRolledNumber2 >= 12)
            {
                typeText("You see the incoming strike and time your side step to avoid the strike \n"
                         "The paladin straightens and returns to his original stance. \n"
                         "Well done. Quick you are. \n");
            }
            else
            {
                typeText("You see the strike and try to dodge but it lands dealing 2 points of damage.");
                p->ReduceHealth(2);
                cout << "your health is: " << p->GetHealth();
            }
            PaladinConvinced = true;
            break;
        }
        case 3:
        {
            typeText("Is that so? well then let me give you a riddle. \n"
                     "The old elf rests both hands upon the pommel of his sword. His eyes, though clouded with age, remain sharp. \n he then speaks softly but with composure."
                     "I am born when darkness draws near, \n Yet I perish when the dawn is clear. \n I have no voice, yet I guide the lost, \n And those who follow me must count the cost. \n I can be held, but never owned, \n I can be shared, but never grown. \n What am I?");

            int RiddleAns;
            cout << endl
                 << "1. A gem." << endl
                 << "2. A candle " << endl
                 << "3. Sand";
            cin >> RiddleAns;
            // while (RiddleAns != 1 || RiddleAns != 2 || RiddleAns != 3)
            // {
            //     cout << endl
            //          << "incorrect option please pick between 1 or 2 or 3.";
            // }
            if (RiddleAns != 2)
            {
                typeText("Wrong Answer. \n"
                         "The Paladin strikes dealing 2 points of damage");
                p->ReduceHealth(2);
                cout << "your health is: " << p->GetHealth();
            }
            else
            {
                typeText("correct. You are a wise man \n");
            }
            PaladinConvinced = true;
            break;
        }
        default:
            cout << "Invalid choice. Please select 1, 2 or 3." << endl;
            break;
        }
    }
};

class Game
{
private:
    Player player;
    // TutorialRoom room;
    Level1 lvl1;
    Level2 lvl2;
    Level3 lvl3;

public:
    void StartGame()
    {
        // Building the character
        cout << endl;
        typeText("Welcome to the Text RPG Game!");
        cout << endl;
        typeText("To start off please build your character: ");
        player.BuildPlayer();

        // //  level 1.
        // lvl1.Entrance(&player);
        // lvl1.CaveArea(&player);

        // // level 2.
        // lvl2.MassiveDoor(&player);
        // lvl2.Passageway(&player);

        lvl3.OldHall(&player);
        lvl3.FinalGaurdian(&player);
    }
};

int main()
{
    Game game;
    game.StartGame();
    // game.StartTutorial();
    return 0;
}