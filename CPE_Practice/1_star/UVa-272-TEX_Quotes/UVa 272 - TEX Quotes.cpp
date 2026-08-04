#include<iostream>

using namespace std;

int main(){
    char c;
    // Flag to track whether the next quote is open
    bool isOpen = true;

    // Using cin.get(c) ensure space and \n are not skipped
    while(cin.get(c)){
        if(c == '"'){
            if(isOpen){
                cout << "``";
            }else{
                cout << "''";
            }
            // Switch the state for the next quote
            isOpen = !isOpen;
        }else{
            // Output standard characters directly
            cout << c;
        }
    }
    return 0;
}