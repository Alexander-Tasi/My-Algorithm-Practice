
#include<iostream>
#include<stack>
#include<string>
using namespace std;

// Function to check if a single string is balanced
bool isBalance(string s){
    stack<char> st;

    for(char c : s){
        // 1. When encountering a left parenthesis, push it onto the stack.
        if(c == '(' || c == '['){ //
            st.push(c);
           }
            //2. When encountering a right parnethesis
           else if(c == ')' || c == ']'){
                // If the stack is empty -> invalid
                if(st.empty())
                    return false;

                char top = st.top();// Get the top element of the stack

                // Check for a match
                if(c == ')' && top == '('){
                    st.pop();// Match successful, remove the top element
                }else if(c == ']' && top == '['){
                    st.pop();// Match successful, remove the top element
                }else{
                    return false;// Match failed(e.g.,  '[' and ')'  )
                }
           }

    }
    return st.empty();
}

int main(){
    int n;
    cin >> n;//Read the number of test cases

    cin.ignore();//Consume the newline character  ('\n') left by "cin >> n "

    while(n--){
        string line;
        // The input might be an empty string (considered "Yes") or contain spaces,
        // so using 'getline' is recommended over 'cin >> line'
        getline(cin, line);

        if(isBalance(line)){
            cout << "Yes" << endl;
        }else{
            cout << "No" << endl;
        }
    }
    return 0;
}
