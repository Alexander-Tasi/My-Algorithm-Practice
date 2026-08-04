#include<iostream>
#include<string>
#include<unordered_map>
#include<climits>
using namespace std;

class Solution{
public:
    string minWindow(string s, string t){

        // Step 1: Count the frequencies of char in target string t
        unordered_map<char, int> target_map;
        for(char ch : t){
            target_map[ch]++;
        }

        // valid_count track how many unique char have met the require frequencies
        int require_unique_char = target_map.size();
        int valid_count = 0;

        // Variables to track Minimum Window's state
        int min_len = INT_MAX;
        int start_idx = 0;

        // Sliding window pointer and map
        int left = 0;
        unordered_map<char, int> window_map;

        // Step 2: Expand the window by moving the right pointer
        for(int right = 0; right < s.length(); right++){
            char right_char = s[right];

            // If current char is part of target, update the window map
            if(target_map.count(right_char)){
                window_map[right_char]++;

                // If frequency match the target, we fulfill one char requirement
                if(window_map[right_char] == target_map[right_char]){
                    valid_count++;
                }
            }

            // Step 3: Shrink the window from the left as long as the window is valid
            while(valid_count == require_unique_char){

                // Update the min_len and start index if a shorter window is found
                if(left - right + 1 < min_len){
                    min_len = left - right + 1;
                    start_idx = left;
                }

                char left_char = s[left];

                // If the char to be removed is part of target, update the window state
                if(target_map.count(left_char)){
                    if(window_map[left_char] == target_map[left_char]){
                        // Removing the char break the valid condition
                        valid_count--;
                    }
                    window_map[left_char]--;
                }
                // Move left pointer to shrink the window
                left++;
            }
        }
        // Step 4: Return the substring if a valid window was found, otherwise return an empty string
        return min_len == INT_MAX ? "" : s.substr(start_idx, min_len);
    }
};