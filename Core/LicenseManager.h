#ifndef LICENSEMANAGER_H
#define LICENSEMANAGER_H

#include "../Models/LicenseInfo.h"
#include <QString>

enum class VerificationResult {
    SUCCESS,
    DONGLE_NOT_FOUND,
    CLONE_DETECTED,
    TIME_EXPIRED,
    SYSTEM_TIME_EXPIRED_FALLBACK,
    NOT_ACTIVATED
};

class LicenseManager {
private:
    LicenseInfo currentLicense;
    int remainingHours;

public:
    LicenseManager();

    // Core validation flow (runs on software startup)
    VerificationResult verifyLicense();

    // Hardware timer interactions
    int getRemainingHours() const;
    void refreshRemainingHours();

    // Module permission check
    bool hasModulePermission(quint32 targetModuleMask) const;

    // Activation & Renewal helpers
    bool applyNewLicense(const QString& serializedLicense, int totalHours);
};

#endif // LICENSEMANAGER_H