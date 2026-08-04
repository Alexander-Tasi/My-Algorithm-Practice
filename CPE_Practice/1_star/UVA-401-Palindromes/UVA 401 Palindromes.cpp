#include<iostream>
#include<map>
#include<string>

using namespace std;

// Character-to-mirror translation map
map<char, char> mirror = {
    {'A','A'}, {'E','3'}, {'H','H'}, {'I','I'}, {'J','L'}, {'L','J'}, {'M','M'},
    {'O','O'}, {'S','2'}, {'T','T'}, {'U','U'}, {'V','V'}, {'W','W'}, {'X','X'},
    {'Y','Y'}, {'Z','5'}, {'1','1'}, {'2','S'}, {'3','E'}, {'5','Z'}, {'8','8'}
};

// Output messages indexed by bitmask value
string msg[] = {
    "is not a Palindrome",
    "is a regular Palindrome",
    "is a mirrored string",
    "is a mirrored Palindrome"
};

int main(){
    string s;
    while(cin >> s){
        bool isPalin = true, isMirror = true;
        int len = s.length();

        // Check both condition up to the middle of the string
        for(int i = 0; i < (len + 1)/2 ; i++){

            // Left character equal rght character
            if(s[i] != s[len - i - 1]){
                isPalin = false;
            }
            // First check if left char exist in mirror map
            // If is, verify its mirror mirror image equal right char.
            if(mirror.find(s[i]) == mirror.end() || mirror[s[i]] != s[len - i - 1]){
                isMirror = false;
            }
        }
        // Combine flags into a 2-bit interger -> 0(00), 1(01), 2(10), 3(11)
        int res = (isMirror << 1) | isPalin;
        cout << s << " -- " << msg[res] << endl << endl;
    }
    return 0;
}
