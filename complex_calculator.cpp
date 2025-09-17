#include<iostream>
#include<math.h>
#include<string.h>
#include<sstream>
#include<limits>
#include <chrono>
#include <thread>   // for sleep_for
enum ret_val { OK = 0, ERROR = 1 };
using namespace std;
class complex{
    double real;
    double img;
    public:
        complex(){

        }
        complex(double n){
            if(n >numeric_limits<double>::max() || n <numeric_limits<double>::lowest()){
                /*error*/
            }
            else{
                real=n;
                img=0;
            }
        }
        complex(double n,double m){
        if(n>numeric_limits<double>::max() || n<numeric_limits<double>::lowest() ||
           m>numeric_limits<double>::max() || m<numeric_limits<double>::lowest() ){
                /*error*/
            }
            else{
                real=n;
                img=m;
            }
        }
        ~complex(){

        }
        double getreal(){
            return real;
        }
        double getimg(){
            return img;
        }
        ret_val setreal(double x){
            if(x>numeric_limits<double>::max() || x<numeric_limits<double>::lowest()){
                return ERROR;
            }
            else{
                real=x;
                return OK;
            }
        }
        ret_val setimg(double x){
            if(x>numeric_limits<double>::max() || x<numeric_limits<double>::lowest()){
                return ERROR;
            }
            else{
                img=x;
                return OK;
            }
        }
        ret_val printcomplex(){
        if(img<0){
            cout<<real<<" - "<<fabs(img)<<"i"<<endl;
            return OK;
        }
        else{
            cout<<real<<" + "<<fabs(img)<<"i"<<endl;
            return OK;
        }
        }
        complex add(complex c){
            complex temp;
            temp.setreal(real+c.getreal());
            temp.setimg(img+c.getimg());
            return temp;
        }
        complex sub(complex c){
            complex temp;
            temp.setreal(real-c.getreal());
            temp.setimg(img-c.getimg());
            return temp;
        }
        complex mul(complex c){
            complex temp;
            temp.setreal(real*c.getreal());
            temp.setimg(img*c.getimg());
            return temp;
        }
        complex div(complex c){
            complex temp;
            temp.setreal(real/c.getreal());
            temp.setimg(img/c.getimg());
            return temp;
        }
        ret_val polarform(){
            double mag = sqrt(pow(real, 2) + pow(img, 2));
            double angle = atan2(img,real);
            angle=angle * 180.0 / M_PI;
            cout<<"polar form is"<<mag<<" /_"<<angle<<endl;
            return OK;
            }

        complex conjugate() const { return complex(real, -img); }

        double angle(){
            double angle = atan2(img,real);
            angle=angle * 180.0 / M_PI;
            return angle;
        }
};
bool parseComplex(const string &input, complex &c) {
    double r = 0, i = 0;
    char sign = '+', i_char = 'i';
    istringstream ss(input);

    // Accept formats: 5+3i or 5-3i
    if (!(ss >> r >> sign >> i >> i_char) || (i_char != 'i')) {
        return false; // invalid format
    }
    if (sign == '-') i = -i; // apply negative
    c.setreal(r);
    c.setimg(i);
    return true;
}
int main()
{
    /*the intro*/
    string text = "THIS PROGRAM IS WRITTEN BY MARWAN NABIL \ngithub: https://github.com/marwan-info \nlinkedin:www.linkedin.com/in/marwan-nabil-30341b264 \nfollow+like+connect\n\n the complex calculator ";
    for (char c : text) {
        cout << c << flush;  // print one character without buffering
        this_thread::sleep_for(chrono::milliseconds(45)); // delay
    }
    cout << endl;
    /***********************************/
     complex c1, c2;
    string input;
    int choice;

    // Input loop for first complex number
    while (true) {
        cout << "Enter first complex number (example: 5+3i): ";
        cin >> input;
        if (parseComplex(input, c1)) break;
        cout << "Error! Invalid format. Try again.\n";
    }

    // Input loop for second complex number
    while (true) {
        cout << "Enter second complex number (example: 2-4i): ";
        cin >> input;
        if (parseComplex(input, c2)) break;
        cout << "Error! Invalid format. Try again.\n";
    }

    do {
        cout << "\n===== Complex Number Calculator =====\n";
        cout << "1. Add\n";
        cout << "2. Subtract\n";
        cout << "3. Multiply\n";
        cout << "4. Divide\n";
        cout << "5. Conjugate (of first number)\n";
        cout << "6. Conjugate (of second number)\n";
        cout << "7. Polar form (of first number)\n";
        cout << "8. Polar form (of second number)\n";
        cout << "9. Angle (of first number)\n";
        cout << "10. Angle (of second number)\n";
        cout << "11. update first number\n";
        cout << "12. update second number\n";
        cout << "13. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;
        try {
            switch (choice) {
                case 1: cout << "Result: "; c1.add(c2).printcomplex(); break;
                case 2: cout << "Result: "; c1.sub(c2).printcomplex(); break;
                case 3: cout << "Result: "; c1.mul(c2).printcomplex(); break;
                case 4: cout << "Result: "; c1.div(c2).printcomplex(); break;
                case 5: cout << "Conjugate of first:  "; c1.conjugate().printcomplex(); break;
                case 6: cout << "Conjugate of second:  "; c2.conjugate().printcomplex(); break;
                case 7: c1.polarform(); break;
                case 8: c2.polarform(); break;
                case 9: cout << "Angle of first : " << c1.angle() << endl; break;
                case 10: cout <<"Angle of second : " << c2.angle() << endl; break;
                case 11:
                    while (true) {
                        cout << "Enter first complex number (example: 5+3i): ";
                        cin >> input;
                        if (parseComplex(input, c1)) break;
                        cout << "Error! Invalid format. Try again.\n";
                    }break;
                case 12:
                    while (true) {
                        cout << "Enter first complex number (example: 10+4i): ";
                        cin >> input;
                        if (parseComplex(input, c2)) break;
                        cout << "Error! Invalid format. Try again.\n";
                    }break;
                case 13: cout << "Exiting program...\n"; break;
                default: cout << "Error! Invalid option.\n";
            }
        } catch (const exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    } while (choice != 13);

    return 0;

    return 0;
}
