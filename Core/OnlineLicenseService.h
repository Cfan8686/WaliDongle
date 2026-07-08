#ifndef ONLINELICENSESERVICE_H
#define ONLINELICENSESERVICE_H

#include <QString>
#include <QJsonObject>

// Represents the payload returned from the Cloud API
struct LicensePayload {
    bool success;
    QString errorMessage;
    QString rsaEncryptedData;
    qint64 standardUtcTime;
    int totalHours;

    LicensePayload() : success(false), standardUtcTime(0), totalHours(0) {}
};

class OnlineLicenseService {
public:
    OnlineLicenseService(const QString& baseUrl);

    // 1. Online Activation
    LicensePayload activate(const QString& sn, const QString& activationCode, const QString& hardwareFingerprint);

    // 2. Online Renewal
    LicensePayload renew(const QString& sn, const QString& renewalCode);

    // 3. Time Calibration
    LicensePayload calibrateTime(const QString& sn);

    // Verifies RSA signature of the payload (Mock implementation)
    bool verifySignature(const QString& data, const QString& signature);

private:
    QString apiBaseUrl;

    // Mock HTTP POST returning JSON object
    QJsonObject mockHttpPost(const QString& endpoint, const QJsonObject& jsonBody);
};

#endif // ONLINELICENSESERVICE_H