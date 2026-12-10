#include<bits/stdc++.h>
#include"crow_all.h"
using namespace std;
string CurrentTheme="light";
int main(){
    crow::SimpleApp app;
    ifstream file("pokedex.json");
    if(!file.is_open()){
        cerr<<"could not open pokedex.json\n";
        return 1;
    }
    string jsonData(
        (istreambuf_iterator<char>(file)),
        istreambuf_iterator<char>()

    );
    auto pokemon= crow::json::load(jsonData);
    if(!pokemon or pokemon.size()==0){
        cerr<<"invalid pokemon json\n";
        return 1;
    }
    //api 1 get random pokemon
    CROW_ROUTE(app,"/api/pokemon/random")
    ([&]()
    {
     static mt19937 rng(random_device{}());
      uniform_int_distribution<size_t>dist(
        0,pokemon.size()-1
      );
      size_t index=dist(rng);
      crow::json::wvalue result(pokemon[index]);
      return result;
    });
    //api 2 current theme
    CROW_ROUTE(app,"/api/theme")
    ([]()
    {
    crow::json::wvalue result;
    result["theme"]=CurrentTheme;
    return result;
    

     });
     // api 3 change theme 
     CROW_ROUTE(app,"/api/theme/<string>").methods(crow::HTTPMethod::PUT)
     ([](const string&theme)
     {
       crow::json::wvalue result; 
       if(theme !="dark" and theme!="light"){
        result["error"]="Invalid theme";
        return result;
       }
       CurrentTheme=theme;
       result["theme"]=CurrentTheme;
       return result;
     }
    );
CROW_ROUTE(app, "/")
([]()
{
    ifstream htmlFile("frontend.html");

    if (!htmlFile.is_open()) {
        return crow::response(404, "frontend.html not found");
    }

    string html(
        (istreambuf_iterator<char>(htmlFile)),
        istreambuf_iterator<char>()
    );

    crow::response res(html);
    res.set_header("Content-Type", "text/html");
    return res;
});
cout<<"pokemon api running at local host 18080\n";
    app.port(18080).multithreaded().run();
}
