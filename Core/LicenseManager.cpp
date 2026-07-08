#include "LicenseManager.h"
#include "Helper.h"
#include <QDateTime>

LicenseManager::LicenseManager() : remainingHours(0) {}

VerificationResult LicenseManager::verifyLicense() {
    // 1. Detect USB Dongle
    if (!Helper::openDongle()) {
        return VerificationResult::DONGLE_NOT_FOUND;
    }

    // 2. Read actual hardware SN
    QString actualSN = Helper::readHardwareSN("USER_PWD");
    if (actualSN.isEmpty()) {
        Helper::closeDongle();
        return VerificationResult::DONGLE_NOT_FOUND;
    }

    // 3. Read EEPROM
    QString eepromData = Helper::readEEPROM();
    if (eepromData.isEmpty()) {
        Helper::closeDongle();
        return VerificationResult::NOT_ACTIVATED;
    }

    // 4. Deserialize License
    currentLicense = LicenseInfo::deserialize(eepromData);

    // 5. Anti-clone validation
    if (currentLicense.hardwareSN != actualSN) {
        Helper::closeDongle();
        return VerificationResult::CLONE_DETECTED;
    }

    // 6. Check Hardware Timer
    refreshRemainingHours();
    if (remainingHours <= 0) {
        Helper::closeDongle();
        return VerificationResult::TIME_EXPIRED;
    }

    // 7. Fallback System Time Check
    qint64 now = QDateTime::currentSecsSinceEpoch();
    if (currentLicense.expireUtcTime > 0 && now > currentLicense.expireUtcTime) {
        Helper::closeDongle();
        return VerificationResult::SYSTEM_TIME_EXPIRED_FALLBACK;
    }

    Helper::closeDongle();
    return VerificationResult::SUCCESS;
}

int LicenseManager::getRemainingHours() const {
    return remainingHours;
}

void LicenseManager::refreshRemainingHours() {
    remainingHours = Helper::readHardwareRemainingHours();
}

bool LicenseManager::hasModulePermission(quint32 targetModuleMask) const {
    return (currentLicense.moduleMask & targetModuleMask) == targetModuleMask;
}

bool LicenseManager::applyNewLicense(const QString& serializedLicense, int totalHours) {
    if (!Helper::openDongle()) return false;

    if (!Helper::verifyAdminPassword("ADMINPWD")) {
        Helper::closeDongle();
        return false;
    }

    bool success = true;
    success &= Helper::writeEEPROM(serializedLicense);
    success &= Helper::writeHardwareTotalHours(totalHours);

    Helper::closeDongle();
    return success;
}