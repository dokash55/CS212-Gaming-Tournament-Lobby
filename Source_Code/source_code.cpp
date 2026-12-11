#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;
const int MAX_PLAYERS = 50;
const int MAX_TEAMS = 4;
const int NAME_LEN = 30;
const int RECENT_SHOWN = 5;
const char* TEAM_NAMES[MAX_TEAMS] = {"Red", "Blue", "Green", "Yellow"};
void copyName(char to[], const char from[]) {
    int i = 0;
    while (from[i] != '\0' && i < NAME_LEN - 1) {
        to[i] = from[i];
        i++;
    }
    to[i] = '\0';
}
int textLength(const char text[]) {
    int n = 0;
    while (text[n] != '\0') n++;
    return n;
}
int numberLength(int n) {
    int len = 1;
    while (n >= 10) {
        n = n / 10;
        len++;
    }
    return len;
}
void printText(const char text[], int width) {
    cout << text << " ";
    for (int i = textLength(text) + 1; i < width; i++) cout << " ";
}
void printNumber(int n, int width) {
    cout << n;
    for (int i = numberLength(n); i < width; i++) cout << " ";
}
bool inputEnded = false;
void clearLine() { cin.clear(); cin.ignore(10000, '\n'); }
int readInt(const char* prompt) {
    if (inputEnded) return 0;
    while (true) {
        cout << prompt;
        int value;
        if (cin >> value) {
            int next = cin.peek();
            if (next == '\n' || cin.eof()) {
                cin.ignore(10000, '\n');
                return value;
            }
        }
        if (cin.eof()) {
            cout << "\nInput ended.\n";
            inputEnded = true;
            return 0;
        }
        clearLine();
        cout << "Invalid input. Please enter a whole number.\n";
    }
}
int readIntInRange(const char* prompt, int low, int high) {
    while (true) {
        int value = readInt(prompt);
        if (inputEnded) return 0;
        if (value >= low && value <= high) return value;
        cout << "Value must be between " << low << " and " << high << ".\n";
    }
}
void readName(const char* prompt, char out[], int maxLen) {
    out[0] = '\0';
    if (inputEnded) return;
    while (true) {
        cout << prompt;
        cin.getline(out, maxLen);
        if (cin.eof() && out[0] == '\0') {
            cout << "\nInput ended.\n";
            inputEnded = true;
            return;
        }
        if (cin.fail()) {
            clearLine();
            cout << "Name is too long (max " << maxLen - 1 << " characters).\n";
            continue;
        }
        if (out[0] == '\0') {
            cout << "Name cannot be empty.\n";
            continue;
        }
        return;
    }
}
class Player {
public:
    int id;
    char name[NAME_LEN];
    int wins;
    int losses;
    int team;
    bool inQueue;
    Player() {
        id = 0; wins = 0; losses = 0;
        name[0] = '\0'; team = -1; inQueue = false;
    }
};
template <typename T>
class StackNode {
public:
    T data;
    StackNode<T>* next;
    StackNode(T d, StackNode<T>* nextNode) { data = d; next = nextNode; }
};
template <typename T>
class LinkedStack {
    StackNode<T>* topNode;
    int count;
public:
    LinkedStack() { topNode = nullptr; count = 0; }
    ~LinkedStack() { while (!isEmpty()) pop(); }
    void push(T value) {
        topNode = new StackNode<T>(value, topNode);
        count++;
    }
    void pop() {
        if (topNode == nullptr) return;
        StackNode<T>* deleteNode = topNode;
        topNode = topNode->next;
        delete deleteNode;
        count--;
    }
    T& peek() { return topNode->data; }
    bool isEmpty() { return topNode == nullptr; }
    int size() { return count; }
    int copyTo(T out[], int maxSize) {
        int n = 0;
        StackNode<T>* cur = topNode;
        while (cur != nullptr && n < maxSize) {
            out[n] = cur->data;
            n++;
            cur = cur->next;
        }
        return n;
    }
};
template <typename T>
class QueueNode {
public:
    T data;
    QueueNode<T>* next;
    QueueNode(T d) { data = d; next = nullptr; }
};
template <typename T>
class LinkedQueue {
    QueueNode<T>* head;
    QueueNode<T>* tail;
    int count;
public:
    LinkedQueue() { head = nullptr; tail = nullptr; count = 0; }
    ~LinkedQueue() { while (!isEmpty()) dequeue(); }
    void enqueue(T value) {
        QueueNode<T>* node = new QueueNode<T>(value);
        if (tail != nullptr) tail->next = node;
        else                 head = node;
        tail = node;
        count++;
    }
    void enqueueFront(T value) {
        QueueNode<T>* node = new QueueNode<T>(value);
        node->next = head;
        head = node;
        if (tail == nullptr) tail = node;
        count++;
    }
    void dequeue() {
        if (head == nullptr) return;
        QueueNode<T>* deleteNode = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete deleteNode;
        count--;
    }
    T& front() { return head->data; }
    T& rear() { return tail->data; }
    bool isEmpty() { return head == nullptr; }
    int size() { return count; }
    bool removeValue(T value) {
        QueueNode<T>* prev = nullptr;
        QueueNode<T>* cur = head;
        while (cur != nullptr) {
            if (cur->data == value) {
                if (prev != nullptr) prev->next = cur->next;
                else                 head = cur->next;
                if (cur == tail) tail = prev;
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }
    int copyTo(T out[], int maxSize) {
        int n = 0;
        QueueNode<T>* cur = head;
        while (cur != nullptr && n < maxSize) {
            out[n] = cur->data;
            n++;
            cur = cur->next;
        }
        return n;
    }
};
class TeamNode {
public:
    int playerId;
    TeamNode* next;
    TeamNode(int id, TeamNode* nextNode) { playerId = id; next = nextNode; }
};
class TeamMembers {
    TeamNode* head;
    int count;
public:
    TeamMembers() { head = nullptr; count = 0; }
    ~TeamMembers() {
        while (head != nullptr) {
            TeamNode* deleteNode = head;
            head = head->next;
            delete deleteNode;
        }
    }
    void insert(int id) {
        head = new TeamNode(id, head);
        count++;
    }
    bool remove(int id) {
        TeamNode* prev = nullptr;
        TeamNode* cur = head;
        while (cur != nullptr) {
            if (cur->playerId == id) {
                if (prev != nullptr) prev->next = cur->next;
                else                 head = cur->next;
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }
    bool search(int id) {
        TeamNode* cur = head;
        while (cur != nullptr) {
            if (cur->playerId == id) return true;
            cur = cur->next;
        }
        return false;
    }
    int getMembers(int memberIds[], int maxSize) {
        int n = 0;
        TeamNode* cur = head;
        while (cur != nullptr && n < maxSize) {
            memberIds[n] = cur->playerId;
            n++;
            cur = cur->next;
        }
        return n;
    }
    bool isEmpty() { return head == nullptr; }
    int size() { return count; }
};
class PlayerNode {
public:
    Player data;
    PlayerNode* left;
    PlayerNode* right;
    PlayerNode(int id, const char* name) {
        left = nullptr; right = nullptr;
        data.id = id;
        copyName(data.name, name);
    }
};
class PlayerBST {
    PlayerNode* root;
    int count;
    void destroy(PlayerNode* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
    PlayerNode* removeNode(PlayerNode* node, int id, bool& removed) {
        if (node == nullptr) return nullptr;
        if (id < node->data.id) {
            node->left = removeNode(node->left, id, removed);
        } else if (id > node->data.id) {
            node->right = removeNode(node->right, id, removed);
        } else {
            removed = true;
            if (node->left == nullptr) {
                PlayerNode* rightChild = node->right;
                delete node;
                return rightChild;
            }
            if (node->right == nullptr) {
                PlayerNode* leftChild = node->left;
                delete node;
                return leftChild;
            }
            PlayerNode* successor = node->right;
            while (successor->left != nullptr) successor = successor->left;
            int succId = successor->data.id;
            node->data = successor->data;
            bool successorRemoved = false;
            node->right = removeNode(node->right, succId, successorRemoved);
        }
        return node;
    }
    int heightOf(PlayerNode* node) {
        if (node == nullptr) return 0;
        int l = heightOf(node->left);
        int r = heightOf(node->right);
        if (l > r) return 1 + l;
        return 1 + r;
    }
    void collectIn(PlayerNode* node, PlayerNode* nodeArray[], int& index, int maxSize) {
        if (node == nullptr) return;
        collectIn(node->left, nodeArray, index, maxSize);
        if (index < maxSize) { nodeArray[index] = node; index++; }
        collectIn(node->right, nodeArray, index, maxSize);
    }
    void collectPre(PlayerNode* node, PlayerNode* nodeArray[], int& index, int maxSize) {
        if (node == nullptr) return;
        if (index < maxSize) { nodeArray[index] = node; index++; }
        collectPre(node->left, nodeArray, index, maxSize);
        collectPre(node->right, nodeArray, index, maxSize);
    }
    void collectPost(PlayerNode* node, PlayerNode* nodeArray[], int& index, int maxSize) {
        if (node == nullptr) return;
        collectPost(node->left, nodeArray, index, maxSize);
        collectPost(node->right, nodeArray, index, maxSize);
        if (index < maxSize) { nodeArray[index] = node; index++; }
    }
public:
    PlayerBST() { root = nullptr; count = 0; }
    ~PlayerBST() { destroy(root); }
    bool insert(int id, const char* name) {
        PlayerNode* parent = nullptr;
        PlayerNode* cur = root;
        while (cur != nullptr) {
            if (id == cur->data.id) return false;
            parent = cur;
            if (id < cur->data.id) cur = cur->left;
            else                   cur = cur->right;
        }
        PlayerNode* node = new PlayerNode(id, name);
        if (parent == nullptr)         root = node;
        else if (id < parent->data.id) parent->left = node;
        else                           parent->right = node;
        count++;
        return true;
    }
    PlayerNode* search(int id) {
        PlayerNode* cur = root;
        while (cur != nullptr) {
            if (id == cur->data.id) return cur;
            if (id < cur->data.id) cur = cur->left;
            else                   cur = cur->right;
        }
        return nullptr;
    }
    bool remove(int id) {
        bool removed = false;
        root = removeNode(root, id, removed);
        if (removed) count--;
        return removed;
    }
    int inorder(PlayerNode* nodeArray[], int maxSize) {
        int index = 0;
        collectIn(root, nodeArray, index, maxSize);
        return index;
    }
    int preorder(PlayerNode* nodeArray[], int maxSize) {
        int index = 0;
        collectPre(root, nodeArray, index, maxSize);
        return index;
    }
    int postorder(PlayerNode* nodeArray[], int maxSize) {
        int index = 0;
        collectPost(root, nodeArray, index, maxSize);
        return index;
    }
    bool isEmpty() { return root == nullptr; }
    int size() { return count; }
    int height() { return heightOf(root); }
};
class MatchResult {
public:
    int winnerId;
    char winnerName[NAME_LEN];
    int loserId;
    char loserName[NAME_LEN];
    MatchResult() {
        winnerId = 0; loserId = 0;
        winnerName[0] = '\0'; loserName[0] = '\0';
    }
    MatchResult(int wid, const char* wname, int lid, const char* lname) {
        winnerId = wid; loserId = lid;
        copyName(winnerName, wname); copyName(loserName, lname);
    }
};
void printHeader() {
    printText("ID", 7);
    printText("Name", 20);
    printText("Wins", 6);
    printText("Losses", 8);
    printText("Team", 9);
    cout << "In queue\n";
    cout << "-------------------------------------------------------------\n";
}
void printRow(Player& player) {
    printNumber(player.id, 7);
    printText(player.name, 20);
    printNumber(player.wins, 6);
    printNumber(player.losses, 8);
    if (player.team == -1) printText("-", 9);
    else              printText(TEAM_NAMES[player.team], 9);
    if (player.inQueue) cout << "yes\n";
    else           cout << "no\n";
}
class TournamentLobby {
    PlayerBST players;
    LinkedQueue<int> waiting;
    LinkedStack<MatchResult> results;
    TeamMembers teams[MAX_TEAMS];
public:
    void registerPlayer(int id, const char* name) {
        if (players.size() >= MAX_PLAYERS) {
            cout << "Cannot register: the lobby is full (" << MAX_PLAYERS << " players).\n";
            return;
        }
        if (!players.insert(id, name)) {
            cout << "Cannot register: ID " << id << " already exists.\n";
            return;
        }
        cout << "Player registered: " << name << " (ID " << id << ").\n";
    }
    void deletePlayer(int id) {
        PlayerNode* node = players.search(id);
        if (node == nullptr) {
            cout << "Player with ID " << id << " does not exist.\n";
            return;
        }
        char name[NAME_LEN];
        copyName(name, node->data.name);
        bool wasInQueue = node->data.inQueue;
        int team = node->data.team;
        if (wasInQueue) waiting.removeValue(id);
        if (team != -1) teams[team].remove(id);
        players.remove(id);
        cout << "Player " << name << " (ID " << id << ") deleted. Removed from: BST";
        if (wasInQueue) cout << ", waiting queue";
        if (team != -1) cout << ", team " << TEAM_NAMES[team];
        cout << ".\n";
    }
    void searchPlayer(int id) {
        PlayerNode* node = players.search(id);
        if (node == nullptr) {
            cout << "Player with ID " << id << " was not found.\n";
            return;
        }
        cout << "Player found:\n";
        printHeader();
        printRow(node->data);
    }
    void updateName(int id, const char* newName) {
        PlayerNode* node = players.search(id);
        if (node == nullptr) {
            cout << "Player with ID " << id << " does not exist.\n";
            return;
        }
        copyName(node->data.name, newName);
        cout << "Name updated. The player is now: " << node->data.name << ".\n";
    }
    void displayPlayers(int order) {
        PlayerNode* playerList[MAX_PLAYERS];
        int n = 0;
        const char* title = "";
        if (order == 1) {
            n = players.inorder(playerList, MAX_PLAYERS);
            title = "inorder (sorted by ID)";
        } else if (order == 2) {
            n = players.preorder(playerList, MAX_PLAYERS);
            title = "preorder";
        } else {
            n = players.postorder(playerList, MAX_PLAYERS);
            title = "postorder";
        }
        if (n == 0) {
            cout << "No players are registered yet.\n";
            return;
        }
        cout << "Players, " << title << " (" << n << " total):\n";
        printHeader();
        for (int i = 0; i < n; i++) printRow(playerList[i]->data);
    }
    void joinQueue(int id) {
        PlayerNode* node = players.search(id);
        if (node == nullptr) {
            cout << "Player with ID " << id << " is not registered.\n";
            return;
        }
        if (node->data.inQueue) {
            cout << node->data.name << " is already in the waiting queue.\n";
            return;
        }
        waiting.enqueue(id);
        node->data.inQueue = true;
        cout << node->data.name << " joined the queue (position " << waiting.size() << ").\n";
    }
    void leaveQueue(int id) {
        PlayerNode* node = players.search(id);
        if (node == nullptr) {
            cout << "Player with ID " << id << " is not registered.\n";
            return;
        }
        if (!node->data.inQueue) {
            cout << node->data.name << " is not in the waiting queue.\n";
            return;
        }
        waiting.removeValue(id);
        node->data.inQueue = false;
        cout << node->data.name << " left the waiting queue.\n";
    }
    void showQueue() {
        if (waiting.isEmpty()) {
            cout << "The waiting queue is empty.\n";
            return;
        }
        int ids[MAX_PLAYERS];
        int n = waiting.copyTo(ids, MAX_PLAYERS);
        cout << "Waiting queue (" << n << " player" << (n == 1 ? "" : "s") << "):\n";
        for (int i = 0; i < n; i++) {
            PlayerNode* node = players.search(ids[i]);
            cout << "  " << i + 1 << ". ";
            if (node != nullptr) cout << node->data.name;
            else                 cout << "?";
            cout << " (ID " << ids[i] << ")";
            if (ids[i] == waiting.front()) cout << "  <- front";
            if (ids[i] == waiting.rear())  cout << "  <- rear";
            cout << "\n";
        }
    }
    void playNextMatch() {
        if (waiting.size() < 2) {
            cout << "Cannot start a match: at least 2 players must be waiting (now "
                 << waiting.size() << ").\n";
            return;
        }
        int a = waiting.front();
        waiting.dequeue();
        int b = waiting.front();
        waiting.dequeue();
        PlayerNode* firstPlayer = players.search(a);
        PlayerNode* secondPlayer = players.search(b);
        if (firstPlayer == nullptr || secondPlayer == nullptr) {
            cout << "Internal error: a queued player is missing.\n";
            return;
        }
        firstPlayer->data.inQueue = false;
        secondPlayer->data.inQueue = false;
        cout << "Match: " << firstPlayer->data.name << " vs " << secondPlayer->data.name << "\n";
        cout << "  1) " << firstPlayer->data.name << " wins\n";
        cout << "  2) " << secondPlayer->data.name << " wins\n";
        int choice = readIntInRange("Who won (1 or 2)? ", 1, 2);
        if (choice == 0) {
            waiting.enqueueFront(b);
            waiting.enqueueFront(a);
            firstPlayer->data.inQueue = true;
            secondPlayer->data.inQueue = true;
            return;
        }
        PlayerNode* winner = secondPlayer;
        PlayerNode* loser = firstPlayer;
        if (choice == 1) {
            winner = firstPlayer;
            loser = secondPlayer;
        }
        winner->data.wins++;
        loser->data.losses++;
        results.push(MatchResult(winner->data.id, winner->data.name,
                                 loser->data.id, loser->data.name));
        cout << "Result recorded: " << winner->data.name << " beat " << loser->data.name << ".\n";
    }
    void showResults() {
        if (results.isEmpty()) {
            cout << "No match results yet.\n";
            return;
        }
        MatchResult latest = results.peek();
        cout << "Latest result (peek): " << latest.winnerName << " beat "
             << latest.loserName << "\n";
        MatchResult recentResults[RECENT_SHOWN];
        int n = results.copyTo(recentResults, RECENT_SHOWN);
        cout << "Recent results, newest first (showing " << n << " of "
             << results.size() << "):\n";
        for (int i = 0; i < n; i++)
            cout << "  " << i + 1 << ". " << recentResults[i].winnerName << " beat "
                 << recentResults[i].loserName << "\n";
    }
    void undoLastResult() {
        if (results.isEmpty()) {
            cout << "No results to undo.\n";
            return;
        }
        MatchResult last = results.peek();
        results.pop();
        PlayerNode* winner = players.search(last.winnerId);
        PlayerNode* loser = players.search(last.loserId);
        if (winner != nullptr && winner->data.wins > 0)
            winner->data.wins--;
        if (loser != nullptr && loser->data.losses > 0)
            loser->data.losses--;
        cout << "Undo: removed the last result (" << last.winnerName << " beat "
             << last.loserName << ") and restored the win/loss counts.\n";
    }
    void addToTeam(int id, int teamNo) {
        PlayerNode* node = players.search(id);
        if (node == nullptr) {
            cout << "Player with ID " << id << " is not registered.\n";
            return;
        }
        if (node->data.team != -1) {
            cout << node->data.name << " is already in team " << TEAM_NAMES[node->data.team]
                 << ". Remove the player from it first.\n";
            return;
        }
        int t = teamNo - 1;
        teams[t].insert(id);
        node->data.team = t;
        cout << node->data.name << " joined team " << TEAM_NAMES[t] << ".\n";
    }
    void removeFromTeam(int id) {
        PlayerNode* node = players.search(id);
        if (node == nullptr) {
            cout << "Player with ID " << id << " is not registered.\n";
            return;
        }
        if (node->data.team == -1) {
            cout << node->data.name << " is not in any team.\n";
            return;
        }
        int t = node->data.team;
        teams[t].remove(id);
        node->data.team = -1;
        cout << node->data.name << " was removed from team " << TEAM_NAMES[t] << ".\n";
    }
    void movePlayer(int id, int teamNo) {
        PlayerNode* node = players.search(id);
        if (node == nullptr) {
            cout << "Player with ID " << id << " is not registered.\n";
            return;
        }
        if (node->data.team == -1) {
            cout << node->data.name << " is not in any team. Use option 12 to add the player first.\n";
            return;
        }
        int oldTeam = node->data.team;
        int newTeam = teamNo - 1;
        if (oldTeam == newTeam) {
            cout << node->data.name << " is already in team " << TEAM_NAMES[newTeam] << ".\n";
            return;
        }
        teams[oldTeam].remove(id);
        teams[newTeam].insert(id);
        node->data.team = newTeam;
        cout << node->data.name << " moved from team " << TEAM_NAMES[oldTeam]
             << " to team " << TEAM_NAMES[newTeam] << ".\n";
    }
    void searchInTeam(int teamNo, int id) {
        int t = teamNo - 1;
        if (teams[t].search(id)) {
            PlayerNode* node = players.search(id);
            if (node != nullptr) cout << node->data.name;
            else                 cout << "Player";
            cout << " (ID " << id << ") IS in team " << TEAM_NAMES[t] << ".\n";
        } else {
            cout << "ID " << id << " is NOT in team " << TEAM_NAMES[t] << ".\n";
        }
    }
    void showTeam(int teamNo) {
        int t = teamNo - 1;
        if (teams[t].isEmpty()) {
            cout << "Team " << TEAM_NAMES[t] << " is empty.\n";
            return;
        }
        int ids[MAX_PLAYERS];
        int n = teams[t].getMembers(ids, MAX_PLAYERS);
        cout << "Team " << TEAM_NAMES[t] << " members (" << n << " member"
             << (n == 1 ? "" : "s") << "):";
        for (int i = 0; i < n; i++) {
            PlayerNode* node = players.search(ids[i]);
            if (node != nullptr) cout << " " << node->data.name;
            else                 cout << " ?";
        }
        cout << "\n";
    }
    void showLeaderboard() {
        PlayerNode* playerList[MAX_PLAYERS];
        int n = players.inorder(playerList, MAX_PLAYERS);
        if (n == 0) {
            cout << "No players are registered yet.\n";
            return;
        }
        for (int i = 1; i < n; i++) {
            PlayerNode* key = playerList[i];
            int j = i - 1;
            while (j >= 0 && playerList[j]->data.wins < key->data.wins) {
                playerList[j + 1] = playerList[j];
                j--;
            }
            playerList[j + 1] = key;
        }
        cout << "Leaderboard (sorted by wins):\n";
        printText("Rank", 6);
        printText("ID", 7);
        printText("Name", 20);
        printText("Wins", 6);
        cout << "Losses\n";
        cout << "-------------------------------------------------\n";
        for (int i = 0; i < n; i++) {
            printNumber(i + 1, 6);
            printNumber(playerList[i]->data.id, 7);
            printText(playerList[i]->data.name, 20);
            printNumber(playerList[i]->data.wins, 6);
            cout << playerList[i]->data.losses << "\n";
        }
    }
    void showStatus() {
        cout << "----- Lobby status -----\n";
        cout << "Registered players : " << players.size() << " / " << MAX_PLAYERS;
        if (players.isEmpty()) cout << " (empty)";
        else                   cout << " (BST height " << players.height() << ")";
        cout << "\n";
        cout << "Waiting queue      : " << waiting.size();
        if (waiting.isEmpty()) cout << " (empty)";
        cout << "\n";
        cout << "Results stack      : " << results.size();
        if (results.isEmpty()) cout << " (empty)";
        cout << "\n";
        for (int t = 0; t < MAX_TEAMS; t++) {
            cout << "Team ";
            printText(TEAM_NAMES[t], 7);
            cout << ": " << teams[t].size() << "\n";
        }
    }
};
void printMenu() {
    cout << "\n========= Gaming Tournament Lobby =========\n";
    cout << " 1. Register player\n";
    cout << " 2. Delete player\n";
    cout << " 3. Search player by ID\n";
    cout << " 4. Update player name\n";
    cout << " 5. Display all players\n";
    cout << " 6. Join waiting queue\n";
    cout << " 7. Leave waiting queue\n";
    cout << " 8. Show waiting queue\n";
    cout << " 9. Play next match\n";
    cout << "10. Show recent results\n";
    cout << "11. Undo last result\n";
    cout << "12. Add player to a team\n";
    cout << "13. Remove player from a team\n";
    cout << "14. Search player in a team\n";
    cout << "15. Show team members\n";
    cout << "16. Leaderboard\n";
    cout << "17. Show lobby status\n";
    cout << "18. Move player to another team\n";
    cout << " 0. Exit\n";
    cout << "===========================================\n";
}
int askId() { return readIntInRange("Player ID (1-99999): ", 1, 99999); }
int askTeam() {
    int team = readIntInRange("Team (1=Red 2=Blue 3=Green 4=Yellow): ", 1, MAX_TEAMS);
    return team == 0 ? 1 : team;
}
int main() {
    TournamentLobby lobby;
    int choice;
    do {
        printMenu();
        choice = readIntInRange("Your choice: ", 0, 18);
        if (inputEnded) break;
        cout << "\n";
        switch (choice) {
        case 1: {
            int id = askId();
            char name[NAME_LEN];
            readName("Player name: ", name, NAME_LEN);
            if (inputEnded) break;
            lobby.registerPlayer(id, name);
            break;
        }
        case 2: {
            int id = askId();
            if (inputEnded) break;
            lobby.deletePlayer(id);
            break;
        }
        case 3: {
            int id = askId();
            if (inputEnded) break;
            lobby.searchPlayer(id);
            break;
        }
        case 4: {
            int id = askId();
            char name[NAME_LEN];
            readName("New name: ", name, NAME_LEN);
            if (inputEnded) break;
            lobby.updateName(id, name);
            break;
        }
        case 5: {
            int order = readIntInRange("Order (1=inorder 2=preorder 3=postorder): ", 1, 3);
            if (inputEnded) break;
            lobby.displayPlayers(order);
            break;
        }
        case 6: {
            int id = askId();
            if (inputEnded) break;
            lobby.joinQueue(id);
            break;
        }
        case 7: {
            int id = askId();
            if (inputEnded) break;
            lobby.leaveQueue(id);
            break;
        }
        case 8:
            lobby.showQueue();
            break;
        case 9:
            lobby.playNextMatch();
            break;
        case 10:
            lobby.showResults();
            break;
        case 11:
            lobby.undoLastResult();
            break;
        case 12: {
            int id = askId();
            int team = askTeam();
            if (inputEnded) break;
            lobby.addToTeam(id, team);
            break;
        }
        case 13: {
            int id = askId();
            if (inputEnded) break;
            lobby.removeFromTeam(id);
            break;
        }
        case 14: {
            int team = askTeam();
            if (inputEnded) break;
            int id = askId();
            if (inputEnded) break;
            lobby.searchInTeam(team, id);
            break;
        }
        case 15: {
            int team = askTeam();
            if (inputEnded) break;
            lobby.showTeam(team);
            break;
        }
        case 16:
            lobby.showLeaderboard();
            break;
        case 17:
            lobby.showStatus();
            break;
        case 18: {
            int id = askId();
            int team = askTeam();
            if (inputEnded) break;
            lobby.movePlayer(id, team);
            break;
        }
        case 0:
            cout << "Goodbye!\n";
            break;
        }
    } while (choice != 0 && !inputEnded);
    return 0;
}
