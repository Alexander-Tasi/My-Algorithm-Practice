#include<iostream>
#include<vector>
#include<map>
#include<algorithm>
using namespace std;

int main(){
    int n;
    // Read the number of students; terminate when n is 0
    while(cin >> n && n != 0){
        map<vector<int>, int> course_count;
        int max_people = 0;

        for(int i = 0; i < n; i++){
            vector<int> course(5);

            for(int j = 0; j < 5; j++){
                cin >> course[j];
            }

            // Step 1: Sort the 5 courses to ensure identical combinations have the same sequence
            sort(course.begin(), course.end());

            // Step 2: Use a hash map to count the frequency of each combination
            course_count[course]++;

            // Dynamically track the maximum popularity (highest frequency)
            if(course_count[course] > max_people){
                max_people = course_count[course];
            }
        }
        // Step 3: Sum the number of students taking the most popular combination(s)
        int total_student = 0;
        for(const auto& pair : course_count){
            if(pair.second == max_people){
                total_student += pair.second;
            }
        }

        cout << total_student << endl;
    }
    return 0;
}
