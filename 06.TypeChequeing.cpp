#include<bits/stdc++.h>
using namespace std;



string getResult(string t1,string t2){

	if(t1 == "int" && t2 == "int"){
		return "int";
	}else if(t1 == "int" && t2 == "real"){
		return "real";

	}else if(t1 == "real" && t2 == "int"){
		return "real";

	}else if(t1 == "real" && t2 == "real"){
		return "real";

	}

	return "type_error";
}

int main(){

	string s;

	map<string,string> sym;

	sym["a"] = "int";
	sym["b"] = "int";
	sym["c"] = "real";

	cin>>s;

	cout<<getResult(sym[string(1,s[0])],sym[string(1,s[2])]);





	return 0;
}