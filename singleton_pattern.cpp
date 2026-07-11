#include <iostream>
#include <string>

using namespace std;

// -------------------------------------------------------------------
// 🌍 SINGLETON CLASS: Hamari App ki Central Settings Repository
// -------------------------------------------------------------------
class ThemeSettings {
private:
    static ThemeSettings* instance; // RAM mein ek hi pointer banega iska
    bool isDarkMode;                // Ye hai wo Sach (Data) jo sabko chahiye

    // Constructor private kiya taaki koi 'new ThemeSettings()' na kar sake
    ThemeSettings() {
        isDarkMode = false; // Shuruat mein Light Mode rahega
    }

public:
    // Global Access Point: Isi se sabko remote milega
    static ThemeSettings* getInstance() {
        if (instance == nullptr) {
            instance = new ThemeSettings(); // Pehli baar mein real object banega RAM mein
        }
        return instance; // Agli baar se purana wala hi address return hoga
    }

    // Setter: Dark mode badalne ke liye
    void setDarkMode(bool status) {
        isDarkMode = status;
    }

    // Getter: Dark mode check karne ke liye
    string getThemeName() {
        return isDarkMode ? "DARK (🌑)" : "LIGHT (☀️)";
    }
};

// Global static pointer ko memory allot ho rahi hai (Initially points to nothing)
ThemeSettings* ThemeSettings::instance = nullptr;


// -------------------------------------------------------------------
// 📱 APP SCREENS (Alag-Alag Pages jo ek hi Sach ko dekhenge)
// -------------------------------------------------------------------

class HomeScreen {
public:
    void render() {
        // Home Screen ne apna remote mangwaya Settings ka
        ThemeSettings* homeRemote = ThemeSettings::getInstance();
        cout << "[🏠 Home Screen] rendering in theme: " << homeRemote->getThemeName() << endl;
    }
};

class webScreen {
public:
    void render() {
        // Home Screen ne apna remote mangwaya Settings ka
        ThemeSettings* homeRemote = ThemeSettings::getInstance();
        cout << "[🏠 web Screen] rendering in theme: " << homeRemote->getThemeName() << endl;
    }
};

class SettingsScreen {
public:
    void toggleTheme(bool status) {
        // Settings Screen ne remote pakda aur setting change kar di!
        ThemeSettings* settingsRemote = ThemeSettings::getInstance();
        settingsRemote->setDarkMode(status);
        cout << "[⚙️ Settings Screen] User ne theme toggle kar di!" << endl;
    }
};


// -------------------------------------------------------------------
// 🏎️ MAIN RUNTIME (Yahan chalega asli khel)
// -------------------------------------------------------------------
int main() {
    // 1. App khuli, sabse pehle Home Screen render hui
    HomeScreen home;
    home.render(); // Output: LIGHT (☀️)
    cout << "--------------------------------------------" << endl;

    // 2. User gaya Settings page par aur usne Dark Mode 'ON' (true) kar diya
    SettingsScreen settings;
    settings.toggleTheme(false); 
    cout << "--------------------------------------------" << endl;

    // 3. User wapas Home Screen par aaya
    // Ab dhyan se dekho! Home Screen ne khud koi setting change nahi ki, 
    // par use automatic badla hua sach (Dark Mode) milega!
    home.render(); // Output: DARK (🌑)
    webScreen webx;
    webx.render();

    return 0;
}
