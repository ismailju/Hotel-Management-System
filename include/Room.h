#ifndef ROOM_H
#define ROOM_H

#include <string>
#include <fstream>
using namespace std;

class Room {
private:
    int roomNumber;
    string roomType;
    double pricePerNight;
    bool isAvailable;
    string amenities;
    int capacity;

public:
    // Constructors
    Room();
    Room(int roomNum, string type, double price, int cap, string amenities);
    
    // Basic operations
    void bookRoom();
    void checkoutRoom();
    void displayRoomInfo() const;
    
    // Getters
    int getRoomNumber() const;
    string getRoomType() const;
    double getPricePerNight() const;
    bool getAvailability() const;
    int getCapacity() const;
    string getAmenities() const;
    
    // Setters
    void setAvailability(bool available);
    void setPricePerNight(double price);
    
    // File operations
    void writeToFile(ofstream& file) const;
    void readFromFile(ifstream& file);
};

#endif
