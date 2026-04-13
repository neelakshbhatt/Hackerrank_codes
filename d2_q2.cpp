#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);
#include <vector>

using namespace std;

// Helper function to check if a single number is prime
bool isPrime(int n) {
    if (n <= 1) return false;
    // We only need to check for factors up to the square root of n
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

// Main function to get exactly 'q' primes
vector<int> getPrimesSimple(int q) {
    vector<int> primes;
    int num = 2;
    
    // Keep checking numbers until we have exactly 'q' primes in our list
    while (primes.size() < q) {
        if (isPrime(num)) {
            primes.push_back(num);
        }
        num++;
    }
    
    return primes;
}

vector<int> primes = getPrimesSimple(1200);

vector<int> waiter(vector<int> number, int q) {
    vector<int> answers;
    int n =0;
    
    while (q--){
        vector<int> A;
        stack<int> B;
        
        for (int i = (int)number.size()-1;i >= 0 ; i--){
            if (number[i]%primes[n] != 0){
                A.push_back(number[i]);
            }else{
                B.push(number[i]);
            }
        }
        number  = A;
        while (!B.empty()){
            answers.push_back(B.top());
            B.pop();
        }
        n++;
        
    }
    for (int i = (int)number.size()-1; i>= 0;i--){
        answers.push_back(number[i]);
    }
    return answers;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int q = stoi(first_multiple_input[1]);

    string number_temp_temp;
    getline(cin, number_temp_temp);

    vector<string> number_temp = split(rtrim(number_temp_temp));

    vector<int> number(n);

    for (int i = 0; i < n; i++) {
        int number_item = stoi(number_temp[i]);

        number[i] = number_item;
    }

    vector<int> result = waiter(number, q);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
        }
    }

    fout << "\n";

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
