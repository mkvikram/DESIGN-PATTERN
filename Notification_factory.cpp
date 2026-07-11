#include <iostream>
#include <string>
using namespace std;

// Base Class: Ek generic Notification ka naxsha
class Notification {
public:
    virtual void send() = 0;
    virtual ~Notification() {}
};

// Product 1: Simple Text wala notification
class TextNotification : public Notification {
public:
    void send() override { cout << "💬 [SMS/Text Style] Notification sent: 'Rahul sent you a message!'" << endl; }
};

// Product 2: Photo/Video wala notification
class MediaNotification : public Notification {
public:
    void send() override { cout << "🖼️ [Media Style] Notification sent with Thumbnail: 'Suresh liked your PHOTO!'" << endl; }
};
/*
🏭 The Factory: The Notification Center
Ye hai hamari central class jo decide karegi ki kis tarah ka notification object ready karna hai.
C++*/


class NotificationFactory {
public:
    static Notification* createNotification(string notifType) {
        if (notifType == "TEXT") {
            return new TextNotification(); // RAM mein fresh Text Notif bana
        } 
        else if (notifType == "MEDIA") {
            return new MediaNotification(); // RAM mein fresh Media Notif bana
        }
        return nullptr;
    }
};
/*
🕵️‍♂️ Alag-Alag Screens Se Same Factory Ka Live Trace
Ab dekho, app mein alag-alag developers alag-alag pages par kaam kar rahe hain, par sabhi isi ek central factory ka use karenge.
1. ChatScreen.cpp (Ramesh ka code - Chat notification)
Jab koi chat aayegi, toh Ramesh ne bina kisi jhanjhat ke seedha Factory ko call kiya:
C++*/

void onNewMessage() {
    cout << "[💬 Chat Screen] Naya message aaya..." << endl;

    // Single line code: Factory se ready-made notification ka pointer manga
    Notification* notif = NotificationFactory::createNotification("TEXT");

    if (notif != nullptr) {
        notif->send(); // Output: Notification sent: 'Rahul sent you a message!'
    }
    delete notif;
}
/*2. PostScreen.cpp (Suresh ka code - Like/Comment notification)
Ab Suresh photo waale page par code likh raha hai. Jab koi photo like karega, toh Suresh ko bhi koi ganda if-else likhne ki zaroorat nahi hai. Wo bhi chupchap usi central NotificationFactory ko call karega:
C++
*/
void onPhotoLiked() {
    cout << "[🖼️ Post Screen] Kisi ne photo like ki..." << endl;

    // Suresh ne bhi bina tension liye same factory ko order diya
    Notification* notif = NotificationFactory::createNotification("MEDIA");

    if (notif != nullptr) {
        notif->send(); // Output: Notification sent with Thumbnail...
    }
    delete notif;
}
