#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <string>
#include <ctime>
using namespace std;

string titletext = "Mining simulator (Project 11)";
int pickaxelvl = 1;
int pickaxeslct;
bool success;
string currentore;
int currentorenum;
int orehp;
bool refresh = false;
int returnchoice;
int sellchoice;
int quantitysell;
string image = R"(
     ---
    /    \                                                                        --
   /----  \------------                               /---
  /                    \----             ------------/
 /                          \      -----/
\-----                       \----/)";

class user
{private: double balance; int ore1=0; int ore2=0;
 int ore3=0; int ore4=0; int pickaxe = 1;
 public:
 void pickaxelvlup()
 {if (pickaxeslct == 1 && balance >= 200) {pickaxe = 2; balance -= 200; success = true;}
  else if (pickaxeslct == 2 && balance >= 500) {pickaxe = 3; balance -= 500; success = true;}
  else {success = false;}}
 
 void mine()
 {if (pickaxe == 1)
  {orehp -= 10;}
  else if (pickaxe == 2)
  {orehp -= 25;}
  else if (pickaxe == 3)
  {orehp -= 50;}}

 void updateore()
 {if (currentorenum == 4 && orehp == 0)
  {ore1 += 1;}
  else if (currentorenum == 3 && orehp == 0)
  {ore2 += 1;}
  else if (currentorenum == 2 && orehp == 0)
  {ore3 += 1;}
  else if (currentorenum == 1 && orehp == 0)
  {ore4 += 1;}}
 
 void display()
 {cout << "\n1. Diamonds: " << ore1
  << "\n2. Golds: " << ore2 << "\n3. Irons: " 
  << ore3 << "\n4. Coals: " << ore4;}
 
 void money()
 {cout << "Balance: $" << balance;}
 
 void sell()
 {display(); cout << "\n5. Return\nOption: "; cin >> sellchoice;
  cout << "How much do you want to sell: "; cin >> quantitysell;
  if (sellchoice == 1 && ore1 >= quantitysell)
  {ore1 -= quantitysell; balance += 100 * quantitysell;}
  else if (sellchoice == 2 && ore2 >= quantitysell)
  {ore2 -= quantitysell; balance += 70 * quantitysell;}
  else if (sellchoice == 3 && ore3 >= quantitysell)
  {ore3 -= quantitysell; balance += 40 * quantitysell;}
  else if (sellchoice == 4 && ore4 >= quantitysell)
  {ore4 -= quantitysell; balance += 20 * quantitysell;}
  else {system("clear"); refresh = false;}}};

vector<user> player;
user onlyplayer;

void exit()
{cout << "\nExiting" << flush; this_thread::sleep_for(chrono::milliseconds(500));
 system("clear"); refresh = true;}

void returntomainmenu()
{cout << "\nWould you like to return to main menu?" 
 << "\n1. Return\n2. Exit\nOption: "; cin >> returnchoice;
 if (returnchoice == 1) {system("clear"); refresh = false;}
 else {exit();}}

void generateore()
{int chance = rand() % 100 + 1;
 if (chance <= 5) {currentore = "Diamond"; orehp = 100; currentorenum = 4;}
 else if (chance <= 20) {currentore = "Gold"; orehp = 70; currentorenum = 3;}
 else if (chance <= 50) {currentore = "Iron"; orehp = 40; currentorenum = 2;}
 else {currentore = "Coal"; orehp = 20; currentorenum = 1;}}

void line()
{for (int i=0; i<58; i++)
 {cout << "―" << flush;}}

void linemini()
{for (int i=0; i<29; i++)
 {cout << "―" << flush;}}

void title()
{for (int j=0; j<titletext.length(); j++)
 {cout << titletext[j] << flush;}}

int main()
{string choices = "\n1. Mine                     |\n2. Inventory                |\n3. Shop                     |\n4. Sell                     |\n5. Exit                     |\n";
int option;

while (refresh == false)
{this_thread::sleep_for(chrono::milliseconds(250));
refresh = true; srand(time(0)); line(); cout << "\n               ";
title(); cout << "\n"; line(); cout << "\n "; 
if (orehp <= 0) generateore();
onlyplayer.money(); cout << image;
cout << "\n                        Ore: " << currentore <<
"\n                         HP: " << orehp << "\n"; line();
cout << choices; linemini(); cout <<"\nOption: "; cin >> option;

// mine
if (option == 1)
{onlyplayer.mine(); system("clear"); refresh = false;
 onlyplayer.updateore();
 if (orehp == 0) {currentorenum = 0; currentore = "none";}}

// Inventory
else if (option == 2)
{onlyplayer.display(); cout << "\n"; returntomainmenu();}

// Shop
else if (option == 3)
{cout << "\n 1. Pickaxe 2 | $200 | 25 damage"
 << "\n 2. Pickaxe 3 | $500 | 50 damage\n 3. Return\n Option: ";
 cin >> pickaxeslct;
 if (pickaxeslct == 1 || pickaxeslct == 2)
 {onlyplayer.pickaxelvlup();} 
 if (success == true) {cout << "Success!\n"; returntomainmenu();}
 else if (success == false) {cout << "Error please try again later\n"; returntomainmenu();}}

// Sell
else if (option == 4)
{onlyplayer.sell(); returntomainmenu();}

else if (option >= 5 || option < 1)
{exit();}
}}