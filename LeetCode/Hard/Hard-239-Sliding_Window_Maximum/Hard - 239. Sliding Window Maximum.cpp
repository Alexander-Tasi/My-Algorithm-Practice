#include<vector>
#include<deque>

using namespace std;

class Solution{
public:
    vector<int> maxSlidingWindow(vector<int>& num, int k){
        vector<int> result;
        // A double-ended queue to store the 'index' of the element, not the value

        deque<int> dq;

        for(int i = 0; i < num.size(); i++){

            // Step 1: Remove elements that are out of the current window
            // The element at the front is the oldest. If its index is <= i - k, it is outside the window.
            if(!dq.empty() && dq.front() == i-k){
                dq.pop_front();
            }

            // Stap 2: Remove element from the back if they are smaller than current one
            while(!dq.empty() && num[dq.back()] < num[i]){
                dq.pop_back();
            }

            // Step 3: Add the current element's index to queue
            dq.push_back(i);

            // Step 4: record the maximum value
            // The window start forming when index >= k-1
            if(i >= k-1){
                result.push_back(dq.front());
            }
        }
        return result;
    }
};
