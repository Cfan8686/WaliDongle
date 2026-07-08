#ifndef LICENSEINFO_H
#define LICENSEINFO_H

#include <QString>
#include <cstdint>

class LicenseInfo {
public:
    QString hardwareSN;
    qint64 expireUtcTime;
    quint32 moduleMask;

    LicenseInfo() : expireUtcTime(0), moduleMask(0) {}
    LicenseInfo(const QString& sn, qint64 expireTime, quint32 mask)
        : hardwareSN(sn), expireUtcTime(expireTime), moduleMask(mask) {}

    // Serialize to Base64 (mock)
    QString serialize() const;

    // Deserialize from Base64 (mock)
    static LicenseInfo deserialize(const QString& base64Data);
};

#endif // LICENSEINFO_H