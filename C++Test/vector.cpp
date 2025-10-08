#include <iostream>
#include <vector>

using namespace std;

int main() {
    // Create a vector called cars that will store strings
    vector<string> cars = {"Volvo", "BMW", "Ford", "Mazda"};

    // Print vector elements
    //for (string car : cars) {
      //  cout << car << "\n";
cars.push_back("Tesla");
cars.push_back("VW");
        cout<<cars.front()<< "\n";
        cout<<cars.back()<< "\n";
        cout<<cars.size();
        for (int i=0;i<cars.size();i++){
            cout<<cars[i]<<endl;
        }
    cout << cars.empty();

    //}

    return 0;
}
