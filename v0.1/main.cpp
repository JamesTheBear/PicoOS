#include <string>
#include <cstdio>
#include <filesystem>
#include "lua.hpp"
#include "ledit.h"
using namespace std;
//This function is for creating the folders necessary for the commands/default apps to run. The file structure is intentionally
//keeping the apps, text files and system apps separated.  This also generates the LEdit program so you can write scripts.
void setupDisk() {
    filesystem::create_directories("disk/system");
    filesystem::create_directories("disk/apps");
    filesystem::create_directories("disk/files");
    if (!filesystem::exists("disk/system/edit.lua")) {
        FILE* file = fopen("disk/system/edit.lua", "w");
        if (file != nullptr) {
            fputs(leditCode, file);
            fclose(file);
        }
    }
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
    printf("System: Pico2\nOS Name: PicoOS\nOS Version: V0.1\n");
}
//I thought about potentially adding user logins later - for now though, this is here.
void showUser() {
    printf("User: Token\n");
}
//This function lets you see what's in your current folder.
//The %s acts as a marker - that's where the item.path.... will be placed in the printed string, with a new line added.
//The & before item means to use the variable passed into it, rather than a local copy of that variable.
void listFiles(string folder) {
    if (filesystem::is_directory(folder)) {
        for (const auto& item:filesystem::directory_iterator(folder)) {
            printf("%s\n", item.path().filename().string().c_str());
        }
    }
    else {
        printf("Folder does not exist.\n");
    }
}
//This just takes the already split current folder and desired folder and replaces the current folder string with the currentfolder/desiredfolder
//After checking the new folder exists. It also checks incase .. was passed and lets you
//go back as far as the main disk folder.
void changeFolder(string& currentFolder, string dir) {
    if (dir == "..") {
        if (currentFolder != "disk") {
            currentFolder = currentFolder.substr(0, currentFolder.rfind("/"));
        }
    } else if (dir.find("..") != string::npos) {
        printf("Invalid folder.\n");
    } else if (filesystem::is_directory(currentFolder + "/" + dir)) {
        currentFolder += "/" + dir;
    } else {
        printf("Folder does not exist.\n");
    }
}
//This just clears the screen - this doesn't work in my editor but should on the real thing.
void clearScreen() {
    printf("\033[2J\033[H");
}
//This runs an app from the apps folder. Each app gets its own instance of Lua and this gets closed when the app finishes.
//This is to avoid having what the first app used in memory afterwards, otherwise there would be eventually be no memory left.
void runApp(string appPath) {
    lua_State* appL = luaL_newstate();
    luaL_openlibs(appL);
    if (luaL_dofile(appL, appPath.c_str()) != LUA_OK) {
        printf("%s\n", lua_tostring(appL, -1));
        lua_pop(appL, 1);
    }
    lua_close(appL);
}
//This is just reading the command entered in the prompt. It reads each position in the entered prompt and checks for \n or \r
//which are return key presses.
//If the character is a return key press, it then returns what came before back as a completed string.
string readCommand() {
    string command;
    while (true) {
        int c = getchar();
        if (c == '\n' || c == '\r') {
            break;
        }
        command += c;
    }
    return command;
}
//This is the main loop of the OS. There is some startup, and then a simple if else chain to control each entered command.
int main() {
    //First we start an instance of Lua so that Lua commands can be run from the terminal.
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    //Next we run the startup. This is needed for first run and should rebuild any needed folders if they are removed.
    setupDisk();
    string currentFolder = "disk";
    printf("PicoOS V0.1\nType help for info.\n");
    while (true) {
        printf("%s > ",currentFolder.c_str());
        fflush(stdout);
        string command = readCommand();
        if (command == "help") {
            showHelp();
        } else if (command == "cls") {
            clearScreen();
        }else if (command == "edit"){
            string appName = "edit";
            printf("Running %s ...\n", appName.c_str());
            string appPath = "disk/system/" + appName + ".lua";
            runApp(appPath);
        }else if (command == "user") {
            showUser();
        } else if (command == "info") {
            showInfo();
        } else if (command == "list") {
            listFiles(currentFolder);
        } else if (command == "exit") {
            printf("Exiting...\n");
            break;
        } else if (command.empty()){
            continue;
        }else if (command.substr(0,3) == "cd "){
            string dir = command.substr(3);
            changeFolder(currentFolder, dir);
        }else if (command.substr(0,4) == "run ") {
            //This is a slightly different command. This splits the entered command into two segments,
            //the run command and the app name - then searches the app folder for that app and runs it.
            string appName = command.substr(4);
            printf("Running %s ...\n", appName.c_str());
            string appPath = "disk/apps/" + appName + ".lua";
            runApp(appPath);
        }else {
            //This last one just tries to run any unrecognised commands through the background Lua instance
            //so you can run Lua commands directly from the command line.
            if (luaL_dostring(L, command.c_str()) != LUA_OK) {
                printf("%s\n", lua_tostring(L, -1));
                lua_pop(L, 1);
            }
        }

    }
}
