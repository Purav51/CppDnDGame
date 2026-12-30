#pragma once
#include <iostream>
#include <random>
#include "testPlayer.h"
#include "testDice.h"
using namespace std; 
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
void Trap(Player *player)
{
    TrapMechanic(*player);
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
        do
        {
            cin >> choice;
            if (choice != 1 && choice != 2)
            {
                cout << "Incorrect Choice. Please pick between options 1 or 2 and type the corresponding number." << endl;
            }

        } while (choice != 1 && choice != 2);
        if (choice == 1)
        {
            cout << endl;
            typeText("You grip your torch, check your gear, take a breath and...");
            incantationRecognized = false;
        }

        else if (choice == 2)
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
        do
        {
            cin >> choice;
            if (choice != 1 && choice != 2)
            {
                cout << "Incorrect Choice. Please pick between options 1 or 2 and type the corresponding number." << endl;
            }

        } while (choice != 1 && choice != 2);
        if (choice == 1)
        {
            cout << endl;
            typeText("You examine the statues and notice that they are all broken and shattered, You hear a click beneath your foot and a trap is triggered.");
            typeText("You notice some words in elvish floating before you, asking for an incantation to be spoken.");
            if (incantationRecognized == true)
            {
                cout << endl;
                typeText("You speak the incantation you recognized earlier and the words fade away and the quiet return");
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
            do
            {
                cin >> choice;
                if (choice != 1 && choice != 2)
                {
                    cout << "Incorrect Choice. Please pick between options 1 or 2 and type the corresponding number." << endl;
                }

            } while (choice != 1 && choice != 2);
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
                typeText("The marble sure has an exquisite look to it, but with what ou've had to expereince in this cave so far... \n it may be better to leave it.");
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
                     << "incorrect choice please pick between 1 or 2 \n"
                     << endl;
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
                 "The pose of the statue depicts the paladin standing straight with his legendary sword held firmly in his hand. \n His head wearing his helm looking down as if straight at you. \n Even on a statue made of rocks the details on the armor portions are impressive you walk around the statue to examine it's make when you feel a small rumble in your feet. \n"
                 "Your turn to see a rock wall slowly opening up behind you to reveal what you have been seeking since the start of this little adventure. \n"
                 "Tucked within a rock formation, the sword of the king's paladin lay shining bright by reflecting the bounding light hitting through the cracks. \n On the base of that rock is the chest filled with gold and gemstones of elven make. \n");
        typeText("What wold you like to do? \n"
                 "1. Check the doorway for traps \n"
                 "2. Go and get the tressure ofcourse! \n");

        do
        {
            cin >> choice;
            if (choice != 1 && choice != 2)
            {
                cout << "Incorrect Choice. Please pick between options 1 or 2 and type the corresponding number." << endl;
            }

        } while (choice != 1 && choice != 2);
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
        cout << endl << "Choose your answer" << endl
             << "1. Sword." << endl
             << "2. Treasure" << endl
             << "3. None" << endl;
        do
        {
            cin >> choice2;
            if (choice2 != 1 && choice2 != 2 && choice2 != 3)
            {
                cout << "Incorrect Choice. Please pick between options 1 or 2 and type the corresponding number." << endl;
            }

        } while (choice2 != 1 && choice2 != 2 && choice2 != 3);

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
                         PaladinConvinced = true;
            }
            else
            {
                typeText("You take your dagger out but the impact from the sword was too great dealing 2 points of damage.");
                cout << "your health is: " << p->GetHealth() <<endl;
                p->ReduceHealth(20);
                PaladinConvinced = false;
            }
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
                         PaladinConvinced = true;
            }
            else
            {
                typeText("You see the strike and try to dodge but it lands dealing 2 points of damage.");
                cout << "your health is: " << p->GetHealth() <<endl;
                p->ReduceHealth(20);
                PaladinConvinced = false;
            }
            break;
        }
        case 3:
        {
            typeText("Is that so? well then let me give you a riddle. \n"
                     "The old elf rests both hands upon the pommel of his sword. His eyes, though clouded with age, remain sharp. \n he then speaks softly but with composure."
                     "\n\nI am born when darkness draws near, \n Yet I perish when the dawn is clear. \n I have no voice, yet I guide the lost, \n And those who follow me must count the cost. \n I can be held, but never owned, \n I can be shared, but never grown. \n What am I?");

            int RiddleAns;
            cout << endl
                 << "1. A gem." << endl
                 << "2. A candle " << endl
                 << "3. Sand" <<endl;
            typeText("Make your pick....\n");
            cin >> RiddleAns;
            if (RiddleAns != 2)
            {
                typeText("Wrong Answer. \n"
                         "The Paladin strikes dealing 2 points of damage");
                p->ReduceHealth(2);
                cout << "your health is: " << p->GetHealth() <<endl;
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
        if (PaladinConvinced == true)
        {
            typeText("Well... You have certainly proved yourself. My sword is yours. \n"
            "The ghost of the paladin shines bright blue and with an almost blinding flash it fades away. \n"
            "The Runes on the treasure chests disappear and the sword is now yours. Congratulations. \n");
        }
        else
        {
            typeText("You fail to convince the paladin.\n"
            "He teleports you outside of the dungeon\n");

            if (pickedUpMarble == true)
            {
                typeText("Atleast you did not come up empty handed... \n"
                "You take put the marble... \n It may not be a legendary sword but it is a little less than a fortune \n");
            }    
        }
    }
};
