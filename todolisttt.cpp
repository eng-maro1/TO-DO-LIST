#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <time.h>
#include<string>
#include<fstream>
using namespace std;
using namespace sf;
#define sizee 100
#define sizetask 20
int  totalusers = 1;  //ده هنعرفه من ال الملفات ده عدد الناس ال على الجهاز
int indexuser = 0;
int taskindex = -1;
int taskcount = 0;
int check = -1;
int tasksdraw = 0;
int a = 0, b = 0, c = 0, d = 0;
struct Date {
    int day, month, year;
} date;

struct Tasks {
    string description;
    string title;
    int numberoftask = 0; //==equal index + 1
    Date date = { 0, 0, 0 };
    bool done = false, important = false;
};
//////////////////////user information////////////////
struct user {
    string username, email, phonenumber, password;
    Tasks tasks[sizetask];
};

struct task {
    string title, description;
    time_t duedate;
    bool complete;
};


//////////////////////////SIGN IN///////////////////////////////////
struct loginbox {
    Sprite background, the_frame, button, writing_box1, writing_box2, button2;
    Text todo, welcome, email, password, buttontext, heading, signup, failure;

};
bool login(user users[sizee], string email, string password, loginbox& box);
bool find_signin(string email, string password, user users[sizee]);
void drawloginbox(loginbox box);
void setlogin(loginbox& box);

bool loginpage(user users[sizee]);


////////////////////////////SIGN UP//////////////////////////////////
struct signupbox {
    Sprite the_frame, button1, button2, writing_box1, writing_box2, writing_box3, writing_box4;
    Text username, password, email, phonenumber, buttontext1, buttontext2, fail, login;
    //هنا موجود كل حاجه هتتحط جوا الساين اب


};
bool signuppage(user users[sizee]);
bool sign_up(user users[sizee], string name, string email, string password);
void setsignupbox(signupbox& signup);
bool find_email(string username, user users[sizee]);
void drawsignupbox(signupbox signup);



///////////////////////////user page/////////////////////////////////
struct userpage {
    Sprite button[9], numbersearch, secsearchbutton, dateboxtask[3];
    Sprite pencil, donetaskicon, imptaskicon, deletebuttonicon, frame[4], detailsbox[4], titlebox[4], datebox[4], dateboxsearch[3], leftbutton, rightbutton, titleboxtask, detailsboxtask, boxaddtask, addsprite, framealltasks[4], detailsboxalltasks[4], titleboxalltasks[4], dateboxalltasks[12];
    Text alltasks, myday, donetasks, overdue, important, search, addtask, addtext, titletext, datetext, detailstext, numsearchtext, titlesearchtext, datesearchtext, secsearchbuttontext, searchtextfail, searchtasktitle, searchtextdate[3], searchtextdetails, addtextfail, addtextsucces;
    ////////////writing add///////////////////
    Text inputtext[5];
    string input[5];
    int inputindex;
    ////////////writing search///////////////////
    Text inputtextsearch[5];
    string inputsearch[5];
    int inputindexsearch;

    Text inputtextsearch2[5];

    /////////ovverdue//////////
    Text inputtextoverdue[20];
    ////////////edit/////
    Sprite editbutton, editdonebutton;
    Text edit, editdone;
    Text inputtextedit[5], editfail, editsucces;
    int inputindexedit = 0;
    string inputedit[5];
};
struct userpage2 {
    ////////done/////////
    Text inputtextdone[20];

    ///// important //////
    Text inputtextimport[20];
    ///// my day //////
    Text inputtextmyday[20];
} page2;
struct userpage3 {
    ///// alltasks////
    Text inputtextalltasks[100];
}page3;
void userpagee(user users[sizee]);
void setuserpage(userpage& page);
void drawuserpage(userpage page);
void intersect(userpage page, user users[sizee], string& intersectt, int& fail, int& pageindex, int task__[sizetask]);
void call(string intersectt, userpage& page, int& pageindex, user users[sizee], int& fail, int task__[sizetask]);


void alltasksbox(userpage page, int& pageindex);
void setalltasksbox(userpage& page);
void displayalltasksbox(user users[sizee]);
void setfirstboxoftask(userpage& page);
void setsecondboxoftask(userpage& page);
void setthirdboxoftask(userpage& page);
void setfourthboxoftask(userpage& page);
void drawfirstboxoftask(userpage page);
void drawsecondboxoftask(userpage page);
void drawthirdboxoftask(userpage page);
void drawfourthboxoftask(userpage page);

void addtaskbox(userpage& page, user users[sizee], int& fail);
void setaddtaskbox(userpage& page);
void drawaddtaskbox(userpage page);

void searchbox(userpage& page, user users[sizee], int& fail, int& pageindex);
void setsearchtaskbox(userpage& page);
void drawsearchtaskbox(userpage page);
void setsearchresultbox(userpage& page, user users[sizee]);
void drawsearchresultbox(userpage page);

void seteditbox(userpage& page, user users[sizee]);

void draweditbox(userpage page);

void overduebox(userpage& page, user users[sizee], int task__[sizetask]);
void donetaskbox(userpage& page, user users[sizee], int task__[sizetask]);
void importantbox(userpage& page, user users[sizee], int task__[sizetask]);
void setimportantbox(userpage& page, user users[sizee], int task__[sizetask]);
void setoverduebox(userpage& page, user users[sizee], int task__[sizetask]);
void setdonetaskbox(userpage& page, user users[sizee], int task__[sizetask]);
void mydaybox(userpage& page, user users[sizee], int& pageindex, int task__[sizetask]);

void setmydaybox(userpage& page, user users[sizee], int task__[sizetask]);


//////////////////////////////////////userpage functions//////////////////////////
Date getCurrentDate();
void get_overdue_tasks(user users[sizee], int task__[sizetask]);
int add_task(user users[sizee], string title, int day, int month, int year, string discription);

void delete_tasks(user users[sizee]);
void important(user users[sizee]);
void done(user users[sizee]);


int search(user users[sizee], string search);
int searchnum(user users[sizee], int search);
int searchdate(user users[sizee], int day, int month, int year);



////////////////////////////////////////////////////////////////////////GUI/////////////////////////////////////////////////////////////////
RenderWindow window(VideoMode(1920, 1080), "TO-DO", Style::Default);
Font font1, font2, font3, font4;
Texture BackgroundTexture, FrameTexture, ButtonTexture, WritingBoxTexture, pencil, donetask, imptask, leftandrightbutton, titleboxtexture, detailsboxtexture, dateboxtexture, deletebutton, numbersearch;
RectangleShape mouserect(Vector2f(10, 30));
void colorbuttons(userpage& page);
void TexturesAndFonts();           // الداله ديه هتجيب الصور والخط من الملفات   



void write(user users[sizee]);

void read(user users[sizee]);

void displaydonetasks(user users[], int task__[sizetask]);

void displayimporttasks(user users[], int task__[sizetask]);

void displaytasksfordueday(user users[sizee], int task__[sizetask]);

int main()
{


    user users[sizee];
    read(users);
    TexturesAndFonts();
    while (window.isOpen()) {
        if (loginpage(users)) {
            userpagee(users);
        }
        else {
            if (signuppage(users))
                userpagee(users);
        }
    }
    write(users);
    return 0;
}

////////////////////////log in////////////////////////////
bool find_signin(string email, string password, user users[sizee]) {
    for (int i = 0; i < sizee; i++)
    {
        if (email == users[i].email && password == users[i].password)
        {
            indexuser = i;
            return true;

        }
    }
    return false;
}
bool login(user users[sizee], string email, string password, loginbox& box) {



    if (!(email.find("@gmail.com") == string::npos))
    {
        if (find_signin(email, password, users)) {
            return true;
        }
        else {
            box.failure.setString("Email and Password doesn't match !!");
            return false;
        }

    }
    else {
        box.failure.setString("Email and Password doesn't match !!");
        return false;
    }

}
void drawloginbox(loginbox box) {
    window.draw(box.background);
    box.background.setPosition(0, 0);
    window.draw(box.todo);
    window.draw(box.welcome);
    window.draw(box.the_frame);
    window.draw(box.writing_box1);
    window.draw(box.writing_box2);
    window.draw(box.button);
    window.draw(box.buttontext);
    window.draw(box.email);
    window.draw(box.password);
    window.draw(box.button2);
    window.draw(box.signup);
    window.draw(box.heading);
    window.draw(box.failure);

}
void setlogin(loginbox& box) {

    box.background.setTexture(BackgroundTexture);
    box.welcome.setString("Welcome Back !");
    box.welcome.setFont(font2);
    box.welcome.setCharacterSize(30);
    box.welcome.setPosition(5, 5);
    box.todo.setString("TO - DO LIST");
    box.todo.setFont(font2);
    box.todo.setCharacterSize(55);
    box.todo.setPosition(800, 55);

    box.the_frame.setTexture(FrameTexture);
    box.the_frame.setScale(0.6, 0.5);
    box.the_frame.setPosition(232, 190);

    box.writing_box1.setTexture(WritingBoxTexture);
    box.writing_box1.setScale(0.8, 1);
    box.writing_box1.setOrigin(355, 190);
    box.writing_box1.setPosition(1920 / 2 + 500, 1080 / 2 + 80);
    box.writing_box2.setTexture(WritingBoxTexture);
    box.writing_box2.setScale(0.8, 1);
    box.writing_box2.setOrigin(355, 190);
    box.writing_box2.setPosition(1920 / 2 + 500, 1080 / 2 + 200);

    box.button.setTexture(ButtonTexture);
    box.button.setOrigin(box.button.getLocalBounds().width / 2, box.button.getLocalBounds().height / 2);
    box.button.setScale(0.7, 0.7);
    box.button.setPosition(1920 / 2 + 440, 1080 / 2 + 160);
    box.buttontext.setFont(font4);
    box.buttontext.setString("Log In");
    box.buttontext.setCharacterSize(35);
    box.buttontext.setPosition(1320, 675);

    box.email.setFont(font1);
    box.email.setString("Email:");
    box.email.setCharacterSize(28);
    box.email.setOrigin(box.email.getLocalBounds().width / 2, box.email.getLocalBounds().height / 2);
    box.email.setPosition(1065, 460);

    box.password.setFont(font1);
    box.password.setString("Password:");
    box.password.setCharacterSize(28);
    box.password.setOrigin(box.password.getLocalBounds().width / 2, box.password.getLocalBounds().height / 2);
    box.password.setPosition(1095, 580);

    box.heading.setFont(font2);
    box.heading.setString("Don't have an account ?");
    box.heading.setCharacterSize(25);
    box.heading.setOrigin(box.heading.getLocalBounds().width / 2, box.heading.getLocalBounds().height / 2);
    box.heading.setPosition(600, 460);


    box.button2.setTexture(ButtonTexture);
    box.button2.setOrigin(box.button2.getLocalBounds().width / 2, box.button2.getLocalBounds().height / 2);
    box.button2.setScale(0.7, 0.7);
    box.button2.setPosition(594, 560);
    box.signup.setFont(font4);
    box.signup.setString("Sign Up");
    box.signup.setCharacterSize(35);
    box.signup.setPosition(492, 535);

    box.failure.setCharacterSize(28);
    box.failure.setFont(font1);
    box.failure.setPosition(1170, 770);
    box.failure.setFillColor(Color::Red);

}
bool loginpage(user users[sizee]) {
    loginbox box;
    Mouse ms;
    setlogin(box);
    string input[2];
    Text inputtext[2];
    int inputindex = 0;
    for (int i = 0; i < 2; i++) {
        inputtext[i].setFont(font1);
        inputtext[i].setCharacterSize(25);
        inputtext[i].setString(input[i]);
    }
    inputtext[0].setOrigin(355, 190);
    inputtext[0].setPosition(1920 / 2 + 600, 1080 / 2 + 100);
    inputtext[1].setOrigin(355, 190);
    inputtext[1].setPosition(1920 / 2 + 600, 1080 / 2 + 220);
    while (window.isOpen()) {
        mouserect.setPosition(ms.getPosition().x - 15, ms.getPosition().y - 50);
        for (int i = 0; i < 2; i++) {

            inputtext[i].setString(input[i]);

        }

        if (mouserect.getGlobalBounds().intersects(box.button.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left)) {
            inputindex = 0;
            for (int i = 0; i < 2; i++)
            {

                if (input[i].empty())
                    input[i] = "0";
            }
            if (login(users, input[0], input[1], box)) {
                return true;

            }
            for (int i = 0; i < 2; i++) {
                input[i].resize(0);
            }

        }   if (mouserect.getGlobalBounds().intersects(box.writing_box1.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            inputindex = 0;

        }
        if (mouserect.getGlobalBounds().intersects(box.writing_box2.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            inputindex = 1;

        }
        if (mouserect.getGlobalBounds().intersects(box.button.getGlobalBounds())) {
            box.buttontext.setFillColor(Color::Cyan);
        }
        else {
            box.buttontext.setFillColor(Color::White);

        }
        if (mouserect.getGlobalBounds().intersects(box.button2.getGlobalBounds())) {
            box.signup.setFillColor(Color::Cyan);
        }
        else {
            box.signup.setFillColor(Color::White);

        }
        if (mouserect.getGlobalBounds().intersects(box.button2.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left)) {
            return false;
        }

        Event event;
        while (window.pollEvent(event)) {

            if (event.type == Event::Closed) {
                window.close();
            }
            if (event.type == Event::TextEntered) {
                input[inputindex] += static_cast<char>(event.text.unicode);
            }

            if (Keyboard::isKeyPressed(Keyboard::BackSpace) && input[inputindex].size() > 0) {
                input[inputindex].resize(input[inputindex].size() - 1);
            }

        }
        window.clear();
        drawloginbox(box);
        for (int i = 0; i < 2; i++) {
            window.draw(inputtext[i]);
        }
        window.display();
    }
    return true;
}

////////////////////////sign up///////////////////////////
bool signuppage(user users[sizee])
{
    Sprite background;
    background.setTexture(BackgroundTexture);
    signupbox signup;

    Mouse ms;
    Text inputtext[4];
    string input[4];
    setsignupbox(signup);
    for (int i = 0; i < 4; i++) {
        inputtext[i].setFont(font1);
        inputtext[i].setString(input[i]);
        inputtext[i].setCharacterSize(30);
    }
    inputtext[0].setPosition(1920 / 2 + 150, 155);
    inputtext[1].setPosition(1920 / 2 + 150, 305);
    inputtext[2].setPosition(1920 / 2 + 150, 315 + 140);
    inputtext[3].setPosition(1920 / 2 + 150, 315 + 150 + 140);

    int check = 0;

    int inputindex = 0; ///////////////////////////////////////////////////////////////


    while (window.isOpen())
    {
        mouserect.setPosition(ms.getPosition().x - 15, ms.getPosition().y - 50);
        for (int i = 0; i < 4; i++) {

            inputtext[i].setString(input[i]);

        }
        if (mouserect.getGlobalBounds().intersects(signup.button2.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {
            return false;
        }

        if (mouserect.getGlobalBounds().intersects(signup.button2.getGlobalBounds()))
        {
            signup.buttontext2.setFillColor(Color::Cyan);
        }
        else {
            signup.buttontext2.setFillColor(Color::White);
        }
        if (mouserect.getGlobalBounds().intersects(signup.button1.getGlobalBounds()))
        {
            signup.buttontext1.setFillColor(Color::Cyan);
        }
        else {
            signup.buttontext1.setFillColor(Color::White);
        }
        if (mouserect.getGlobalBounds().intersects(signup.button1.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {
            inputindex = 0;
            for (int i = 0; i < 4; i++)
            {
                if (input[i].empty())
                    input[i] = "0";
            }
            if (!(sign_up(users, input[0], input[1], input[3])))
            {

                check = 1;

            }
            else return true;


            for (int i = 0; i < 4; i++)
                input[i].resize(0);

        }

        if (mouserect.getGlobalBounds().intersects(signup.writing_box1.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            inputindex = 0;

        }
        if (mouserect.getGlobalBounds().intersects(signup.writing_box2.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            inputindex = 1;

        }
        if (mouserect.getGlobalBounds().intersects(signup.writing_box3.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            inputindex = 2;

        }
        if (mouserect.getGlobalBounds().intersects(signup.writing_box4.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            inputindex = 3;

        }

        Event event;
        while (window.pollEvent(event))
        {

            if (event.type == event.Closed)
                window.close();
            if (event.type == Event::TextEntered)
                if (inputindex != 2)
                    input[inputindex] += static_cast<char>(event.text.unicode);
                else
                {
                    if (isdigit(static_cast<char>(event.text.unicode)))
                        input[inputindex] += static_cast<char>(event.text.unicode);
                }

            if (Keyboard::isKeyPressed(Keyboard::BackSpace) && input[inputindex].size() > 0)
                input[inputindex].resize(input[inputindex].size() - 1);

        }



        window.clear();
        window.draw(background);

        drawsignupbox(signup);
        for (int i = 0; i < 4; i++)
            window.draw(inputtext[i]);
        if (check)
            window.draw(signup.fail);
        window.display();
    }

}
bool sign_up(user users[sizee], string name, string email, string password) {





    if (!(email.find("@gmail.com") == string::npos))
    {
        if (find_email(email, users))
        {

            return false;
        }
    }
    else {
        return false;
    }
    users[totalusers].username = name;
    users[totalusers].email = email;
    users[totalusers].password = password;
    indexuser = totalusers;
    totalusers++;

    return true;
}
void setsignupbox(signupbox& signup) {


    signup.writing_box1.setTexture(WritingBoxTexture);
    signup.writing_box1.setScale(0.9, 0.9);
    signup.writing_box1.setPosition(1920 / 2 - 230 + 350, 140);

    signup.writing_box2.setTexture(WritingBoxTexture);
    signup.writing_box2.setScale(0.9, 0.9);
    signup.writing_box2.setPosition(1920 / 2 - 230 + 350, 290);

    signup.writing_box3.setTexture(WritingBoxTexture);
    signup.writing_box3.setScale(0.9, 0.9);
    signup.writing_box3.setPosition(1920 / 2 - 230 + 350, 440);

    signup.writing_box4.setTexture(WritingBoxTexture);
    signup.writing_box4.setScale(0.9, 0.9);
    signup.writing_box4.setPosition(1920 / 2 - 230 + 350, 590);

    signup.button1.setTexture(ButtonTexture);
    signup.button1.setScale(0.65, 0.9);
    signup.button1.setPosition(1920 / 2 - 85 + 350, 710);



    signup.username.setFont(font1);
    signup.username.setString("Name:");
    signup.username.setCharacterSize(40);
    signup.username.setPosition(1920 / 2 - 450 + 380, 155);

    signup.email.setFont(font1);
    signup.email.setString("Email:");
    signup.email.setCharacterSize(40);
    signup.email.setPosition(1920 / 2 - 450 + 380, 300);

    signup.password.setFont(font1);
    signup.password.setString("Phone:");
    signup.password.setCharacterSize(40);
    signup.password.setPosition(1920 / 2 - 450 + 380, 295 + (295 - 135));

    signup.phonenumber.setFont(font1);
    signup.phonenumber.setString("Password:");
    signup.phonenumber.setCharacterSize(40);
    signup.phonenumber.setPosition(1920 / 2 - 450 + 380, 295 + (295 - 135) + (295 - 135) - 10);

    signup.buttontext1.setFont(font4);
    signup.buttontext1.setString("Sign Up");
    signup.buttontext1.setCharacterSize(35);
    signup.buttontext1.setPosition(1920 / 2 - 70 + 350, 730);

    signup.the_frame.setTexture(FrameTexture);
    signup.the_frame.setScale(0.6, 0.5);
    signup.the_frame.setPosition(1920 / 2 - 730, 100);

    signup.button2.setTexture(ButtonTexture);
    signup.button2.setScale(0.65, 0.9);
    signup.button2.setPosition(430, 500 - 150);

    signup.login.setFont(font2);
    signup.login.setString("Already have an account?");
    signup.login.setCharacterSize(30);
    signup.login.setPosition(280, 400 - 150);

    signup.buttontext2.setFont(font4);
    signup.buttontext2.setString("Log In");
    signup.buttontext2.setCharacterSize(35);
    signup.buttontext2.setPosition(460, 510 - 145);

    signup.fail.setFont(font1);
    signup.fail.setString("invalid email!!!");
    signup.fail.setCharacterSize(30);
    signup.fail.setFillColor(Color::Red);
    signup.fail.setPosition(1230, 370);
}
bool find_email(string email, user users[sizee]) {
    for (int i = 0; i < totalusers; i++)
    {
        if (email == users[i].email)
            return true;
    }
    return false;
}
void drawsignupbox(signupbox signup) {
    window.draw(signup.the_frame);
    window.draw(signup.writing_box1);
    window.draw(signup.writing_box2);
    window.draw(signup.writing_box3);
    window.draw(signup.writing_box4);
    window.draw(signup.button1);
    window.draw(signup.username);
    window.draw(signup.email);
    window.draw(signup.password);
    window.draw(signup.phonenumber);
    window.draw(signup.buttontext1);
    window.draw(signup.button2);
    window.draw(signup.login);
    window.draw(signup.buttontext2);
}

////////////////////////////////////////user page gui///////////////////////////////////////
void userpagee(user users[sizee])
{
    userpage page;
    int fail = 0;
    int task__[sizetask];




    Sprite background, frame;
    background.setTexture(BackgroundTexture);
    frame.setTexture(FrameTexture);
    frame.setScale(0.79, 0.55);
    frame.setPosition(-10, -700);
    ///////////////////////writing in add task/////////////////////////////////
    for (int i = 0; i < 5; i++) {
        page.inputtext[i].setFont(font1);
        page.inputtext[i].setString(page.input[i]);
        page.inputtext[i].setCharacterSize(30);
    }
    page.inputtext[0].setPosition(500, 285);
    page.inputtext[1].setPosition(492, 385);
    page.inputtext[2].setPosition(570, 385);
    page.inputtext[3].setPosition(650, 385);
    page.inputtext[4].setPosition(430, 560);
    page.inputindex = 0;

    ////////////////writing in search////////////////////
    for (int i = 0; i < 5; i++) {
        page.inputtextsearch[i].setFont(font1);
        page.inputtextsearch[i].setString(page.inputsearch[i]);
        page.inputtextsearch[i].setCharacterSize(30);
    }
    page.inputtextsearch[0].setPosition(735, 390);
    page.inputtextsearch[1].setPosition(913, 545);
    page.inputtextsearch[2].setPosition(1033, 545);
    page.inputtextsearch[3].setPosition(1147, 545);

    page.inputtextsearch[4].setPosition(1055, 725);
    page.inputindexsearch = 0;

    for (int i = 0; i < 5; i++) {
        page.inputtextsearch2[i].setFont(font1);

        page.inputtextsearch2[i].setCharacterSize(30);
    }
    page.inputtextsearch2[0].setPosition(500, 285);
    page.inputtextsearch2[1].setPosition(492, 385);
    page.inputtextsearch2[2].setPosition(570, 385);
    page.inputtextsearch2[3].setPosition(650, 385);

    page.inputtextsearch2[4].setPosition(430, 560);

    ////////////////edit//////////////
    for (int i = 0; i < 5; i++) {
        page.inputtextedit[i].setFont(font1);
        page.inputtextedit[i].setString(page.input[i]);
        page.inputtextedit[i].setCharacterSize(30);
    }
    page.inputtextedit[0].setPosition(500, 285);
    page.inputtextedit[1].setPosition(492, 385);
    page.inputtextedit[2].setPosition(570, 385);
    page.inputtextedit[3].setPosition(650, 385);
    page.inputtextedit[4].setPosition(430, 560);
    page.inputindexedit = 0;
    Mouse ms;
    setuserpage(page);
    string intersectt = "all tasks";
    int pageindex = 0;//بتاعت ال اااالل تاسكس
    while (window.isOpen())
    {
        mouserect.setPosition(ms.getPosition().x - 15, ms.getPosition().y - 30);
        intersect(page, users, intersectt, fail, pageindex, task__);



        colorbuttons(page);
        window.clear();
        window.draw(background);
        window.draw(frame);

        drawuserpage(page);
        call(intersectt, page, pageindex, users, fail, task__);

        window.display();
    }


}
void setuserpage(userpage& page)
{
    for (int i = 0; i < 9; i++)
    {
        page.button[i].setTexture(ButtonTexture);
        page.button[i].setScale(0.65, 0.9);

    }
    page.button[0].setPosition(40, 160);
    page.button[1].setPosition(40, 160 + 130);
    page.button[2].setPosition(40, 160 + 130 * 2);
    page.button[3].setPosition(40, 160 + 130 * 3 - 5);
    page.button[4].setPosition(40, 160 + 130 * 4 - 10);
    page.button[5].setPosition(40, 160 + 135 * 5 - 35);
    page.button[6].setPosition(40, 160 + 135 * 6 - 40);

    page.alltasks.setFont(font2);
    page.alltasks.setString("all tasks");
    page.alltasks.setCharacterSize(30);
    page.alltasks.setPosition(60, 180);

    page.addtask.setFont(font2);
    page.addtask.setString("add task");
    page.addtask.setCharacterSize(30);
    page.addtask.setPosition(80, 180 + 125);

    page.myday.setFont(font2);
    page.myday.setString("my day");
    page.myday.setCharacterSize(35);
    page.myday.setPosition(100, 180 + 130 * 2);

    page.donetasks.setFont(font2);
    page.donetasks.setString("done");
    page.donetasks.setCharacterSize(35);
    page.donetasks.setPosition(70, 180 + 130 * 3 - 5);

    page.overdue.setFont(font2);
    page.overdue.setString("overdue");
    page.overdue.setCharacterSize(30);
    page.overdue.setPosition(60, 180 + 130 * 4 - 10);

    page.important.setFont(font2);
    page.important.setString("important");
    page.important.setCharacterSize(30);
    page.important.setPosition(85, 180 + 125 * 5 + 5 + 5);

    page.search.setFont(font2);
    page.search.setString("search");
    page.search.setCharacterSize(30);
    page.search.setPosition(85, 180 + 125 * 6 + 5 + 5);

    page.pencil.setTexture(pencil);
    page.pencil.setScale(0.6, 0.9);
    page.pencil.setPosition(250, 120);




}
void drawuserpage(userpage page)
{
    for (int i = 0; i < 7; i++)
        window.draw(page.button[i]);
    window.draw(page.alltasks);
    window.draw(page.myday);
    window.draw(page.addtask);
    window.draw(page.donetasks);
    window.draw(page.overdue);
    window.draw(page.important);
    window.draw(page.search);
    window.draw(page.pencil);

}

void intersect(userpage page, user users[sizee], string& intersectt, int& fail, int& pageindex, int task__[sizetask])
{

    if (mouserect.getGlobalBounds().intersects(page.button[0].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {
        pageindex = 0;
        tasksdraw = taskcount;
        intersectt = "all tasks";
        displayalltasksbox(users);
    }

    if (mouserect.getGlobalBounds().intersects(page.button[1].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {
        fail = -1;
        check = -1;
        intersectt = "add task";

    }

    if (mouserect.getGlobalBounds().intersects(page.button[2].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {
        for (int i = 0; i < sizetask; i++)
        {
            task__[i] = -1;
        }
        tasksdraw = 0;
        pageindex = 0;
        intersectt = "my day";
        displaytasksfordueday(users, task__);
    }

    if (mouserect.getGlobalBounds().intersects(page.button[3].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {
        for (int i = 0; i < sizetask; i++)
        {
            task__[i] = -1;
        }
        tasksdraw = 0;
        pageindex = 0;
        intersectt = "done";
        displaydonetasks(users, task__);
    }

    if (mouserect.getGlobalBounds().intersects(page.button[4].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {
        for (int i = 0; i < sizetask; i++)
        {
            task__[i] = -1;
        }
        tasksdraw = 0;
        get_overdue_tasks(users, task__);

        pageindex = 0;
        intersectt = "overdue";

    }

    if (mouserect.getGlobalBounds().intersects(page.button[5].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {
        for (int i = 0; i < sizetask; i++)
        {
            task__[i] = -1;
        }

        pageindex = 0;
        tasksdraw = 0;
        intersectt = "important";
        displayimporttasks(users, task__);
    }
    if (mouserect.getGlobalBounds().intersects(page.button[6].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {
        fail = 0;
        pageindex = 0;
        taskindex = -1;
        check = -1;
        intersectt = "search";

    }

}
void call(string intersectt, userpage& page, int& pageindex, user users[sizee], int& fail, int task__[sizetask]) {
    if (intersectt == "all tasks")
    {
        a = 0, b = 0, c = 0, d = 0;
        alltasksbox(page, pageindex);


    }
    else if (intersectt == "add task")
    {

        addtaskbox(page, users, fail);
    }
    else if (intersectt == "search")
    {

        searchbox(page, users, fail, pageindex);
    }
    else if (intersectt == "overdue") {

        overduebox(page, users, task__);
    }
    else if (intersectt == "my day") {

        mydaybox(page, users, pageindex, task__);
    }
    else if (intersectt == "done") {
        donetaskbox(page, users, task__);
    }
    else if (intersectt == "important") {
        importantbox(page, users, task__);
    }
}
void alltasksbox(userpage page, int& pageindex) {
    setalltasksbox(page);
    setfirstboxoftask(page);
    setsecondboxoftask(page);
    setthirdboxoftask(page);
    setfourthboxoftask(page);
    window.draw(page.leftbutton);
    window.draw(page.rightbutton);

    bool drawBox1 = false;
    bool drawBox2 = false;
    bool drawBox3 = false;
    bool drawBox4 = false;

    if (pageindex == 0) {
        if (taskcount > 0) {
            drawBox1 = true;
            if (taskcount >= 2) {
                drawBox2 = true;
                if (taskcount >= 3) {
                    drawBox3 = true;
                    if (taskcount >= 4) {
                        drawBox4 = true;
                    }
                }
            }
        }
    }
    else if (pageindex == 1) {
        if (taskcount > 4) {
            drawBox1 = true;
            if (taskcount >= 6) {
                drawBox2 = true;
                if (taskcount >= 7) {
                    drawBox3 = true;
                    if (taskcount >= 8) {
                        drawBox4 = true;
                    }
                }
            }
        }
    }
    else if (pageindex == 2) {
        if (taskcount > 8) {
            drawBox1 = true;
            if (taskcount >= 10) {
                drawBox2 = true;
                if (taskcount >= 11) {
                    drawBox3 = true;
                    if (taskcount >= 12) {
                        drawBox4 = true;
                    }
                }
            }
        }
    }
    else if (pageindex == 3) {
        if (taskcount > 12) {
            drawBox1 = true;
            if (taskcount >= 14) {
                drawBox2 = true;
                if (taskcount >= 15) {
                    drawBox3 = true;
                    if (taskcount >= 16) {
                        drawBox4 = true;
                    }
                }
            }
        }
    }
    else if (pageindex == 4) {
        if (taskcount > 16) {
            drawBox1 = true;
            if (taskcount >= 18) {
                drawBox2 = true;
                if (taskcount >= 19) {
                    drawBox3 = true;
                    if (taskcount >= 20) {
                        drawBox4 = true;
                    }
                }
            }
        }
    }
    if (drawBox1) {
        drawfirstboxoftask(page);
    }
    if (drawBox2) {
        drawsecondboxoftask(page);
    }
    if (drawBox3) {
        drawthirdboxoftask(page);
    }
    if (drawBox4) {
        drawfourthboxoftask(page);
    }
    if (drawBox1 and pageindex == 0) {
        for (int i = 0; i <= 4; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox2 and pageindex == 0) {

        for (int i = 5; i <= 9; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox3 and pageindex == 0) {

        for (int i = 10; i <= 14; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox4 and pageindex == 0) {

        for (int i = 15; i <= 19; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox1 and pageindex == 1) {

        for (int i = 20; i <= 24; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox2 and pageindex == 1) {

        for (int i = 25; i <= 29; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox3 and pageindex == 1) {

        for (int i = 30; i <= 34; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox4 and pageindex == 1) {

        for (int i = 35; i <= 39; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox1 and pageindex == 2) {

        for (int i = 40; i <= 44; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox2 and pageindex == 2) {

        for (int i = 45; i <= 49; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox3 and pageindex == 2) {

        for (int i = 50; i <= 54; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox4 and pageindex == 2) {

        for (int i = 55; i <= 59; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox1 and pageindex == 3) {

        for (int i = 60; i <= 64; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox2 and pageindex == 3) {

        for (int i = 65; i <= 69; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox3 and pageindex == 3) {

        for (int i = 70; i <= 74; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox4 and pageindex == 3) {

        for (int i = 75; i <= 79; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox1 and pageindex == 4) {

        for (int i = 80; i <= 84; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox2 and pageindex == 4) {

        for (int i = 85; i <= 89; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox3 and pageindex == 4) {

        for (int i = 90; i <= 94; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    if (drawBox4 and pageindex == 4) {

        for (int i = 95; i <= 99; i++) {
            window.draw(page3.inputtextalltasks[i]);
        }
    }
    Event e;
    while (window.pollEvent(e)) {
        if (e.type == e.Closed)
            window.close();
        if ((e.type == e.MouseButtonReleased && e.mouseButton.button == sf::Mouse::Left) && mouserect.getGlobalBounds().intersects(page.leftbutton.getGlobalBounds())) {
            pageindex--;
            if (pageindex == -1)
                pageindex = 4;
        }
        if ((e.type == e.MouseButtonReleased && e.mouseButton.button == sf::Mouse::Left) && mouserect.getGlobalBounds().intersects(page.rightbutton.getGlobalBounds())) {
            pageindex++;
            if (pageindex > 4) {
                pageindex = 0;
            }
        }
    }
}


void setalltasksbox(userpage& page) {

    for (int i = 0; i < 4; i++) {
        page.detailsboxalltasks[i].setTexture(detailsboxtexture);
        page.detailsboxalltasks[i].setScale(1, 0.9);



        page.framealltasks[i].setTexture(FrameTexture);
        page.framealltasks[i].setScale(0.62, 0.142);

        page.titleboxalltasks[i].setTexture(titleboxtexture);
        page.titleboxalltasks[i].setScale(1, 0.6);

    }
    for (int i = 0; i < 12; i++) {
        page.dateboxalltasks[i].setTexture(dateboxtexture);
        if (i == 2 || i == 5 || i == 8 || i == 11)
            page.dateboxalltasks[i].setScale(1.1, 0.8);
        else
            page.dateboxalltasks[i].setScale(0.9, 0.8);
    }

    /////////// switch between pages/////////////////
    page.leftbutton.setTexture(leftandrightbutton);
    page.leftbutton.setPosition(400, 40);
    page.leftbutton.setScale(-0.3, 0.3);

    page.rightbutton.setTexture(leftandrightbutton);
    page.rightbutton.setPosition(1800, 40);
    page.rightbutton.setScale(0.3, 0.3);


}
void displayalltasksbox(user users[sizee]) {
    int cntr = 0;
    for (int i = 0; i < taskcount; i++) {
        if (i == 0) {
            for (int k = 0; k <= 4; k++) {
                page3.inputtextalltasks[k].setFont(font1);
                page3.inputtextalltasks[k].setCharacterSize(30);
                if (k == 0) {
                    page3.inputtextalltasks[k].setString(users[indexuser].tasks[i].title);
                }
                else if (k == 1) {
                    page3.inputtextalltasks[k].setString(to_string(users[indexuser].tasks[i].date.day));
                }
                else if (k == 2) {
                    page3.inputtextalltasks[k].setString(to_string(users[indexuser].tasks[i].date.month));
                }
                else if (k == 3) {
                    page3.inputtextalltasks[k].setString(to_string(users[indexuser].tasks[i].date.year));
                }
                else if (k == 4) {
                    page3.inputtextalltasks[k].setString(users[indexuser].tasks[i].description);
                }
            }
        }
        else {
            int atta = 0;
            for (int k = (i * 4) + i; k <= (i * 4) + 5 + cntr; k++) {
                page3.inputtextalltasks[k].setFont(font1);
                page3.inputtextalltasks[k].setCharacterSize(30);
                if (atta == 0) {
                    atta++;
                    page3.inputtextalltasks[k].setString(users[indexuser].tasks[i].title);
                }
                else if (atta == 1) {
                    page3.inputtextalltasks[k].setString(to_string(users[indexuser].tasks[i].date.day));
                    atta++;
                }
                else if (atta == 2) {
                    page3.inputtextalltasks[k].setString(to_string(users[indexuser].tasks[i].date.month));
                    atta++;
                }
                else if (atta == 3) {
                    page3.inputtextalltasks[k].setString(to_string(users[indexuser].tasks[i].date.year));
                    atta++;
                }
                else if (atta == 4) {
                    page3.inputtextalltasks[k].setString(users[indexuser].tasks[i].description);
                    atta++;
                }
            }
            cntr++;
        }
    }
    // Positioning text elements
    // Initial x position
    int yti = 150;
    int y = 160;
    int ydesc = 220; // Initial y position

    page3.inputtextalltasks[0].setPosition(440, 150);

    page3.inputtextalltasks[1].setPosition(1305, 160);

    page3.inputtextalltasks[2].setPosition(1385, 160);

    page3.inputtextalltasks[3].setPosition(1465, 160);

    page3.inputtextalltasks[4].setPosition(420, 220);

    page3.inputtextalltasks[5].setPosition(440, 375);

    page3.inputtextalltasks[6].setPosition(1305, 385);

    page3.inputtextalltasks[7].setPosition(1385, 385);

    page3.inputtextalltasks[8].setPosition(1465, 385);

    page3.inputtextalltasks[9].setPosition(420, 445);

    page3.inputtextalltasks[10].setPosition(440, 600);

    page3.inputtextalltasks[11].setPosition(1305, 610);

    page3.inputtextalltasks[12].setPosition(1385, 610);

    page3.inputtextalltasks[13].setPosition(1465, 610);

    page3.inputtextalltasks[14].setPosition(420, 670);

    page3.inputtextalltasks[15].setPosition(440, 825);

    page3.inputtextalltasks[16].setPosition(1305, 835);

    page3.inputtextalltasks[17].setPosition(1385, 835);

    page3.inputtextalltasks[18].setPosition(1465, 835);

    page3.inputtextalltasks[19].setPosition(420, 895);

    page3.inputtextalltasks[20].setPosition(440, 150);

    page3.inputtextalltasks[21].setPosition(1305, 160);

    page3.inputtextalltasks[22].setPosition(1385, 160);

    page3.inputtextalltasks[23].setPosition(1465, 160);

    page3.inputtextalltasks[24].setPosition(420, 220);

    page3.inputtextalltasks[25].setPosition(440, 375);

    page3.inputtextalltasks[26].setPosition(1305, 385);

    page3.inputtextalltasks[27].setPosition(1385, 385);

    page3.inputtextalltasks[28].setPosition(1465, 385);

    page3.inputtextalltasks[29].setPosition(420, 445);

    page3.inputtextalltasks[30].setPosition(440, 600);

    page3.inputtextalltasks[31].setPosition(1305, 610);

    page3.inputtextalltasks[32].setPosition(1385, 610);

    page3.inputtextalltasks[33].setPosition(1465, 610);

    page3.inputtextalltasks[34].setPosition(420, 670);

    page3.inputtextalltasks[35].setPosition(440, 825);

    page3.inputtextalltasks[36].setPosition(1305, 835);

    page3.inputtextalltasks[37].setPosition(1385, 835);

    page3.inputtextalltasks[38].setPosition(1465, 835);

    page3.inputtextalltasks[39].setPosition(420, 895);

    page3.inputtextalltasks[40].setPosition(440, 150);

    page3.inputtextalltasks[41].setPosition(1305, 160);

    page3.inputtextalltasks[42].setPosition(1385, 160);

    page3.inputtextalltasks[43].setPosition(1465, 160);

    page3.inputtextalltasks[44].setPosition(420, 220);

    page3.inputtextalltasks[45].setPosition(440, 375);

    page3.inputtextalltasks[46].setPosition(1305, 385);

    page3.inputtextalltasks[47].setPosition(1385, 385);

    page3.inputtextalltasks[48].setPosition(1465, 385);

    page3.inputtextalltasks[49].setPosition(420, 445);

    page3.inputtextalltasks[50].setPosition(440, 600);

    page3.inputtextalltasks[51].setPosition(1305, 610);

    page3.inputtextalltasks[52].setPosition(1385, 610);

    page3.inputtextalltasks[53].setPosition(1465, 610);

    page3.inputtextalltasks[54].setPosition(420, 670);

    page3.inputtextalltasks[55].setPosition(440, 825);

    page3.inputtextalltasks[56].setPosition(1305, 835);

    page3.inputtextalltasks[57].setPosition(1385, 835);

    page3.inputtextalltasks[58].setPosition(1465, 835);

    page3.inputtextalltasks[59].setPosition(420, 895);

    page3.inputtextalltasks[60].setPosition(440, 150);

    page3.inputtextalltasks[61].setPosition(1305, 160);

    page3.inputtextalltasks[62].setPosition(1385, 160);

    page3.inputtextalltasks[63].setPosition(1465, 160);

    page3.inputtextalltasks[64].setPosition(420, 220);

    page3.inputtextalltasks[65].setPosition(440, 375);

    page3.inputtextalltasks[66].setPosition(1305, 385);

    page3.inputtextalltasks[67].setPosition(1385, 385);

    page3.inputtextalltasks[68].setPosition(1465, 385);

    page3.inputtextalltasks[69].setPosition(420, 445);

    page3.inputtextalltasks[70].setPosition(440, 600);

    page3.inputtextalltasks[71].setPosition(1305, 610);

    page3.inputtextalltasks[72].setPosition(1385, 610);

    page3.inputtextalltasks[73].setPosition(1465, 610);

    page3.inputtextalltasks[74].setPosition(420, 670);

    page3.inputtextalltasks[75].setPosition(440, 825);

    page3.inputtextalltasks[76].setPosition(1305, 835);

    page3.inputtextalltasks[77].setPosition(1385, 835);

    page3.inputtextalltasks[78].setPosition(1465, 835);

    page3.inputtextalltasks[79].setPosition(420, 895);

    page3.inputtextalltasks[80].setPosition(440, 150);

    page3.inputtextalltasks[81].setPosition(1305, 160);

    page3.inputtextalltasks[82].setPosition(1385, 160);

    page3.inputtextalltasks[83].setPosition(1465, 160);

    page3.inputtextalltasks[84].setPosition(420, 220);

    page3.inputtextalltasks[85].setPosition(440, 375);

    page3.inputtextalltasks[86].setPosition(1305, 385);

    page3.inputtextalltasks[87].setPosition(1385, 385);

    page3.inputtextalltasks[88].setPosition(1465, 385);

    page3.inputtextalltasks[89].setPosition(420, 445);

    page3.inputtextalltasks[90].setPosition(440, 600);

    page3.inputtextalltasks[91].setPosition(1305, 610);

    page3.inputtextalltasks[92].setPosition(1385, 610);

    page3.inputtextalltasks[93].setPosition(1465, 610);

    page3.inputtextalltasks[94].setPosition(420, 670);

    page3.inputtextalltasks[95].setPosition(440, 825);

    page3.inputtextalltasks[96].setPosition(1305, 835);

    page3.inputtextalltasks[97].setPosition(1385, 835);

    page3.inputtextalltasks[98].setPosition(1465, 835);

    page3.inputtextalltasks[99].setPosition(420, 895);
}
void setfirstboxoftask(userpage& page) {

    page.framealltasks[0].setPosition(360, 140);
    page.detailsboxalltasks[0].setPosition(375, 190);
    page.titleboxalltasks[0].setPosition(400, 130);
    page.dateboxalltasks[0].setPosition(1300, 150);
    page.dateboxalltasks[1].setPosition(1380, 150);
    page.dateboxalltasks[2].setPosition(1460, 150);


}
void setsecondboxoftask(userpage& page) {

    page.framealltasks[1].setPosition(360, 365);
    page.detailsboxalltasks[1].setPosition(375, 415);
    page.titleboxalltasks[1].setPosition(400, 353);
    page.dateboxalltasks[3].setPosition(1300, 373);
    page.dateboxalltasks[4].setPosition(1380, 373);
    page.dateboxalltasks[5].setPosition(1460, 373);


}
void setthirdboxoftask(userpage& page) {

    page.framealltasks[2].setPosition(360, 585);
    page.detailsboxalltasks[2].setPosition(375, 415 + 225);
    page.titleboxalltasks[2].setPosition(400, 353 + 225);
    page.dateboxalltasks[6].setPosition(1300, 373 + 225);
    page.dateboxalltasks[7].setPosition(1380, 373 + 225);
    page.dateboxalltasks[8].setPosition(1460, 373 + 225);


}
void setfourthboxoftask(userpage& page) {
    page.framealltasks[3].setPosition(360, 805);
    page.detailsboxalltasks[3].setPosition(375, 415 + 445);
    page.titleboxalltasks[3].setPosition(400, 353 + 445);
    page.dateboxalltasks[9].setPosition(1300, 373 + 445);
    page.dateboxalltasks[10].setPosition(1380, 373 + 445);
    page.dateboxalltasks[11].setPosition(1460, 373 + 445);


}
void drawfirstboxoftask(userpage page) {
    window.draw(page.framealltasks[0]);
    window.draw(page.detailsboxalltasks[0]);
    window.draw(page.titleboxalltasks[0]);
    window.draw(page.dateboxalltasks[0]);
    window.draw(page.dateboxalltasks[1]);
    window.draw(page.dateboxalltasks[2]);


}
void drawsecondboxoftask(userpage page) {
    window.draw(page.framealltasks[1]);
    window.draw(page.detailsboxalltasks[1]);
    window.draw(page.titleboxalltasks[1]);
    window.draw(page.dateboxalltasks[3]);
    window.draw(page.dateboxalltasks[4]);
    window.draw(page.dateboxalltasks[5]);

}
void drawthirdboxoftask(userpage page) {
    window.draw(page.framealltasks[2]);
    window.draw(page.detailsboxalltasks[2]);
    window.draw(page.titleboxalltasks[2]);
    window.draw(page.dateboxalltasks[6]);
    window.draw(page.dateboxalltasks[7]);
    window.draw(page.dateboxalltasks[8]);

}
void drawfourthboxoftask(userpage page) {
    window.draw(page.framealltasks[3]);
    window.draw(page.detailsboxalltasks[3]);
    window.draw(page.titleboxalltasks[3]);
    window.draw(page.dateboxalltasks[9]);
    window.draw(page.dateboxalltasks[10]);
    window.draw(page.dateboxalltasks[11]);

}

void addtaskbox(userpage& page, user users[sizee], int& fail) {
    setaddtaskbox(page);

    for (int i = 0; i < 5; i++) {

        page.inputtext[i].setString(page.input[i]);

    }

    if (page.input[4].size() == 63 || page.input[4].size() == 63 * 2 + 2 || page.input[4].size() == 2 * (63 * 2 + 2) + 2)
    {
        page.input[4] += '\n';
    }

    if (mouserect.getGlobalBounds().intersects(page.titleboxtask.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {

        page.inputindex = 0;

    } if (mouserect.getGlobalBounds().intersects(page.dateboxtask[0].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {

        page.inputindex = 1;

    } if (mouserect.getGlobalBounds().intersects(page.dateboxtask[1].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {

        page.inputindex = 2;

    } if (mouserect.getGlobalBounds().intersects(page.dateboxtask[2].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {

        page.inputindex = 3;

    }
    if (mouserect.getGlobalBounds().intersects(page.detailsboxtask.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
    {

        page.inputindex = 4;

    }
    Event e;
    while (window.pollEvent(e))
    {

        if (e.type == e.Closed)
            window.close();


        if ((e.type == e.MouseButtonReleased && e.mouseButton.button == sf::Mouse::Left) && mouserect.getGlobalBounds().intersects(page.addsprite.getGlobalBounds()))
        {
            page.inputindex = 0;
            for (int i = 0; i < 5; i++)
            {
                if (page.input[i].empty())
                    page.input[i] = "0";
            }
            int day = stoi(page.input[1]);
            int month = stoi(page.input[2]);
            int year = stoi(page.input[3]);

            if (page.input[0] != "0" && page.input[1] != "0" && page.input[2] != "0" && page.input[3] != "0" && page.input[4] != "0")
            {
                check = !add_task(users, page.input[0], day, month, year, page.input[4]);
            }
            else check = 1;
            for (int i = 0; i < 5; i++)
                page.input[i].resize(0);

        }




        if (e.type == Event::TextEntered)
            page.input[page.inputindex] += static_cast<char>(e.text.unicode);

        if (Keyboard::isKeyPressed(Keyboard::BackSpace) && page.input[page.inputindex].size() > 0)
            page.input[page.inputindex].resize(page.input[page.inputindex].size() - 1);
    }
    drawaddtaskbox(page);
    fail = check;
    if (fail == 1)
    {
        window.draw(page.addtextfail);
    }
    if (fail == 0)
    {
        window.draw(page.addtextsucces);
    }
}
void setaddtaskbox(userpage& page) {


    page.boxaddtask.setTexture(FrameTexture);
    page.boxaddtask.setScale(0.62, 0.4);
    page.boxaddtask.setPosition(365, 250);

    page.titleboxtask.setTexture(titleboxtexture);
    page.titleboxtask.setPosition(450, 265);
    page.titleboxtask.setScale(1, 0.6);


    page.titletext.setFont(font1);
    page.titletext.setString("Title :");
    page.titletext.setCharacterSize(35);
    page.titletext.setPosition(375, 280);

    page.dateboxtask[0].setTexture(dateboxtexture);
    page.dateboxtask[0].setPosition(480, 380);
    page.dateboxtask[0].setScale(0.8, 0.8);
    page.dateboxtask[1].setTexture(dateboxtexture);
    page.dateboxtask[1].setPosition(560, 380);
    page.dateboxtask[1].setScale(0.8, 0.8);
    page.dateboxtask[2].setTexture(dateboxtexture);
    page.dateboxtask[2].setPosition(640, 380);
    page.dateboxtask[2].setScale(1.2, 0.8);

    page.datetext.setFont(font1);
    page.datetext.setString("Date :");
    page.datetext.setCharacterSize(35);
    page.datetext.setPosition(375, 380);

    page.detailstext.setFont(font1);
    page.detailstext.setString("Details of the Task");
    page.detailstext.setCharacterSize(35);
    page.detailstext.setPosition(950, 450);

    page.detailsboxtask.setTexture(detailsboxtexture);
    page.detailsboxtask.setScale(1, 0.9);
    page.detailsboxtask.setPosition(380, 525);



    page.addsprite.setTexture(ButtonTexture);
    page.addsprite.setScale(0.65, 0.9);
    page.addsprite.setPosition(1000, 750);


    page.addtext.setFont(font2);
    page.addtext.setString("Add");
    page.addtext.setCharacterSize(35);
    page.addtext.setPosition(1070, 760);

    page.addtextfail.setFont(font1);
    page.addtextfail.setString("You had reach the maximum numbers of tasks");
    page.addtextfail.setFillColor(Color::Red);
    page.addtextfail.setCharacterSize(35);
    page.addtextfail.setPosition(770, 700);


    page.addtextsucces.setFont(font1);
    page.addtextsucces.setString("Your task is added successfully");

    page.addtextsucces.setCharacterSize(35);
    page.addtextsucces.setPosition(850, 700);

}
void drawaddtaskbox(userpage page)
{
    window.draw(page.boxaddtask);
    window.draw(page.titleboxtask);
    window.draw(page.dateboxtask[0]);
    window.draw(page.dateboxtask[1]);
    window.draw(page.dateboxtask[2]);
    window.draw(page.addsprite);
    window.draw(page.addtext);
    window.draw(page.titletext);
    window.draw(page.datetext);
    window.draw(page.detailsboxtask);
    window.draw(page.detailstext);
    for (int i = 0; i < 5; i++)
        window.draw(page.inputtext[i]);
}

void searchbox(userpage& page, user users[sizee], int& fail, int& pageindex) {


    setsearchtaskbox(page);

    if (pageindex == 0)
    {
        for (int i = 0; i < 5; i++) {

            page.inputtextsearch[i].setString(page.inputsearch[i]);

        }

        if (mouserect.getGlobalBounds().intersects(page.secsearchbutton.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {



            page.inputindexsearch = 0;
            for (int i = 0; i < 5; i++)
            {
                if (page.inputsearch[i].empty())
                    page.inputsearch[i] = "0";
            }
            if (page.inputsearch[0] != "0" && page.inputsearch[1] == "0" && page.inputsearch[2] == "0" && page.inputsearch[3] == "0" && page.inputsearch[4] == "0") {

                taskindex = search(users, page.inputsearch[0]);

            }
            else if (page.inputsearch[0] == "0" && page.inputsearch[1] != "0" && page.inputsearch[2] != "0" && page.inputsearch[3] != "0" && page.inputsearch[4] == "0")
            {
                int day = stoi(page.inputsearch[1]);
                int month = stoi(page.inputsearch[2]);
                int year = stoi(page.inputsearch[3]);
                taskindex = searchdate(users, day, month, year);
            }
            else if (page.inputsearch[0] == "0" && page.inputsearch[1] == "0" && page.inputsearch[2] == "0" && page.inputsearch[3] == "0" && page.inputsearch[4] != "0")
            {
                int search = stoi(page.inputsearch[4]);
                taskindex = searchnum(users, search);
            }
            if (taskindex != -1)
            {
                pageindex = 1;
                fail = 0;
            }
            else {
                fail = 1;
            }

            for (int i = 0; i < 5; i++)
                page.inputsearch[i].resize(0);
        }

        if (mouserect.getGlobalBounds().intersects(page.titlebox[0].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            page.inputindexsearch = 0;

        } if (mouserect.getGlobalBounds().intersects(page.dateboxsearch[0].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            page.inputindexsearch = 1;

        } if (mouserect.getGlobalBounds().intersects(page.dateboxsearch[1].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            page.inputindexsearch = 2;

        } if (mouserect.getGlobalBounds().intersects(page.dateboxsearch[2].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            page.inputindexsearch = 3;

        }
        if (mouserect.getGlobalBounds().intersects(page.numbersearch.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            page.inputindexsearch = 4;

        }
    }
    Event e;
    while (window.pollEvent(e))
    {
        if (e.type == e.Closed)
            window.close();
        if (pageindex == 0) {
            if (e.type == Event::TextEntered)
                page.inputsearch[page.inputindexsearch] += static_cast<char>(e.text.unicode);

            if (Keyboard::isKeyPressed(Keyboard::BackSpace) && page.inputsearch[page.inputindexsearch].size() > 0)
                page.inputsearch[page.inputindexsearch].resize(page.inputsearch[page.inputindexsearch].size() - 1);
        }

        if (pageindex == 2)
        {
            if (e.type == Event::TextEntered)
                page.inputedit[page.inputindexedit] += static_cast<char>(e.text.unicode);

            if (Keyboard::isKeyPressed(Keyboard::BackSpace) && page.inputedit[page.inputindexedit].size() > 0)
                page.inputedit[page.inputindexedit].resize(page.inputedit[page.inputindexedit].size() - 1);
        }    if ((e.type == e.MouseButtonReleased && e.mouseButton.button == sf::Mouse::Left) && mouserect.getGlobalBounds().intersects(page.deletebuttonicon.getGlobalBounds()))
        {
            delete_tasks(users);
            pageindex = 0;

        }
        if ((e.type == e.MouseButtonReleased && e.mouseButton.button == sf::Mouse::Left) && mouserect.getGlobalBounds().intersects(page.donetaskicon.getGlobalBounds()))
        {
            done(users);

        }

        if ((e.type == e.MouseButtonReleased && e.mouseButton.button == sf::Mouse::Left) && mouserect.getGlobalBounds().intersects(page.imptaskicon.getGlobalBounds()))
        {

            important(users);
        }

        if (pageindex == 1) {



            if ((e.type == e.MouseButtonReleased && e.mouseButton.button == sf::Mouse::Left) && mouserect.getGlobalBounds().intersects(page.editbutton.getGlobalBounds()))
            {

                pageindex = 2;

            }
        }


    }

    if (pageindex == 0)
        drawsearchtaskbox(page);
    else if (pageindex == 1)
    {
        setsearchresultbox(page, users);
        drawsearchresultbox(page);
    }
    else if (pageindex == 2)
    {
        for (int i = 0; i < 5; i++) {

            page.inputtextedit[i].setString(page.inputedit[i]);

        }

        if (page.inputedit[4].size() == 63 || page.inputedit[4].size() == 63 * 2 + 2 || page.inputedit[4].size() == 2 * (63 * 2 + 2) + 2)
        {
            page.inputedit[4] += '\n';
        }

        if (mouserect.getGlobalBounds().intersects(page.titleboxtask.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            page.inputindexedit = 0;

        } if (mouserect.getGlobalBounds().intersects(page.dateboxtask[0].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            page.inputindexedit = 1;

        } if (mouserect.getGlobalBounds().intersects(page.dateboxtask[1].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            page.inputindexedit = 2;

        } if (mouserect.getGlobalBounds().intersects(page.dateboxtask[2].getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            page.inputindexedit = 3;

        }
        if (mouserect.getGlobalBounds().intersects(page.detailsboxtask.getGlobalBounds()) && Mouse::isButtonPressed(Mouse::Left))
        {

            page.inputindexedit = 4;

        }

        if ((e.type == e.MouseButtonReleased && e.mouseButton.button == sf::Mouse::Left) && mouserect.getGlobalBounds().intersects(page.editdonebutton.getGlobalBounds()))
        {
            page.inputindexedit = 0;
            for (int i = 0; i < 5; i++)
            {
                if (page.inputedit[i].empty())
                    page.inputedit[i] = "0";
            }




            if (page.inputedit[0] != "0" && page.inputedit[1] != "0" && page.inputedit[2] != "0" && page.inputedit[3] != "0" && page.inputedit[4] != "0")
            {
                users[indexuser].tasks[taskindex].title = page.inputedit[0];
                users[indexuser].tasks[taskindex].date.day = stoi(page.inputedit[1]);
                users[indexuser].tasks[taskindex].date.month = stoi(page.inputedit[2]);
                users[indexuser].tasks[taskindex].date.year = stoi(page.inputedit[3]);
                users[indexuser].tasks[taskindex].description = page.inputedit[4];
                check = 0;
            }
            else check = 1;
            for (int i = 0; i < 5; i++)
                page.inputedit[i].resize(0);

        }


        seteditbox(page, users);
        draweditbox(page);
        if (check == 1)
        {
            window.draw(page.editfail);
        }
        else if (check == 0)
        {
            window.draw(page.editsucces);

        }
    }

    if (fail && pageindex == 0)
    {
        window.draw(page.searchtextfail);
    }


}
void setsearchtaskbox(userpage& page) {


    page.frame[0].setTexture(FrameTexture);
    page.frame[0].setScale(0.4, 0.4);
    page.frame[0].setPosition(600, 250);


    page.titlebox[0].setTexture(titleboxtexture);
    page.titlebox[0].setScale(1, 0.6);
    page.titlebox[0].setPosition(690, 370);


    page.titlesearchtext.setFont(font1);
    page.titlesearchtext.setString("Search by Title of the Task :");
    page.titlesearchtext.setCharacterSize(35);
    page.titlesearchtext.setPosition(830, 300);


    page.dateboxsearch[0].setTexture(numbersearch);
    page.dateboxsearch[0].setScale(0.8, 0.8);
    page.dateboxsearch[0].setPosition(900, 540);

    page.dateboxsearch[1].setTexture(numbersearch);
    page.dateboxsearch[1].setScale(0.8, 0.8);
    page.dateboxsearch[1].setPosition(1020, 540);

    page.dateboxsearch[2].setTexture(numbersearch);
    page.dateboxsearch[2].setScale(1.1, 0.8);
    page.dateboxsearch[2].setPosition(1140, 540);

    page.datesearchtext.setFont(font1);
    page.datesearchtext.setString("Search by Date of the Task :");
    page.datesearchtext.setCharacterSize(35);
    page.datesearchtext.setPosition(830, 470);


    page.numbersearch.setTexture(numbersearch);
    page.numbersearch.setScale(0.8, 0.8);
    page.numbersearch.setPosition(1050, 720);

    page.numsearchtext.setFont(font1);
    page.numsearchtext.setString("Search by Number of the Task :");
    page.numsearchtext.setCharacterSize(35);
    page.numsearchtext.setPosition(830, 650);


    page.secsearchbutton.setTexture(ButtonTexture);
    page.secsearchbutton.setScale(0.65, 0.9);
    page.secsearchbutton.setPosition(970, 870);

    page.secsearchbuttontext.setFont(font2);
    page.secsearchbuttontext.setString("Search");
    page.secsearchbuttontext.setCharacterSize(35);
    page.secsearchbuttontext.setPosition(1000, 880);

    page.searchtextfail.setFont(font1);
    page.searchtextfail.setString("Sorry! We can't find the task you search");
    page.searchtextfail.setFillColor(Color::Red);
    page.searchtextfail.setCharacterSize(35);
    page.searchtextfail.setPosition(770, 780);










}
void drawsearchtaskbox(userpage page) {
    window.draw(page.frame[0]);
    window.draw(page.datebox[0]);
    window.draw(page.titlebox[0]);
    window.draw(page.numbersearch);
    window.draw(page.datesearchtext);
    window.draw(page.numsearchtext);
    window.draw(page.titlesearchtext);
    window.draw(page.secsearchbutton);
    window.draw(page.secsearchbuttontext);
    window.draw(page.dateboxsearch[0]);
    window.draw(page.dateboxsearch[1]);
    window.draw(page.dateboxsearch[2]);
    for (int i = 0; i < 5; i++)
        window.draw(page.inputtextsearch[i]);

}
void setsearchresultbox(userpage& page, user users[sizee]) {

    page.boxaddtask.setTexture(FrameTexture);
    page.boxaddtask.setScale(0.62, 0.4);
    page.boxaddtask.setPosition(365, 250);

    page.titleboxtask.setTexture(titleboxtexture);
    page.titleboxtask.setPosition(450, 265);
    page.titleboxtask.setScale(1, 0.6);


    page.titletext.setFont(font1);
    page.titletext.setString("Title :");
    page.titletext.setCharacterSize(35);
    page.titletext.setPosition(375, 280);

    page.dateboxtask[0].setTexture(dateboxtexture);
    page.dateboxtask[0].setPosition(480, 380);
    page.dateboxtask[0].setScale(0.8, 0.8);
    page.dateboxtask[1].setTexture(dateboxtexture);
    page.dateboxtask[1].setPosition(560, 380);
    page.dateboxtask[1].setScale(0.8, 0.8);
    page.dateboxtask[2].setTexture(dateboxtexture);
    page.dateboxtask[2].setPosition(640, 380);
    page.dateboxtask[2].setScale(1.2, 0.8);

    page.datetext.setFont(font1);
    page.datetext.setString("Date :");
    page.datetext.setCharacterSize(35);
    page.datetext.setPosition(375, 380);

    page.detailstext.setFont(font1);
    page.detailstext.setString("Details of the Task");
    page.detailstext.setCharacterSize(35);
    page.detailstext.setPosition(950, 450);

    page.detailsboxtask.setTexture(detailsboxtexture);
    page.detailsboxtask.setScale(1, 0.9);
    page.detailsboxtask.setPosition(380, 525);

    page.inputtextsearch2[0].setString(users[indexuser].tasks[taskindex].title);
    page.inputtextsearch2[1].setString(to_string(users[indexuser].tasks[taskindex].date.day));
    page.inputtextsearch2[2].setString(to_string(users[indexuser].tasks[taskindex].date.month));
    page.inputtextsearch2[3].setString(to_string(users[indexuser].tasks[taskindex].date.year));
    page.inputtextsearch2[4].setString(users[indexuser].tasks[taskindex].description);




    page.imptaskicon.setTexture(imptask);
    page.imptaskicon.setScale(0.13, 0.13);
    page.imptaskicon.setPosition(800 + 300 + 300 + 200 + 100 + 50, 280);

    page.donetaskicon.setTexture(donetask);
    page.donetaskicon.setScale(0.32, 0.32);
    page.donetaskicon.setPosition(700 + 300 + 300 + 200 + 100, 280);

    page.deletebuttonicon.setTexture(deletebutton);
    page.deletebuttonicon.setScale(0.13, 0.13);
    page.deletebuttonicon.setPosition(600 + 300 + 300 + 200 + 100 - 50, 280);


    ////////////////////////
    page.edit.setFont(font2);
    page.edit.setString("Edit");
    page.edit.setCharacterSize(35);
    page.edit.setPosition(1070, 760);

    page.editbutton.setTexture(ButtonTexture);
    page.editbutton.setScale(0.65, 0.9);
    page.editbutton.setPosition(1000, 750);

}
void drawsearchresultbox(userpage page) {
    window.draw(page.boxaddtask);
    window.draw(page.titleboxtask);
    window.draw(page.dateboxtask[0]);
    window.draw(page.dateboxtask[1]);
    window.draw(page.dateboxtask[2]);

    window.draw(page.titletext);
    window.draw(page.datetext);
    window.draw(page.detailsboxtask);
    window.draw(page.detailstext);
    window.draw(page.imptaskicon);
    window.draw(page.donetaskicon);
    window.draw(page.deletebuttonicon);

    for (int i = 0; i < 5; i++)
        window.draw(page.inputtextsearch2[i]);
    /////////////////////
    window.draw(page.editbutton);
    window.draw(page.edit);

}
void seteditbox(userpage& page, user users[sizee]) {

    page.boxaddtask.setTexture(FrameTexture);
    page.boxaddtask.setScale(0.62, 0.4);
    page.boxaddtask.setPosition(365, 250);

    page.titleboxtask.setTexture(titleboxtexture);
    page.titleboxtask.setPosition(450, 265);
    page.titleboxtask.setScale(1, 0.6);


    page.titletext.setFont(font1);
    page.titletext.setString("Title :");
    page.titletext.setCharacterSize(35);
    page.titletext.setPosition(375, 280);

    page.dateboxtask[0].setTexture(dateboxtexture);
    page.dateboxtask[0].setPosition(480, 380);
    page.dateboxtask[0].setScale(0.8, 0.8);
    page.dateboxtask[1].setTexture(dateboxtexture);
    page.dateboxtask[1].setPosition(560, 380);
    page.dateboxtask[1].setScale(0.8, 0.8);
    page.dateboxtask[2].setTexture(dateboxtexture);
    page.dateboxtask[2].setPosition(640, 380);
    page.dateboxtask[2].setScale(1.2, 0.8);

    page.datetext.setFont(font1);
    page.datetext.setString("Date :");
    page.datetext.setCharacterSize(35);
    page.datetext.setPosition(375, 380);

    page.detailstext.setFont(font1);
    page.detailstext.setString("Details of the Task");
    page.detailstext.setCharacterSize(35);
    page.detailstext.setPosition(950, 450);

    page.detailsboxtask.setTexture(detailsboxtexture);
    page.detailsboxtask.setScale(1, 0.9);
    page.detailsboxtask.setPosition(380, 525);

    page.inputtextsearch2[0].setString(users[indexuser].tasks[taskindex].title);
    page.inputtextsearch2[1].setString(to_string(users[indexuser].tasks[taskindex].date.day));
    page.inputtextsearch2[2].setString(to_string(users[indexuser].tasks[taskindex].date.month));
    page.inputtextsearch2[3].setString(to_string(users[indexuser].tasks[taskindex].date.year));
    page.inputtextsearch2[4].setString(users[indexuser].tasks[taskindex].description);




    page.imptaskicon.setTexture(imptask);
    page.imptaskicon.setScale(0.13, 0.13);
    page.imptaskicon.setPosition(800 + 300 + 300 + 200 + 100 + 50, 280);

    page.donetaskicon.setTexture(donetask);
    page.donetaskicon.setScale(0.32, 0.32);
    page.donetaskicon.setPosition(700 + 300 + 300 + 200 + 100, 280);

    page.deletebuttonicon.setTexture(deletebutton);
    page.deletebuttonicon.setScale(0.13, 0.13);
    page.deletebuttonicon.setPosition(600 + 300 + 300 + 200 + 100 - 50, 280);


    ////////////////////////


    page.editfail.setFont(font1);
    page.editfail.setString("edit fail");
    page.editfail.setFillColor(Color::Red);
    page.editfail.setCharacterSize(35);
    page.editfail.setPosition(1000, 700);


    page.editsucces.setFont(font1);
    page.editsucces.setString("edit succes");

    page.editsucces.setCharacterSize(35);
    page.editsucces.setPosition(1000, 700);

    page.editdonebutton.setTexture(ButtonTexture);
    page.editdonebutton.setScale(0.65, 0.9);
    page.editdonebutton.setPosition(1000, 750);


    page.editdone.setFont(font2);
    page.editdone.setString("done");
    page.editdone.setCharacterSize(35);
    page.editdone.setPosition(1070, 760);

}
void draweditbox(userpage page) {
    window.draw(page.boxaddtask);
    window.draw(page.titleboxtask);
    window.draw(page.dateboxtask[0]);
    window.draw(page.dateboxtask[1]);
    window.draw(page.dateboxtask[2]);

    window.draw(page.titletext);
    window.draw(page.datetext);
    window.draw(page.detailsboxtask);
    window.draw(page.detailstext);
    window.draw(page.imptaskicon);
    window.draw(page.donetaskicon);
    window.draw(page.deletebuttonicon);



    window.draw(page.editdonebutton);
    window.draw(page.editdone);
    for (int i = 0; i < 5; i++)
        window.draw(page.inputtextedit[i]);

}
void donetaskbox(userpage& page, user users[sizee], int task__[sizetask]) {
    setalltasksbox(page);
    setfirstboxoftask(page);
    setsecondboxoftask(page);
    setthirdboxoftask(page);
    setfourthboxoftask(page);
    setdonetaskbox(page, users, task__);
    int cntr = 0;
    for (int j = 0; j < tasksdraw; j++) {
        if (j == 0) {
            drawfirstboxoftask(page);
        }
        else if (j == 1) {
            drawsecondboxoftask(page);
        }
        else if (j == 2) {
            drawthirdboxoftask(page);
        }
        else if (j == 3) {
            drawfourthboxoftask(page);
        }
        for (int i = (j * 4) + j; i <= (j * 4) + 5 + cntr; i++) {
            window.draw(page2.inputtextdone[i]);
        }
        cntr++;
    }
}
void importantbox(userpage& page, user users[sizee], int task__[sizetask]) {
    setalltasksbox(page);
    setfirstboxoftask(page);
    setsecondboxoftask(page);
    setthirdboxoftask(page);
    setfourthboxoftask(page);
    setimportantbox(page, users, task__);
    int cntr = 0;
    for (int j = 0; j < tasksdraw; j++) {
        if (j == 0) {
            drawfirstboxoftask(page);
        }
        else if (j == 1) {
            drawsecondboxoftask(page);
        }
        else if (j == 2) {
            drawthirdboxoftask(page);
        }
        else if (j == 3) {
            drawfourthboxoftask(page);
        }
        for (int i = (j * 4) + j; i <= (j * 4) + 5 + cntr; i++) {
            window.draw(page2.inputtextimport[i]);
        }
        cntr++;
    }
}
void setimportantbox(userpage& page, user users[sizee], int task__[sizetask]) {
    int cntr = 0;
    for (int i = 0; i < tasksdraw; i++) {
        if (i == 0) {
            for (int k = 0; k <= 4; k++) {
                page2.inputtextimport[k].setFont(font1);
                page2.inputtextimport[k].setCharacterSize(30);
                if (k == 0) {
                    page2.inputtextimport[k].setString(users[indexuser].tasks[task__[i]].title);
                }
                else if (k == 1) {
                    page2.inputtextimport[k].setString(to_string(users[indexuser].tasks[task__[i]].date.day));
                }
                else if (k == 2) {
                    page2.inputtextimport[k].setString(to_string(users[indexuser].tasks[task__[i]].date.month));
                }
                else if (k == 3) {
                    page2.inputtextimport[k].setString(to_string(users[indexuser].tasks[task__[i]].date.year));
                }
                else if (k == 4) {
                    page2.inputtextimport[k].setString(users[indexuser].tasks[task__[i]].description);
                }
            }
        }
        else {
            int atta = 0;
            for (int k = (i * 4) + i; k <= (i * 4) + 5 + cntr; k++) {
                page2.inputtextimport[k].setFont(font1);
                page2.inputtextimport[k].setCharacterSize(30);
                if (atta == 0) {
                    atta++;
                    page2.inputtextimport[k].setString(users[indexuser].tasks[task__[i]].title);
                }
                else if (atta == 1) {
                    page2.inputtextimport[k].setString(to_string(users[indexuser].tasks[task__[i]].date.day));
                    atta++;
                }
                else if (atta == 2) {
                    page2.inputtextimport[k].setString(to_string(users[indexuser].tasks[task__[i]].date.month));
                    atta++;
                }
                else if (atta == 3) {
                    page2.inputtextimport[k].setString(to_string(users[indexuser].tasks[task__[i]].date.year));
                    atta++;
                }
                else if (atta == 4) {
                    page2.inputtextimport[k].setString(users[indexuser].tasks[task__[i]].description);
                    atta++;
                }
            }
            cntr++;
        }
    }
    int yti = 150;
    int y = 160;
    int ydesc = 220; // Initial y position
    int cntr1 = 0;
    for (int j = 0; j < tasksdraw; j++) {
        int atta1 = 0;
        for (int k = (j * 4) + j; k <= (j * 4) + 5 + cntr1; k++) {
            if (atta1 == 0) {
                page2.inputtextimport[k].setPosition(440, yti);
                atta1++;
            }
            else if (atta1 == 1) {
                page2.inputtextimport[k].setPosition(1305, y);
                atta1++;
            }
            else if (atta1 == 2) {
                page2.inputtextimport[k].setPosition(1385, y);
                atta1++;
            }
            else if (atta1 == 3) {
                page2.inputtextimport[k].setPosition(1465, y);
                atta1++;
            }
            else if (atta1 == 4) {
                page2.inputtextimport[k].setPosition(420, ydesc);
                atta1++;
            }
        }
        cntr1++;
        y += 225;
        yti += 225;
        ydesc += 225;
    }
}
void setdonetaskbox(userpage& page, user users[sizee], int task__[sizetask]) {
    int cntr = 0;
    for (int i = 0; i < tasksdraw; i++) {
        if (i == 0) {
            for (int k = 0; k <= 4; k++) {
                page2.inputtextdone[k].setFont(font1);
                page2.inputtextdone[k].setCharacterSize(30);
                if (k == 0) {
                    page2.inputtextdone[k].setString(users[indexuser].tasks[task__[i]].title);
                }
                else if (k == 1) {
                    page2.inputtextdone[k].setString(to_string(users[indexuser].tasks[task__[i]].date.day));
                }
                else if (k == 2) {
                    page2.inputtextdone[k].setString(to_string(users[indexuser].tasks[task__[i]].date.month));
                }
                else if (k == 3) {
                    page2.inputtextdone[k].setString(to_string(users[indexuser].tasks[task__[i]].date.year));
                }
                else if (k == 4) {
                    page2.inputtextdone[k].setString(users[indexuser].tasks[task__[i]].description);
                }
            }
        }
        else {
            int atta = 0;
            for (int k = (i * 4) + i; k <= (i * 4) + 5 + cntr; k++) {
                page2.inputtextdone[k].setFont(font1);
                page2.inputtextdone[k].setCharacterSize(30);
                if (atta == 0) {
                    atta++;
                    page2.inputtextdone[k].setString(users[indexuser].tasks[task__[i]].title);
                }
                else if (atta == 1) {
                    page2.inputtextdone[k].setString(to_string(users[indexuser].tasks[task__[i]].date.day));
                    atta++;
                }
                else if (atta == 2) {
                    page2.inputtextdone[k].setString(to_string(users[indexuser].tasks[task__[i]].date.month));
                    atta++;
                }
                else if (atta == 3) {
                    page2.inputtextdone[k].setString(to_string(users[indexuser].tasks[task__[i]].date.year));
                    atta++;
                }
                else if (atta == 4) {
                    page2.inputtextdone[k].setString(users[indexuser].tasks[task__[i]].description);
                    atta++;
                }
            }
            cntr++;
        }
    }
    int yti = 150;
    int y = 160;
    int ydesc = 220; // Initial y position
    int cntr1 = 0;
    for (int j = 0; j < tasksdraw; j++) {
        int atta1 = 0;
        for (int k = (j * 4) + j; k <= (j * 4) + 5 + cntr1; k++) {
            if (atta1 == 0) {
                page2.inputtextdone[k].setPosition(440, yti);
                atta1++;
            }
            else if (atta1 == 1) {
                page2.inputtextdone[k].setPosition(1305, y);
                atta1++;
            }
            else if (atta1 == 2) {
                page2.inputtextdone[k].setPosition(1385, y);
                atta1++;
            }
            else if (atta1 == 3) {
                page2.inputtextdone[k].setPosition(1465, y);
                atta1++;
            }
            else if (atta1 == 4) {
                page2.inputtextdone[k].setPosition(420, ydesc);
                atta1++;
            }
        }
        cntr1++;
        y += 225;
        yti += 225;
        ydesc += 225;
    }
}
void overduebox(userpage& page, user users[sizee], int task__[sizetask]) {
    setalltasksbox(page);
    setfirstboxoftask(page);
    setsecondboxoftask(page);
    setthirdboxoftask(page);
    setfourthboxoftask(page);
    setoverduebox(page, users, task__);
    int cntr = 0;
    for (int j = 0; j < tasksdraw; j++) {
        if (j == 0) {
            drawfirstboxoftask(page);
        }
        if (j == 1) {
            drawsecondboxoftask(page);
        }
        if (j == 2) {
            drawthirdboxoftask(page);
        }
        if (j == 3) {
            drawfourthboxoftask(page);
        }
        for (int i = (j * 4) + j; i <= (j * 4) + 5 + cntr; i++) {
            window.draw(page.inputtextoverdue[i]);
        }
        cntr++;
    }
}


void setoverduebox(userpage& page, user users[sizee], int task__[sizetask]) {
    int cntr = 0;
    for (int i = 0; i < tasksdraw; i++) {
        if (i == 0) {
            for (int k = 0; k <= 4; k++) {
                page.inputtextoverdue[k].setFont(font1);
                page.inputtextoverdue[k].setCharacterSize(30);
                if (k == 0) {
                    page.inputtextoverdue[k].setString(users[indexuser].tasks[task__[i]].title);
                }
                else if (k == 1) {
                    page.inputtextoverdue[k].setString(to_string(users[indexuser].tasks[task__[i]].date.day));
                }
                else if (k == 2) {
                    page.inputtextoverdue[k].setString(to_string(users[indexuser].tasks[task__[i]].date.month));
                }
                else if (k == 3) {
                    page.inputtextoverdue[k].setString(to_string(users[indexuser].tasks[task__[i]].date.year));
                }
                else if (k == 4) {
                    page.inputtextoverdue[k].setString(users[indexuser].tasks[task__[i]].description);
                }
            }
        }
        else {
            int atta = 0;
            for (int k = (i * 4) + i; k <= (i * 4) + 5 + cntr; k++) {
                page.inputtextoverdue[k].setFont(font1);
                page.inputtextoverdue[k].setCharacterSize(30);
                if (atta == 0) {
                    atta++;
                    page.inputtextoverdue[k].setString(users[indexuser].tasks[task__[i]].title);
                }
                else if (atta == 1) {
                    page.inputtextoverdue[k].setString(to_string(users[indexuser].tasks[task__[i]].date.day));
                    atta++;
                }
                else if (atta == 2) {
                    page.inputtextoverdue[k].setString(to_string(users[indexuser].tasks[task__[i]].date.month));
                    atta++;
                }
                else if (atta == 3) {
                    page.inputtextoverdue[k].setString(to_string(users[indexuser].tasks[task__[i]].date.year));
                    atta++;
                }
                else if (atta == 4) {
                    page.inputtextoverdue[k].setString(users[indexuser].tasks[task__[i]].description);
                    atta++;
                }
            }
            cntr++;
        }
    }
    // Positioning text elements
    // Initial x position
    int yti = 150;
    int y = 160;
    int ydesc = 220; // Initial y position
    int cntr1 = 0;
    for (int j = 0; j < tasksdraw; j++) {
        int atta1 = 0;
        for (int k = (j * 4) + j; k <= (j * 4) + 5 + cntr1; k++) {
            if (atta1 == 0) {
                page.inputtextoverdue[k].setPosition(440, yti);
                atta1++;
            }
            else if (atta1 == 1) {
                page.inputtextoverdue[k].setPosition(1305, y);
                atta1++;
            }
            else if (atta1 == 2) {
                page.inputtextoverdue[k].setPosition(1385, y);
                atta1++;
            }
            else if (atta1 == 3) {
                page.inputtextoverdue[k].setPosition(1465, y);
                atta1++;
            }
            else if (atta1 == 4) {
                page.inputtextoverdue[k].setPosition(420, ydesc);
                atta1++;
            }
        }
        cntr1++;
        y += 225;
        yti += 225;
        ydesc += 225;
    }
}
void mydaybox(userpage& page, user users[sizee], int& pageindex, int task__[sizetask]) {
    setalltasksbox(page);
    setfirstboxoftask(page);
    setsecondboxoftask(page);
    setthirdboxoftask(page);
    setfourthboxoftask(page);
    setmydaybox(page, users, task__);
    int cntr = 0;
    for (int j = 0; j < tasksdraw; j++) {
        if (j == 0) {
            drawfirstboxoftask(page);
        }
        else if (j == 1) {
            drawsecondboxoftask(page);
        }
        else if (j == 2) {
            drawthirdboxoftask(page);
        }
        else if (j == 3) {
            drawfourthboxoftask(page);
        }
        for (int i = (j * 4) + j; i <= (j * 4) + 5 + cntr; i++) {
            window.draw(page2.inputtextmyday[i]);
        }
        cntr++;
    }
}
void setmydaybox(userpage& page, user users[sizee], int task__[sizetask])
{
    int cntr = 0;
    for (int i = 0; i < tasksdraw; i++) {
        if (i == 0) {
            for (int k = 0; k <= 4; k++) {
                page2.inputtextmyday[k].setFont(font1);
                page2.inputtextmyday[k].setCharacterSize(30);
                if (k == 0) {
                    page2.inputtextmyday[k].setString(users[indexuser].tasks[task__[i]].title);
                }
                else if (k == 1) {
                    page2.inputtextmyday[k].setString(to_string(users[indexuser].tasks[task__[i]].date.day));
                }
                else if (k == 2) {
                    page2.inputtextmyday[k].setString(to_string(users[indexuser].tasks[task__[i]].date.month));
                }
                else if (k == 3) {
                    page2.inputtextmyday[k].setString(to_string(users[indexuser].tasks[task__[i]].date.year));
                }
                else if (k == 4) {
                    page2.inputtextmyday[k].setString(users[indexuser].tasks[task__[i]].description);
                }
            }
        }
        else {
            int atta = 0;
            for (int k = (i * 4) + i; k <= (i * 4) + 5 + cntr; k++) {
                page2.inputtextmyday[k].setFont(font1);
                page2.inputtextmyday[k].setCharacterSize(30);
                if (atta == 0) {
                    atta++;
                    page2.inputtextmyday[k].setString(users[indexuser].tasks[task__[i]].title);
                }
                else if (atta == 1) {
                    page2.inputtextmyday[k].setString(to_string(users[indexuser].tasks[task__[i]].date.day));
                    atta++;
                }
                else if (atta == 2) {
                    page2.inputtextmyday[k].setString(to_string(users[indexuser].tasks[task__[i]].date.month));
                    atta++;
                }
                else if (atta == 3) {
                    page2.inputtextmyday[k].setString(to_string(users[indexuser].tasks[task__[i]].date.year));
                    atta++;
                }
                else if (atta == 4) {
                    page2.inputtextmyday[k].setString(users[indexuser].tasks[task__[i]].description);
                    atta++;
                }
            }
            cntr++;
        }
    }
    int yti = 150;
    int y = 160;
    int ydesc = 220; // Initial y position
    int cntr1 = 0;
    for (int j = 0; j < tasksdraw; j++) {
        int atta1 = 0;
        for (int k = (j * 4) + j; k <= (j * 4) + 5 + cntr1; k++) {
            if (atta1 == 0) {
                page2.inputtextmyday[k].setPosition(440, yti);
                atta1++;
            }
            else if (atta1 == 1) {
                page2.inputtextmyday[k].setPosition(1305, y);
                atta1++;
            }
            else if (atta1 == 2) {
                page2.inputtextmyday[k].setPosition(1385, y);
                atta1++;
            }
            else if (atta1 == 3) {
                page2.inputtextmyday[k].setPosition(1465, y);
                atta1++;
            }
            else if (atta1 == 4) {
                page2.inputtextmyday[k].setPosition(420, ydesc);
                atta1++;
            }
        }
        cntr1++;
        y += 225;
        yti += 225;
        ydesc += 225;
    }
}

void colorbuttons(userpage& page) {
    if (mouserect.getGlobalBounds().intersects(page.editbutton.getGlobalBounds()))
    {
        page.edit.setFillColor(Color::Cyan);
    }
    else {
        page.edit.setFillColor(Color::White);
    }


    if (mouserect.getGlobalBounds().intersects(page.editdonebutton.getGlobalBounds()))
    {
        page.editdone.setFillColor(Color::Cyan);
    }
    else {
        page.editdone.setFillColor(Color::White);
    }




    if (mouserect.getGlobalBounds().intersects(page.button[5].getGlobalBounds()))
    {
        page.important.setFillColor(Color::Cyan);
    }
    else {
        page.important.setFillColor(Color::White);
    }
    if (mouserect.getGlobalBounds().intersects(page.button[0].getGlobalBounds()))
    {
        page.alltasks.setFillColor(Color::Cyan);
    }
    else {
        page.alltasks.setFillColor(Color::White);
    }
    if (mouserect.getGlobalBounds().intersects(page.button[4].getGlobalBounds()))
    {
        page.overdue.setFillColor(Color::Cyan);
    }
    else {
        page.overdue.setFillColor(Color::White);
    }
    if (mouserect.getGlobalBounds().intersects(page.button[3].getGlobalBounds()))
    {
        page.donetasks.setFillColor(Color::Cyan);
    }
    else {
        page.donetasks.setFillColor(Color::White);
    }
    if (mouserect.getGlobalBounds().intersects(page.button[1].getGlobalBounds()))
    {
        page.addtask.setFillColor(Color::Cyan);
    }
    else {
        page.addtask.setFillColor(Color::White);
    }
    if (mouserect.getGlobalBounds().intersects(page.button[2].getGlobalBounds()))
    {
        page.myday.setFillColor(Color::Cyan);
    }
    else {
        page.myday.setFillColor(Color::White);
    }
    if (mouserect.getGlobalBounds().intersects(page.button[6].getGlobalBounds()))
    {
        page.search.setFillColor(Color::Cyan);
    }
    else {
        page.search.setFillColor(Color::White);
    }
    if (mouserect.getGlobalBounds().intersects(page.addsprite.getGlobalBounds()))
    {
        page.addtext.setFillColor(Color::Cyan);
    }
    else {
        page.addtext.setFillColor(Color::White);
    } if (mouserect.getGlobalBounds().intersects(page.secsearchbutton.getGlobalBounds()))
    {
        page.secsearchbuttontext.setFillColor(Color::Cyan);
    }
    else {
        page.secsearchbuttontext.setFillColor(Color::White);
    }

}
void TexturesAndFonts()
{
    BackgroundTexture.loadFromFile("background.jpg");
    FrameTexture.loadFromFile("FrameTexture.png");
    ButtonTexture.loadFromFile("button.png");
    WritingBoxTexture.loadFromFile("textbox.png");
    pencil.loadFromFile("pencil.png");
    donetask.loadFromFile("donetask.jpg");
    imptask.loadFromFile("fav.jpg");
    font1.loadFromFile("font.ttf");
    font2.loadFromFile("berlinsans.ttf");
    font3.loadFromFile("Britanica Bold.ttf");
    font4.loadFromFile("Rocket.otf");
    deletebutton.loadFromFile("delete.png");
    detailsboxtexture.loadFromFile("frametask.png");
    dateboxtexture.loadFromFile("numbersearch.png");
    titleboxtexture.loadFromFile("titletask.png");
    numbersearch.loadFromFile("numbersearch.png");
    leftandrightbutton.loadFromFile("leftandrightbutton.png");
}// function to import font and images from files

//////////////////////////////////////userpage functions//////////////////////////

int add_task(user users[sizee], string title, int day, int month, int year, string discription) {

    if (taskcount < sizetask) {

        users[indexuser].tasks[taskcount].title = title;


        users[indexuser].tasks[taskcount].date.day = day;



        users[indexuser].tasks[taskcount].date.month = month;



        users[indexuser].tasks[taskcount].date.year = year;


        users[indexuser].tasks[taskcount].description = discription;






        taskcount++;
        users[indexuser].tasks[taskcount - 1].numberoftask = taskcount;

        return 1;

    }
    else {

        return 0;
    }
}

void delete_tasks(user users[sizee]) {




    for (int j = taskindex; j < taskcount; j++) {
        if (j == taskcount - 1) {
            users[indexuser].tasks[j].description = "";
            users[indexuser].tasks[j].title = "";
            users[indexuser].tasks[j].date.day = 0;
            users[indexuser].tasks[j].date.month = 0;
            users[indexuser].tasks[j].date.year = 0;
            users[indexuser].tasks[j].done = false;
        }
        else {
            users[indexuser].tasks[j].description = users[indexuser].tasks[j + 1].description;
            users[indexuser].tasks[j].title = users[indexuser].tasks[j + 1].title;
            users[indexuser].tasks[j].date.day = users[indexuser].tasks[j + 1].date.day;
            users[indexuser].tasks[j].date.month = users[indexuser].tasks[j + 1].date.month;
            users[indexuser].tasks[j].date.month = users[indexuser].tasks[j + 1].date.year;
            users[indexuser].tasks[j].title = users[indexuser].tasks[j + 1].title;
        }
    }

    taskcount--;


}
void important(user users[sizee]) {





    users[indexuser].tasks[taskindex].important = true;




}
void done(user users[sizee]) {





    users[indexuser].tasks[taskindex].done = true;




}
Date getCurrentDate() {
    Date date;
    time_t systemTime;
    struct tm currentTime;

    // Get the current system time
    if (time(&systemTime) == -1) {
        // Handle error if time function fails
        date.day = -1;
        date.month = -1;
        date.year = -1;
        return date;
    }

    // Convert the current time to local time safely
    if (localtime_s(&currentTime, &systemTime) != 0) {
        // Handle error if localtime_s function fails
        date.day = -1;
        date.month = -1;
        date.year = -1;
        return date;
    }

    // Extract day, month, and year components from the tm structure
    date.day = currentTime.tm_mday;
    date.month = currentTime.tm_mon + 1;    // tm_mon is zero-based
    date.year = currentTime.tm_year + 1900; // tm_year is years since 1900
    return date;
}
void get_overdue_tasks(user users[sizee], int task__[sizetask]) {

    Date currentDate = getCurrentDate();
    int j = 0;
    for (int i = 0; i < taskcount; i++) {
        bool found = 0;
        if (users[indexuser].tasks[i].done == true) {
            found = 1;
        }
        else if (users[indexuser].tasks[i].date.year < currentDate.year or
            (users[indexuser].tasks[i].date.year == currentDate.year and
                (users[indexuser].tasks[i].date.month < currentDate.month or
                    (users[indexuser].tasks[i].date.month == currentDate.month and
                        users[indexuser].tasks[i].date.day < currentDate.day)))) {
            task__[j] = i;
            j++;
            tasksdraw++;
        }
    }
}
void displaydonetasks(user users[], int task__[sizetask]) {
    int j = 0;
    for (int i = 0; i < taskcount; i++) {
        if (users[indexuser].tasks[i].done) {
            task__[j] = i;
            j++;
            tasksdraw++;
        }
    }
}
void displayimporttasks(user users[], int task__[sizetask]) {
    int j = 0;
    for (int i = 0; i < taskcount; i++) {
        if (users[indexuser].tasks[i].important) {
            task__[j] = i;
            j++;
            tasksdraw++;
        }
    }
}
void displaytasksfordueday(user users[sizee], int task__[sizetask]) {
    Date currentDate = getCurrentDate();
    int j = 0;
    for (int i = 0; i < taskcount; i++) {
        bool found = 0;
        if (users[indexuser].tasks[i].done == true) {
            found = 1;
        }
        else if (currentDate.day == users[indexuser].tasks[i].date.day &&
            currentDate.month == users[indexuser].tasks[i].date.month &&
            currentDate.year == users[indexuser].tasks[i].date.year) {
            task__[j] = i;
            j++;
            tasksdraw++;
        }
    }

}
int search(user users[sizee], string search) {


    int strlength = search.length();
    for (int i = 0; i < strlength; i++) {
        search[i] = tolower(search[i]);
    }
    bool found = false;
    for (int i = 0; i < taskcount; i++) {
        int strlength = users[indexuser].tasks[i].title.length();
        /* for (int j = 0; j < strlength; j++) {
            users[indexuser].tasks[i].title = tolower(users[indexuser].tasks[i].title);
         }*/
        if (users[indexuser].tasks[i].title == search) {

            return i;

        }
    }
    if (found == false)
        return -1;
}
int searchnum(user users[sizee], int search) {


    for (int i = 0; i < taskcount; i++) {

        if (users[indexuser].tasks[i].numberoftask == search) {

            return i;
        }
    }

    return -1;
}
int searchdate(user users[sizee], int day, int month, int year) {

    bool found = false;
    for (int i = 0; i < taskcount; i++) {
        if (users[indexuser].tasks[i].date.day == day &&
            users[indexuser].tasks[i].date.month == month &&
            users[indexuser].tasks[i].date.year == year) {
            return i;
        }
    }
    if (found == false)
        return -1;
}
//////////////////////////file//////////////////// 
void write(user users[sizee])
{
    ofstream out("userdata.txt", ios::trunc);
    if (!out)
    {
        cout << "file not found";
        return;
    }
    for (int i = 0; i < totalusers; i++) {
        out << users[i].email << " " << users[i].password << " " << users[i].username;
    }

    out.close();
}

void read(user users[sizee])
{
    fstream in("userdata.txt", ios::in);
    if (!in)
    {
        cout << "file not found";
        return;
    }
    for (int i = 0; !in.eof(); i++) {
        in >> users[i].email >> users[i].password >> users[i].username;
        totalusers++;
    }
    in.close();
}