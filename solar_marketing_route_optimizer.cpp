#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <iomanip>

using namespace std;

struct RouteResult {
    int minCost;
    vector<vector<int>> bestRoutes;
};

class RouteOptimizer {
private:
    vector<string> cities;
    vector<vector<int>> adjMatrix;

// Helper function to print adjacency matrix
void printMatrixRow(const string& label, const vector<string>& cells) const {
    size_t labelWidth = 0;
    for (const auto& city : cities)
        labelWidth = max(labelWidth, city.length() + 2);

	string border = "+" + string(labelWidth, '-') + "+";
    for (const auto& city : cities)
        border += string(city.length() + 2, '-') += "+";

    if (label.empty()) cout << border << endl;

    cout << "| " << left << setw(labelWidth - 1) << label << "|";
    for (size_t i = 0; i < cells.size(); ++i)
        cout << " " << setw(cities[i].length() + 1) << cells[i] << "|";
    cout << "\n";

    if (label.empty() || label == cities.back()) cout << border << endl;
}

public:
    RouteOptimizer(const vector<string>& cityList, const vector<vector<int>>& matrix)
        : cities(cityList), adjMatrix(matrix) {}		// member initializer list

    void displayAdjacencyMatrix() const {
        cout << "\n=== ADJACENCY MATRIX ===\n";
        printMatrixRow("", cities);						// beginning header row
        for (size_t r = 0; r < cities.size(); ++r) {
        	vector<string> rowCells;
            for (int weight : adjMatrix[r])
                rowCells.push_back(to_string(weight));
            printMatrixRow(cities[r], rowCells);        // data rows and final header row
        }
    };

    void displayAdjacencyList() const {
        cout << "\n=== ADJACENCY LIST ===\n";
        for (size_t i = 0; i < cities.size(); ++i) {
            cout << cities[i] << " -> ";
            for (size_t j = 0; j < cities.size(); ++j) {
                if (i != j)
                    cout << "[" << cities[j] << ": " << adjMatrix[i][j] << "] ";
            }
            cout << "\n";
        }
    }

    RouteResult findOptimalRoundTrips(int startIdx) const {
        vector<int> stops;
        for (int i = 0; i < static_cast<int>(cities.size()); ++i)
            if (i != startIdx)
                stops.push_back(i);

        RouteResult result{numeric_limits<int>::max(), {}};	// set result.minCost to a large number

        cout << "\n=== ROUND-TRIP VARIATIONS ===\n";
        do {
            int currentCost = 0;
            int prevCity = startIdx;

            for (int nextCity : stops) {
                currentCost += adjMatrix[prevCity][nextCity];
                prevCity = nextCity;
            }
            currentCost += adjMatrix[prevCity][startIdx];
			prevCity = startIdx;
            cout << cities[startIdx];						// Print variation

            for (int cityIdx : stops) {
                cout << " -> " << cities[cityIdx] << "[" << adjMatrix[prevCity][cityIdx] << "]";
                prevCity = cityIdx;
            }
            cout << " -> " << cities[startIdx] << "[" << adjMatrix[prevCity][startIdx] << "] | Total Cost: " << currentCost << "\n";

            if (currentCost < result.minCost) {         	// Track minimum cost for each variation
                result.minCost = currentCost;
                result.bestRoutes.clear();
                result.bestRoutes.push_back(stops);
            } else if (currentCost == result.minCost) {
                result.bestRoutes.push_back(stops);			// Multiple variations have same lowest cost
            }
        } while (next_permutation(stops.begin(), stops.end()));

        return result;
    }

	void printOptimalRoutes(const RouteResult& result, int startIdx = 0) const {
		cout << "\n=== LOWEST COST / SHORTEST ROUND TRIP(S) ===\n";
		for (const auto& route : result.bestRoutes) {
			int prevIdx = startIdx;
			int totalCost = 0;
			cout << cities[startIdx];
			for (int cityIdx : route) {
				int cost = adjMatrix[prevIdx][cityIdx];
				cout << " -> " << cities[cityIdx] << "[" << cost << "]";
				totalCost += cost;
				prevIdx = cityIdx;
			}
			int returnCost = adjMatrix[prevIdx][startIdx];		// Return to starting city
			cout << " -> " << cities[startIdx] << "[" << returnCost << "]";
			totalCost += returnCost;
			cout << " | " << totalCost << endl;
    	}
	}

};

int main() {
	vector<string> cities = {
		"Riverside", "Moreno Valley", "Perris", "Hemet"
	};
	size_t cityCount = cities.size();
	int startCityIdx = 0; // Default: Riverside

    vector<vector<int>> adjMatrix = {
        { 0, 16, 24, 33}, // Riverside
        {16,  0, 18, 26}, // Moreno Valley
        {24, 18,  0, 30}, // Perris
        {33, 26, 30,  0}  // Hemet
    };
    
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
        	cin.clear();
        	cin.ignore(10000, '\n');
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
                optimizer.printOptimalRoutes(result, startCityIdx);
                break;
            }
            case 4: {
            	for (size_t i=0; i < cityCount; i++)
					cout << "   " << i+1 << ". " << cities[i] << endl;
				cout << "   Select new starting city (1-" << cityCount << "): ";
				int cityChoice;
				if (!(cin >> cityChoice) || cityChoice < 1 || cityChoice > static_cast<int>(cityCount)) {
					cin.clear();
					cin.ignore(10000, '\n');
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

/**
The statement while (next_permutation(stops.begin(), stops.end())); is the condition
at the end of a do-while loop that automatically rearranges the stops vector into
every possible order (permutation) until all combinations have been tested.

1. The Function (next_permutation)
	• takes a range of elements (stops.begin() to stops.end()) and rearranges them
	 in-place into the next lexicographically greater order (like counting upward
	 or alphabetical order).
	• Because stops starts sorted as {1, 2, 3}, each call rearranges it to the next sequence:
		• Pass 1: {1, 2, 3} (Initial order before next_permutation runs)
		• Pass 2: {1, 3, 2}
		• Pass 3: {2, 1, 3}
		• Pass 4: {2, 3, 1}
		• Pass 5: {3, 1, 2}
		• Pass 6: {3, 2, 1}
2. The Return Value (true vs. false)
	• true: Returned whenever a next larger arrangement exists. The loop repeats using
	  the newly rearranged stops vector.
	• false: Returned once the vector reaches its highest possible order ({3, 2, 1}) and
	  wraps back around to the lowest order ({1, 2, 3}). This signals that all 3! = 6
	  permutations are complete, terminating the loop.
3. Why a do-while Loop is Required
	• Using do { ... } while (...) ensures the code processes {1, 2, 3} first, then advances
	  to the remaining 5 permutations on subsequent iterations.

Note: Because next_permutation stops when it reaches descending order, the starting vector must
always be sorted in ascending order—like {1, 2, 3} to guarantee every permutation is visited.
**/
