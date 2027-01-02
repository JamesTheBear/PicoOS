#include <stdio.h>
#include "pico/stdlib.h"
#include <string>
#include "lua.hpp"
using namespace std;


//Lua can delete and rename files, but the Pico has no storage yet. These just say "that failed" until storage control is added.
extern "C" int _unlink(const char*) { return -1; }
extern "C" int _link(const char*, const char*) { return -1; }

//This is just reading the command entered in the prompt. It reads each position in the entered prompt and checks for \n or \r
//which are return key presses.
//If the character is a return key press, it then returns what came before back as a completed string.
//This also updates the screen that will exist - otherwise none of what is typed will be displayed.
string readCommand() {
    string command;
    while (true) {
        int c = getchar();
        if (c == '\n' || c == '\r') {
            printf("\n");
            break;
        }else if (c == '\b' || c == 127){
            if (command != ""){
                command.pop_back();
                printf("\b \b");
                fflush(stdout);
            }
            continue;
        }
        putchar(c);
        fflush(stdout);
        command += c;
    }
    return command;
}
//As I haven't yet created a GUI or "user friendly" interface, this function is here to provide built in commands to the user.
void showHelp() {
    printf("\nPicoOS is a lightweight operating system designed for the Pico platform. Its purpose is to bring an 80s spin to modern hardware and to mimic the limitations of the time. "
           "The focus here is being optimized.\n"
           "It comes with a built-in Lua interpreter and a text editor where you can write scripts to run on your system.\n\n"
           "cls              <   Clear the screen\n"
           "list             <   Lists files.\n"
           "cd               <   Navigate between files. Use cd .. to go up the tree.\n"
           "user             <   Lists user info.\n"
           "info             <   Lists information about this system.\n"
           "edit             <   Launches LEdit text/script editor.\n"
           "run [App Name]   <   Runs an app.\n"
           "exit             <   Exits the system.\n");
}
//Honestly, I just took inspiration here from Neofetch and wanted to add something similar.
//This is just a placeholder until I get a screen and can see how something would display on it.
void showInfo() {
    printf("System: Pico2\nOS Name: PicoOS\nOS Version: V0.2\n");
}
//I thought about potentially adding user logins later - for now though, this is here.
void showUser() {
    printf("User: Token\n");
}
//This just clears the screen - this doesn't work in my editor but should on the real thing.
void clearScreen() {
    printf("\033[2J\033[H");
}
int main(){
    //Initialise the pico - this also checks for USB connection.
    stdio_init_all();
    while (!stdio_usb_connected()) {
    sleep_ms(100);
    }
  // This starts the Lua instance.
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
  // Standard loop as main file.
    printf("PicoOS V0.2\nType help for info.\n");
    while (true) {
        printf("> ");
        fflush(stdout);
        string command = readCommand();
        if (command == "help") {
            showHelp();
        } else if (command == "cls") {
            clearScreen();
        } else if (command == "user") {
            showUser();
        } else if (command == "info") {
            showInfo();
        } else if (command.empty()){
            continue;
        }else {
            if (luaL_dostring(L, command.c_str()) != LUA_OK) {
                printf("%s\n", lua_tostring(L, -1));
                lua_pop(L, 1);
            }   
        }    
    }
}    
