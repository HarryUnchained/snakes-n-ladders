#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <map>
#include <random>
#include <chrono>
#include <thread>

using namespace std;

class Player {
protected:
    string name;
    int position;

public:
    // Adding 'explicit' prevents accidental conversions from string to Player
    explicit Player(string n) : name(std::move(n)), position(1) {}

    // Adding '= 0' makes this a Pure Virtual Destructor.
    // This makes the class Abstract and prevents 'Player p1("Harry");'
    virtual ~Player() = 0;

    virtual void getReady() = 0; // Pure virtual: Forces Human/AI to handle their start

    // Getters
    string getName() const { return name; }
    int getPosition() const { return position; }

    // Setters
    void setPosition(const int pos) { position = pos; }
};
Player::~Player() = default; // The body for the pure virtual destructor

class Human : public Player {
public:
    // Pass the name provided by the user to the Player constructor
    explicit Human(string n) : Player(std::move(n)) {}

    void getReady() override {
        cout << "\n[" << name << "]'s turn. Press Enter to roll...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
};

class AI : public Player {
public:
    explicit AI(string n) : Player(std::move(n)) {}

    void getReady() override {
        cout << "\n[" << name << " (AI)] is rolling the dice...\n";
        // Pause for 1.5 seconds so the human can see what's happening
        this_thread::sleep_for(chrono::milliseconds(1500));
    }
};

class Game
{
private:
    map<int, int> snakes;
    map<int, int> ladders;
    vector<int> mines;
    vector<Player*> players;
    map<Player*, bool> skippedPlayers; // To track who hit a mine
    // Random number generator
    mt19937 gen;
    uniform_int_distribution<int> dice;

public:
    Game(): gen(random_device{}()), dice(1, 6)
    {
        // Hardcoded Board Setup
        snakes = {{99, 10}, {50, 5}, {67, 2}, {25, 9}};
        ladders = {{2, 14}, {30, 50}, {65, 86}};
        mines = {24, 85, 48, 77};
    }

    void addPlayer(Player* p) {
        players.push_back(p);
        skippedPlayers[p] = false;
    }

    string checkSquare(Player* p)
    {
        int pos = p->getPosition();

        // Check Snakes (the count function returns 1 if the value is present in the map otherwise a 0)
        if (snakes.count(pos) == 1)
        {
            int oldPos = pos;
            p->setPosition(snakes[pos]);
            return "🐍 SNAKE BITite! " + p->getName() + " falls from " + to_string(oldPos) + " to " + to_string(p->getPosition());
        }
        // Check Ladders
        if (ladders.count(pos) == 1) {
            int oldPos = pos;
            p->setPosition(ladders[pos]);
            return "🪜 Climbed LADDER! " + p->getName() + " climbs from " + to_string(oldPos) + " to " + to_string(p->getPosition());
        }
        // Check Mines

        for (const int m : mines) {
            if (pos == m) {
                    skippedPlayers[p] = true;
                    return "💣 BOOM Hit Mine! " + p->getName() + " Next turn skipped.";
                }
        }
        return "";
    }

    void drawBoard() {
        cout << "Player 1 -> 😄\n";
        cout << "Player 2 -> 😊\n";
            cout << "----------------------- SNAKES & LADDERS -----------------------\n";
            for (int i = 9; i >= 0; i--) {
                for (int j = 0; j < 10; j++) {
                    int currentSquare;
                    if (i % 2 == 1) currentSquare = (i * 10) + (10 - j);
                    else currentSquare = (i * 10) + (j + 1);

                    string symbols;
                    if (players[0]->getPosition() == currentSquare) symbols += "😄";
                    if (players.size() > 1 && players[1]->getPosition() == currentSquare) symbols += "😊";

                    string content;
                    if (!symbols.empty()) content = symbols;
                    else if (snakes.count(currentSquare)) content = "🐍" + to_string(snakes[currentSquare]);
                    else if (ladders.count(currentSquare)) content = "🪜" + to_string(ladders[currentSquare]);
                    else {
                        bool isMine = false;
                        for(const int m : mines) if(m == currentSquare) isMine = true;
                        content = isMine ? "💣" : to_string(currentSquare);
                    }

                    // Force every box to be at least 4 characters wide for perfect alignment
                    cout << "[" << content << "]";
                    if (content.length() < 2) cout << "  "; // Padding for single digits/symbols
                    else if (content.length() < 4) cout << " "; // Padding for double digits

                    cout << "\t";
                }
                cout << "\n\n";
            }
            cout << "----------------------------------------------------------------\n";
        }

        void start()
        {
            bool gameOver = false;
            string lastAction = "Game Started! Good luck.";

            while (!gameOver) {
                for (Player* p : players) {
                    drawBoard();
                    cout << "Last Action: " << lastAction << endl;

                    if (skippedPlayers[p]) {
                        // Reset lastAction so the "Hit a mine" message shows up here
                        cout << "\n>>> " << p->getName() << " is stuck in a mine and skips this turn!" << endl;
                        skippedPlayers[p] = false;
                        cout << "Press Enter to continue...";
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        lastAction = p->getName() + " skipped their turn.";
                        continue;
                    }

                    // This will wait for Enter if Human, or auto-delay if AI
                    p->getReady();

                    int roll = dice(gen);
                    int oldPos = p->getPosition();
                    p->setPosition(oldPos + roll);

                    // 1. Create the basic move message
                    string moveMsg = p->getName() + " rolled a " + to_string(roll) + " and moved to " + to_string(p->getPosition());

                    // 2. Check for special squares and get the message
                    string effectMsg = checkSquare(p);

                    // 3. Combine them for the next refresh
                    moveMsg += (effectMsg.empty() ? "" : " | " + effectMsg);

                    lastAction = moveMsg;

                    if (p->getPosition() >= 100) {
                        drawBoard();
                        cout << "\n*** " << p->getName() << " REACHED THE END AND WINS! ***" << endl;
                        gameOver = true;
                        break;
                    }
                }
            }
        }
};

int main()
{
    Game game;

    string p1_name;
    int choice;

    cout << "Welcome to Snakes & Ladders!\n";
    cout << "1. Play against AI\n";
    cout << "2. Play against a Friend\n";
    cout << "Enter choice: ";
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer

    cout << "Player 1 Enter Name: ";
    getline(cin, p1_name);
    Human p1(p1_name);
    game.addPlayer(&p1);

    // Use a pointer so we can decide the type at runtime
    Player* p2 = nullptr;

    if (choice == 2)
    {
        cout << "Player 2 Enter Name: ";
        string p2_name;
        getline(cin, p2_name);
        p2 = new Human(p2_name); // Create on memory so it lives until we delete it
    } else
    {
        p2 = new AI("Hurraira Bhatti"); // Create on the memory
    }

    game.addPlayer(p2);

    game.start();

    // Clean up the heap memory we allocated
    delete p2;

    return 0;
}