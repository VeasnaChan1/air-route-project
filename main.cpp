#include"graph.hpp"
using namespace std;
int main() {
    Graph g;
    // Predefined airline routes (Cambodia)
    g.addEdge("Phnom Penh", "Battambang", 291, false);
    g.addEdge("Battambang", "Kampong Cham", 200, false);
    g.addEdge("Phnom Penh", "Siem Reap", 314, false);
    g.addEdge("Siem Reap", "Battambang", 170, false);
    g.addEdge("Phnom Penh", "Sihanoukville", 230, true);
    g.addEdge("Sihanoukville", "Phnom Penh", 250, true);
    int choice;
    do {
        cout << "\n===== Airline Route System =====\n";
        cout << "1. Show adjacency list\n";
        cout << "2. Find shortest route\n";
        cout << "3. Show all possible routes\n";
        cout << "4. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {

        case 1:
            g.showAdjacencyList();
            break;

        case 2: {
            string start, end;
            cout << "\nEnter starting province: ";
            getline(cin, start);
            cout << "Enter destination province: ";
            getline(cin, end);

            if (!g.hasNode(start) || !g.hasNode(end)) {
                cout << "Invalid province name.\n";
            } else {
                g.shortestPath(start, end);
            }
            break;
        }

        case 3: {
            string start, end;
            cout << "\nEnter starting province: ";
            getline(cin, start);
            cout << "Enter destination province: ";
            getline(cin, end);

            if (!g.hasNode(start) || !g.hasNode(end)) {
                cout << "Invalid province name.\n";
            } else {
                g.showAllPaths(start, end);
            }
            break;
        }

        case 4:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid option.\n";
        }

    } while (choice != 4);

    return 0;
}
