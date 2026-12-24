#include "bits/stdc++.h"
#include <sstream>
using namespace std;

struct rvalue{
    bool isSeries;
    int value;
};

rvalue isArith(vector<int> &vec, int start){
    if(vec[start+2]-vec[start+1]==vec[start+1]-vec[start]){
        return {true, vec[start+2]-vec[start+1]};
    }
    return {false, 0};
}

rvalue isGeo(vector<int> &vec, int start){
    int x = vec[start];
    int y = vec[start+1];
    int z = vec[start+2];
    if(x==0||y==0){
        return {false,0};
    }
    if(y%x==0&& y/x>1){
        if(z%y==0 && z/y>1){
            if(y/x==z/y){
                return {true,y/x};
            }
        }
    }

    if(x%y==0&&x/y>1){
        int n = x/y;
        if(z*n==y){
            return {true, -n};
        }
    }
    return {false,0};
}

rvalue isFib(vector<int> &vec, int start){
    int n = vec[start+1]-vec[start];

    if(abs(n)>1 && vec[start]+vec[start+1]==vec[start+2]){
        return {true,n};
    }
    return {false,0};
}

rvalue isTri(vector<int> &vec, int start){
    int n = vec[start+1]-vec[start];

    if(n>1 && vec[start+2]-vec[start+1]==n+1){
        return {true,n};
    }

    if(n<-1 && vec[start+2]-vec[start+1]==n-1){
        return {true, n};
    }
    return {false,0};
}



string findSequences(string numbers) {
    stringstream ss(numbers);
    vector<int>vec;
    int num;
    while(ss >> num){
        vec.push_back(num);
    }
    int N = vec.size();
    string ans = "";
    for(int i=0;i<N;){
        rvalue A = isArith(vec, i);
        rvalue G = isGeo(vec,i);
        rvalue F = isFib(vec,i);
        rvalue T = isTri(vec,i);
        int j = i+3;
        if(A.isSeries){
            ans += "A"+ to_string(A.value)+ " ";
            while(j<N){
                int exp = vec[j-1]+A.value;
                if(exp==vec[j]){
                   j++;
                }else{
                    break;
                }
            }
            
        }else if(G.isSeries){
            ans += "G"+to_string(G.value)+" ";
            while (j<N){
                if(G.value>1){
                    if(vec[j-1]*G.value == vec[j]){
                        j++;
                    }else{
                        break; //long long?
                    }
                }else{
                    if(vec[j]*abs(G.value)==vec[j-1]){
                        j++;
                    }else{
                        break;
                    }
                }
                
            }
        }else if(F.isSeries){
            ans += "F" + to_string(F.value)+" ";
            while(j<N){
                int next = vec[j-1] + vec[j-2];
                if(next == vec[j]){
                    j++;
                }else{
                    break;
                }
            }
        }else if(T.isSeries){
            ans += "T" + to_string(T.value)+" ";

            int diff = vec[j-1] - vec[j-2];
            while (j<N){
                if(T.value>1){
                    diff++;
                }
                if(T.value<1){
                    diff--;
                }

                if(vec[j-1]+diff==vec[j]){
                    j++;
                }else{
                    break;
                }
            }
        }
        
        i=j;
    }
    return ans;
}

int main()
{
//  ofstream fout(getenv("OUTPUT_PATH"));
    
    string numbers;
    getline(cin, numbers);
    
    string result = findSequences(numbers);
    
    cout << result << "\n";
    
//  fout << result << "\n";
//  
//  fout.close();
    
    return 0;
}