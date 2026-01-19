#include <bits/stdc++.h>
using namespace std;



string CommonPrfix(vector<string> v){
	if(v.empty()) return "";

    string prefix = v[0];
	for(int i=0;i<v.size();i++){
		string s = v[i];
		int j = 0;
		while(j<prefix.size() && j<s.size() && prefix[j] == s[j]){
			j++;
		}
		prefix = prefix.substr(0,j);
	}
	return prefix;
}

int main(){
    int n;
    cin>>n;

	
    map<string,vector<string>> grammar;

    for(int i=0;i<n;i++){
    	string lhs,rhs;
    	cin>>lhs>>rhs;
    	grammar[lhs].push_back(rhs);
    }

    string prefix;
   
    for(auto i:grammar){
    	prefix = CommonPrfix(i.second);
    }

    

    string newNT = lhs+"'";
	cout<<lhs<<" -> "<<prefix<<newNT<<endl;
	cout<<newNT<<" -> ";
	for(int i=0;i<prods.size();i++){
		string beta = prods[i].substr(prefix.size());
		cout<<beta;
		if(i != prods.size() - 1){
			cout<<" | ";
		}

	}
	cout<<endl;
   




	return 0;
}