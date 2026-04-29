/*
    1. 解題核心概念：堆疊 (Stack)
    想像你在堆盤子：
        遇到 左括號 ( 或 [  ：
                          就像放一個盤子到堆疊上（Push）。我們還不知道它什麼時候會被閉合，先存著。
        遇到 右括號 ) 或 ]  ：
                          就像要拿走最上面的盤子。這時你要檢查：
                          堆疊是不是空的？ 如果是空的就拿到右括號，代表沒有對應的左括號，非法 (No)。
                          最上面的盤子（左括號）跟現在手上的（右括號）配對嗎？
                          如果是配對  成功，把 左括號 從堆疊移除（Pop）。
                          如果配對  失敗 例如 [ 配 )
    2. 判斷標準當字串掃描結束後：
            合法 (Yes)：中間過程都沒錯，且最後 堆疊是空的 (Stack is empty)。這代表所有左括號都完美的找到了另一半。
            非法 (No)：中間發生配對錯誤。中間發生「堆疊已空但還有右括號」。掃描結束後，堆疊不為空（代表有多餘的左括號沒被閉合）。
*/

#include<iostream
#include<stack>
#include<string>
using namespace std;

bool isBalance(string s){
    stack<char> st;

    for(char c : s){
        if(c == '(' || c == '['){
            st.push(c);
           }
           else if(c == ')' || c == ']'){

                if(st.empty())
                    return false;

                char top = st.top();

                if(c == ')' && top == '('){
                    st.pop();

                }else if(c == ']' && top == '['){
                    st.pop();
                }else{
                    return false;
                }
           }

    }
    return st.empty();
}

int main(){
    int n;
    cin >> n;

    cin.ignore();

    while(n--){
        string line;

        getline(cin, line);

        if(isBalance(line)){
            cout << "Yes" << endl;
        }else{
            cout << "No" << endl;
        }
    }
    return 0;
}
