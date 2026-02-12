// Horror Adventure RPG 
// Endings determined by sanity, survival, and discovery

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Player {
    string name;
    int health;
    int sanity;
    bool hasLantern;
    bool hasKey;
    bool readJournal;
};

struct Room {
    string name;
    string description;
    bool visited;
    bool hasItem;
    string itemName;
};

struct Enemy {
    string name;
    int damage;
    int sanityDamage;
};

void createPlayer(Player &player) {
    cout << "What is your name, wanderer? ";
    getline(cin, player.name);

    player.health = 100;
    player.sanity = 100;
    player.hasLantern = false;
    player.hasKey = false;
    player.readJournal = false;

    cout << "\nWelcome, " << player.name << "." << endl;
    cout << "Your mind is clear... for now." << endl;
}

void showStatus(const Player &player) {
    cout << "\n--- STATUS ---" << endl;
    cout << "Health: " << player.health << endl;

    if (player.sanity >= 60)
        cout << "Sanity: " << player.sanity << endl;
    else if (player.sanity >= 30)
        cout << "Sanity: ???" << endl;
    else
        cout << "Sanity: [UNSTABLE]" << endl;

    cout << "Inventory: ";
    if (player.hasLantern) cout << "Lantern ";
    if (player.hasKey) cout << "Rusty Key ";
    if (player.readJournal) cout << "Journal ";
    if (!player.hasLantern && !player.hasKey && !player.readJournal)
        cout << "Empty";
    cout << endl;
}

void readLore(Player &player) {
    cout << "\nYou open the journal. The handwriting is familiar... too familiar." << endl;
    cout << "\"If you are reading this, you already stayed too long.\"" << endl;
    cout << "\"The chapel feeds on certainty. Doubt keeps you alive.\"" << endl;
    cout << "Your head throbs as memories resurface." << endl;

    player.readJournal = true;
    player.sanity -= 5;
}

void hallucination(Player &player) {
    cout << "\nYour name echoes from the walls." << endl;
    if (rand() % 2 == 0)
        cout << "The floor tilts, then steadies." << endl;
    else
        cout << "A hand brushes your shoulder—nothing is there." << endl;

    player.sanity -= 5;
}

void enemyEncounter(Player &player, bool isReal) {
    Enemy enemies[2] = {
        {"Whispering Shade", 15, 10},
        {"Crawling Thing", 25, 5}
    };

    Enemy enemy = enemies[rand() % 2];

    cout << "\nSomething approaches... It resembles a " << enemy.name << "." << endl;
    cout << "1) Fight\n2) Run\n> ";

    int choice;
    cin >> choice;

    if (!isReal) {
        cout << "Your strike meets empty air. It dissolves." << endl;
        cout << "You realize it was never real." << endl;
        player.sanity -= 10;
        return;
    }

    if (choice == 1) {
        cout << "You lash out in desperation." << endl;
        player.health -= enemy.damage;
        player.sanity -= enemy.sanityDamage;
    } else {
        cout << "You flee, heart hammering." << endl;
        player.sanity -= enemy.sanityDamage + 5;
    }
}

void ending(const Player &player) {
    cout << "\n--- FINAL OUTCOME ---\n" << endl;

    if (player.health <= 0) {
        cout << "Your body fails you. The darkness claims what remains." << endl;
    } else if (player.sanity <= 0) {
        cout << "You are still alive—but your mind is gone." << endl;
        cout << "The chapel keeps you, smiling." << endl;
    } else if (player.readJournal && player.sanity >= 60) {
        cout << "Understanding dawns. You retrace your steps and escape." << endl;
        cout << "The nightmare fades, though scars remain." << endl;
    } else if (player.readJournal) {
        cout << "You leave the chapel, unsure what was real." << endl;
        cout << "Some part of you never truly escaped." << endl;
    } else {
        cout << "You stumble into the night, ignorant of the truth." << endl;
        cout << "The horror will find you again." << endl;
    }
}

int main() {
    srand(time(0));

    Player player;
    createPlayer(player);

    Room rooms[4];
    rooms[0] = {"Awakening Room",
                "You wake on a cold floor. A lantern rests beside you.",
                false, true, "Lantern"};
    rooms[1] = {"Hallway",
                "A narrow hallway stretches endlessly. Something lies near the wall.",
                false, true, "Rusty Key"};
    rooms[2] = {"Abandoned Chapel",
                "Broken pews twist unnaturally. A journal sits on the altar.",
                false, true, "Journal"};
    rooms[3] = {"Exit",
                "Moonlight spills through a shattered doorway.",
                false, false, ""};

    int currentRoom = 0;
    bool gameRunning = true;

    cout << "\n--- HORROR ADVENTURE RPG ---" << endl;

    while (gameRunning) {
        Room &room = rooms[currentRoom];

        cout << "\n== " << room.name << " ==" << endl;
        cout << room.description << endl;

        if (!room.visited) {
            player.sanity -= player.hasLantern ? 3 : 10;
            room.visited = true;
        }

        if (player.sanity < 40 && rand() % 100 < 40)
            hallucination(player);

        if (rand() % 100 < 30 && currentRoom > 0 && currentRoom < 3) {
            bool real = !(player.sanity < 35 && rand() % 2 == 0);
            enemyEncounter(player, real);
        }

        if (room.hasItem)
            cout << "You see a " << room.itemName << " here." << endl;

        showStatus(player);

        cout << "\nActions:" << endl;
        if (room.hasItem) cout << "1) Interact with item" << endl;
        if (currentRoom > 0) cout << "2) Go back" << endl;
        if (currentRoom < 3) cout << "3) Move forward" << endl;
        cout << "4) Quit" << endl;
        cout << "> ";

        int choice;
        cin >> choice;

        if (choice == 1 && room.hasItem) {
            if (room.itemName == "Lantern") player.hasLantern = true;
            else if (room.itemName == "Rusty Key") player.hasKey = true;
            else if (room.itemName == "Journal") readLore(player);
            room.hasItem = false;
        } else if (choice == 2 && currentRoom > 0) {
            currentRoom--;
        } else if (choice == 3 && currentRoom < 3) {
            if (currentRoom == 1 && !player.hasKey)
                cout << "A locked door bars your way." << endl;
            else
                currentRoom++;
        } else if (choice == 4) {
            gameRunning = false;
        } else {
            player.health -= 10;
        }

        if (player.health <= 0 || player.sanity <= 0 || currentRoom == 3)
            gameRunning = false;
    }

    ending(player);
    cout << "\nGAME OVER" << endl;
    return 0;
}
s