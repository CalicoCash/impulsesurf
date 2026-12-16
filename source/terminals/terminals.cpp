#include <cstdlib> //for executing commands
#include <string> //general string stuff
using namespace std;

void newTerminal(string flag) {
    //works in my linux with alacritty
    system(("alacritty -e ./impulsesurf.exe " + flag + " &").c_str());
}