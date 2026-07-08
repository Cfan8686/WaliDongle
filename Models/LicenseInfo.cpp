#include "LicenseInfo.h"

// Mock implementation of Base64 serialization
QString LicenseInfo::serialize() const {
    return QString("SN:%1;EXP:%2;MASK:%3")
            .arg(hardwareSN)
            .arg(expireUtcTime)
            .arg(moduleMask);
}

// Mock implementation of Base64 deserialization
LicenseInfo LicenseInfo::deserialize(const QString& base64Data) {
    LicenseInfo info;

    int snPos = base64Data.indexOf("SN:");
    int expPos = base64Data.indexOf(";EXP:");
    int maskPos = base64Data.indexOf(";MASK:");

    if (snPos != -1 && expPos != -1 && maskPos != -1) {
        info.hardwareSN = base64Data.mid(snPos + 3, expPos - (snPos + 3));
        info.expireUtcTime = base64Data.mid(expPos + 5, maskPos - (expPos + 5)).toLongLong();
        info.moduleMask = base64Data.mid(maskPos + 6).toUInt();
    }
    return info;
}