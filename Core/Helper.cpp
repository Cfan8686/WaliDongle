#include "Helper.h"

// Mock implementation of WaliDongle.dll wrapper

static bool isDongleOpen = false;
static QString mockEepromData = "";
static int mockRemainingHours = 0;

bool Helper::openDongle() {
    isDongleOpen = true;
    return true;
}

void Helper::closeDongle() {
    isDongleOpen = false;
}

QString Helper::readHardwareSN(const QString& userPassword) {
    if (!isDongleOpen || userPassword != "USER_PWD") return "";
    return "SN12345678"; // Mock SN
}

bool Helper::verifyAdminPassword(const QString& adminPassword) {
    return isDongleOpen && adminPassword == "ADMINPWD";
}

QString Helper::readEEPROM() {
    if (!isDongleOpen) return "";
    return mockEepromData;
}

bool Helper::writeEEPROM(const QString& data) {
    if (!isDongleOpen) return false;
    mockEepromData = data;
    return true;
}

int Helper::readHardwareRemainingHours() {
    if (!isDongleOpen) return 0;
    return mockRemainingHours;
}

bool Helper::writeHardwareTotalHours(int hours) {
    if (!isDongleOpen) return false;
    mockRemainingHours = hours; // For mock purposes, total hours becomes remaining
    return true;
}

bool Helper::calibrateHardwareTime(qint64 standardUtcTime) {
    if (!isDongleOpen) return false;
    // Mock calibration
    return true;
}