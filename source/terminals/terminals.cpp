#include <cstdlib> //for executing commands
#include <string> //general string stuff
using namespace std;

void newTerminal(string flag) {
    //works in my linux with alacritty
    system(("alacritty -e ./impulsesurf.exe " + flag + " &").c_str());

    //TODO https://github.com/Pathoschild/SMAPI/blob/ab34b6142dcd04e629012a1c30d37bc9c7e5df5e/src/SMAPI.Installer/assets/unix-launcher.sh#L95-L147
    //use that instead of this
}