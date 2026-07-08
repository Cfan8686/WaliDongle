#ifndef HELPER_H
#define HELPER_H

#include <QString>

// Encapsulates the native WaliDongle.dll API
class Helper {
public:
    // Open/Close Dongle
    static bool openDongle();
    static void closeDongle();

    // Read hardware SN
    static QString readHardwareSN(const QString& userPassword);

    // Password verification
    static bool verifyAdminPassword(const QString& adminPassword);

    // Read/Write EEPROM (256 bytes)
    static QString readEEPROM();
    static bool writeEEPROM(const QString& data);

    // Hardware Timer Operations
    static int readHardwareRemainingHours();
    static bool writeHardwareTotalHours(int hours);
    static bool calibrateHardwareTime(qint64 standardUtcTime);
};

#endif // HELPER_H