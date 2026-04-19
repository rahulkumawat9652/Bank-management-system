#include<iostream>
#include<string>
#include<vector>
#include<cctype>
using namespace std;
class bank{
public:
string first_name, last_name;
string mobile_number;
string aadhar_number;
string pancard_number; 
string account_number;
string pin;
long long totalamount = 0;
bool ValidNumber(const string &s, int length){
if(s.size() != (size_t)length)
return false;
for(size_t i = 0; i < s.size(); i++){
if(s[i] < '0' || s[i] > '9')
return false;
}
return true;
}
bool ValidPAN(const string &s){
if(s.size() != 10)
return false;
// first 5 letters
for(size_t i = 0; i < 5; i++){
if(!(s[i] >= 'A' && s[i] <= 'Z') && !(s[i] >= 'a' && s[i] <= 'z'))
return false;
}
// next 4 digits
for(size_t i = 5; i < 9; i++){
if(s[i] < '0' || s[i] > '9')
return false;
}
// last 1 letter
if(!(s[9] >= 'A' && s[9] <= 'Z') && !(s[9] >= 'a' && s[9] <= 'z'))
return false;
return true;
}
void create_account(){
cout<<"Enter your first name: ";
cin>>first_name;
cout<<"Enter your last name: ";
cin>>last_name;
while(true){
cout<<"Enter your mobile number (10 digits): ";
cin>>mobile_number;
if(ValidNumber(mobile_number, 10))
break;
cout<<"Invalid mobile number!"<<endl;
}
while(true){
cout<<"Enter your aadhar number (12 digits): ";
cin>>aadhar_number;
if(ValidNumber(aadhar_number, 12))
break;
cout<<"Invalid aadhar number!"<<endl;
}
while(true){
cout<<"Enter your pancard number (format: ABCDE1234F): ";
cin>>pancard_number;
if(ValidPAN(pancard_number))
break;
cout<<"Invalid PAN number!"<<endl;
}
while(true){
cout<<"Enter your account number (11 digits): ";
cin>>account_number;
if(ValidNumber(account_number, 11))
break;
cout<<"Invalid account number!"<<endl;
}
while(true){
cout<<"Set 4-digit PIN: ";
cin>>pin;
if(ValidNumber(pin, 4))
break;
cout<<"Invalid PIN!"<<endl;
}
}
bool verify_pin(){
string entered_pin;
int attempts = 0;
while(attempts < 5){
cout<<"Enter your PIN: ";
cin>>entered_pin;
if(entered_pin == pin){
return true;
} else{
attempts++;
cout<<"Wrong PIN! Attempts left: "<<(5 - attempts)<<endl;
}
}
cout<<"Too many wrong attempts!"<<endl;
return false;
}
void deposit_amount(){
long long amount;
while(true){
cout<<"Enter amount to deposit: ";
cin>>amount;
if(amount <= 0)
cout<<"Invalid amount!"<<endl;
else if(amount > 500000)
cout<<"Deposit limit exceeded!"<<endl;
else{
totalamount = totalamount + amount;
cout<<"Balance: "<<totalamount<<endl;
break;
}
}
}
void withdraw_amount(){
if(!verify_pin())
return;
if(totalamount <= 0){
cout<<"No balance!"<<endl;
return;
}
long long amount;
while(true){
cout<<"Enter amount to withdraw: ";
cin>>amount;
if(amount <= 0)
cout<<"Invalid amount!"<<endl;
else if(amount > 200000)
cout<<"Withdraw limit exceeded!"<<endl;
else if(amount > totalamount)
cout<<"Insufficient balance!"<<endl;
else{
totalamount = totalamount - amount;
cout<<"Balance: "<<totalamount<<endl;
break;
}
}
}
void transfer(bank &receiver){
if(!verify_pin())
return;
if(totalamount <= 0){
cout<<"No balance!"<<endl;
return;
}
long long amount;
while(true){
cout<<"Enter amount to transfer: ";
cin>>amount;
if(amount <= 0)
cout<<"Invalid amount!"<<endl;
else if(amount > totalamount)
cout<<"Insufficient balance!"<<endl;
else{
totalamount = totalamount - amount;
receiver.totalamount = receiver.totalamount + amount;
cout<<"Transfer successful!"<<endl;
break;
}
}
}
void display(){
if(!verify_pin())
return;
cout<<"Account Details"<<endl;
cout<<"Name: "<<first_name<<" "<<last_name<<endl;
cout<<"Account Number: "<<account_number<<endl;
cout<<"PAN card Number: "<<pancard_number<<endl;
cout<<"Mobile Number: "<<mobile_number<<endl;
cout<<"Balance: "<<totalamount<<endl;
}
};
int findUser(vector<bank> &b, const string &acc){
for(size_t i = 0; i < b.size(); i++){
if(b[i].account_number == acc){
return i;
}
}
return -1;
}
int main(){
int n;
cout<<"Enter number of users: ";
cin>>n;
vector<bank> b(n);
for(int i = 0; i < n; i++){
cout<<"Create account for user "<<i+1<<endl;
b[i].create_account();
}
string choice;
while(true){
cout<<"Options: deposit / withdraw / transfer / display / exit"<<endl;
cout<<"Enter choice: ";
cin>>choice;
if(choice == "exit"){
cout<<"Thank you!"<<endl;
break;
}
string acc;
cout<<"Enter account number: ";
cin>>acc;
int userIndex = findUser(b, acc);
if(userIndex == -1){
cout<<"User not found!"<<endl;
continue;
}
if(choice == "deposit"){
b[userIndex].deposit_amount();
}
else if(choice == "withdraw"){
b[userIndex].withdraw_amount();
}
else if(choice == "transfer"){
string recAcc;
cout<<"Enter receiver account number: ";
cin>>recAcc;
int recIndex = findUser(b, recAcc);
if(recIndex == -1){
cout<<"Receiver not found!"<<endl;
}
else{
b[userIndex].transfer(b[recIndex]);
}
}
else if(choice == "display"){
b[userIndex].display();
}
else{
cout<<"Invalid choice!"<<endl;
}
}
return 0;
}