#include <string>
#include <cstdio>
#include <filesystem>
#include "lua.hpp"
#include "ledit.h"
using namespace std;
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
void showInfo() {
    printf("System: Pico2\nOS Name: PicoOS\nOS Version: V0.1\n");
}
void showUser() {
    printf("User: Token\n");
}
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
void clearScreen() {
    printf("\033[2J\033[H");
}
void runApp(string appPath) {
    lua_State* appL = luaL_newstate();
    luaL_openlibs(appL);
    if (luaL_dofile(appL, appPath.c_str()) != LUA_OK) {
        printf("%s\n", lua_tostring(appL, -1));
        lua_pop(appL, 1);
    }
    lua_close(appL);
}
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
int main() {
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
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
            string appName = command.substr(4);
            printf("Running %s ...\n", appName.c_str());
            string appPath = "disk/apps/" + appName + ".lua";
            runApp(appPath);
        }else {
            if (luaL_dostring(L, command.c_str()) != LUA_OK) {
                printf("%s\n", lua_tostring(L, -1));
                lua_pop(L, 1);
            }
        }

    }
}
