#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <stdexcept>

using namespace std;

struct RouteResult {
    int minCost;
    vector<vector<int>> bestRoutes;
};

class RouteOptimizer {
private:
    vector<string> cities;
    vector<vector<int>> adjMatrix;

    void printMatrixRow(const string& label, const vector<string>& cells) const {
        size_t labelWidth = 0;
        for (const auto& city : cities)
            labelWidth = max(labelWidth, city.length() + 2);

        string border = "+" + string(labelWidth, '-') + "+";
        for (const auto& city : cities)
            border += string(city.length() + 2, '-') + "+";

        if (label.empty()) cout << border << "\n";

        cout << "| " << left << setw(static_cast<int>(labelWidth - 1)) << label << "|";
        for (size_t i = 0; i < cells.size(); ++i)
            cout << " " << setw(static_cast<int>(cities[i].length() + 1)) << cells[i] << "|";
        cout << "\n";

        if (label.empty() || label == cities.back()) cout << border << "\n";
    }

public:
    RouteOptimizer(const vector<string>& cityList, const vector<vector<int>>& matrix)
        : cities(cityList), adjMatrix(matrix) {
    }

    void displayAdjacencyMatrix() const {
        cout << "\n=== ADJACENCY MATRIX ===\n";
        printMatrixRow("", cities);
        for (size_t r = 0; r < cities.size(); ++r) {
            vector<string> rowCells;
            rowCells.reserve(cities.size());
            for (int weight : adjMatrix[r])
                rowCells.push_back(to_string(weight));
            printMatrixRow(cities[r], rowCells);
        }
    }

    void displayAdjacencyList() const {
        cout << "\n=== ADJACENCY LIST ===\n";
        for (size_t i = 0; i < cities.size(); ++i) {
            cout << cities[i] << " -> ";
            for (size_t j = 0; j < cities.size(); ++j) {
                if (i != j) {
                    cout << "[" << cities[j] << ": " << adjMatrix[i][j] << "] ";
                }
            }
            cout << "\n";
        }
    }

    RouteResult findOptimalRoundTrips(int startCityIdx) const {
        vector<int> stops;
        for (int i = 0; i < static_cast<int>(cities.size()); ++i)
            if (i != startCityIdx) stops.push_back(i);

        RouteResult result{numeric_limits<int>::max(), {}};

        cout << "\n=== ROUND-TRIP VARIATIONS ===\n";
        do {
            int currentCost = 0;
            int prevCity = startCityIdx;
            cout << cities[startCityIdx];

            for (int nextCity : stops) {					// Single pass for cost calc and printing
                int legCost = adjMatrix[prevCity][nextCity];
                currentCost += legCost;
                cout << " -> " << cities[nextCity] << "[" << legCost << "]";
                prevCity = nextCity;
            }

            int returnCost = adjMatrix[prevCity][startCityIdx];
            currentCost += returnCost;
            cout << " -> " << cities[startCityIdx] << "[" << returnCost << "] | Total Cost: " << currentCost << "\n";

            if (currentCost < result.minCost) {
                result.minCost = currentCost;
                result.bestRoutes = {stops};
            } else if (currentCost == result.minCost) {
                result.bestRoutes.push_back(stops);
            }
        } while (next_permutation(stops.begin(), stops.end()));

        return result;
    }

    void printOptimalRoutes(const RouteResult& result, int startCityIdx = 0) const {
        cout << "\n=== LOWEST COST / SHORTEST ROUND TRIP(S) ===\n";
        for (const auto& route : result.bestRoutes) {
            vector<int> costs;
            int prevIdx = startCityIdx;
            cout << cities[startCityIdx];

            for (int cityIdx : route) {
                int legCost = adjMatrix[prevIdx][cityIdx];
                cout << " -> " << cities[cityIdx] << "[" << legCost << "]";
                costs.push_back(legCost);
                prevIdx = cityIdx;
            }

            int returnCost = adjMatrix[prevIdx][startCityIdx];
            costs.push_back(returnCost);
            cout << " -> " << cities[startCityIdx] << "[" << returnCost << "] | ";

            for (size_t i = 0; i < costs.size(); ++i)
                cout << costs[i] << (i + 1 < costs.size() ? "+" : "");
            cout << "=" << result.minCost << "\n";
        }
    }
};

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    vector<string> cities = {"Riverside", "Moreno Valley", "Perris", "Hemet"};
    vector<vector<int>> adjMatrix = {
        { 0, 16, 24, 33}, // Riverside
        {16,  0, 18, 26}, // Moreno Valley
        {24, 18,  0, 30}, // Perris
        {33, 26, 30,  0}  // Hemet
    };

	int startCityIdx = 0; // Default: Riverside
    RouteOptimizer optimizer(cities, adjMatrix);
    int choice = 0;

    while (true) {
        cout << "\n===============================================================\n";
        cout << "   SOLAR MARKETING ROUTE OPTIMIZER (Start at: " << cities[startCityIdx] << ")\n";
        cout << "===============================================================\n";
        cout << "1. Display Adjacency Matrix\n";
        cout << "2. Display Adjacency List\n";
        cout << "3. Display Routes & Optimal Paths\n";
        cout << "4. Change Starting City (Current: " << cities[startCityIdx] << ")\n";
        cout << "5. Exit\n";
        cout << "Select an option (1-5): ";

        if (!(cin >> choice)) {
            clearInputBuffer();
            cout << "Invalid input. Please enter a number between 1 and 5.\n";
            continue;
        }

        switch (choice) {
            case 1:
                optimizer.displayAdjacencyMatrix();
                break;
            case 2:
                optimizer.displayAdjacencyList();
                break;
            case 3: {
                RouteResult result = optimizer.findOptimalRoundTrips(startCityIdx);
                optimizer.printOptimalRoutes(result);
                break;
            }
            case 4: {
                for (size_t i = 0; i < cities.size(); ++i)
                    cout << "   " << i + 1 << ". " << cities[i] << "\n";
                cout << "   Select new starting city (1-" << cities.size() << "): ";
                int cityChoice;
                if (!(cin >> cityChoice) || cityChoice < 1 || cityChoice > static_cast<int>(cities.size())) {
                    clearInputBuffer();
                    cout << "   Invalid selection. Starting city remains " << cities[startCityIdx] << ".\n";
                } else {
                	startCityIdx = cityChoice - 1;
                }
                break;
            }
            case 5:
                cout << "Exiting program. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice. Please select 1-5.\n";
        }
    }
}
