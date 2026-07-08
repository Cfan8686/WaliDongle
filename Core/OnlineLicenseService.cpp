#include "OnlineLicenseService.h"

OnlineLicenseService::OnlineLicenseService(const QString& baseUrl) : apiBaseUrl(baseUrl) {}

QJsonObject OnlineLicenseService::mockHttpPost(const QString& endpoint, const QJsonObject& jsonBody) {
    // Mocking HTTP response based on endpoint
    QJsonObject response;
    if (endpoint == "/api/license/active") {
        response["success"] = true;
        response["rsaEncryptedData"] = "MOCK_RSA_DATA";
        response["standardUtcTime"] = 1700000000LL;
        response["totalHours"] = 8760;
    } else if (endpoint == "/api/license/renew") {
        response["success"] = true;
        response["rsaEncryptedData"] = "MOCK_RSA_DATA_RENEW";
        response["standardUtcTime"] = 1700000000LL;
        response["totalHours"] = 1000;
    } else if (endpoint == "/api/time/calibrate") {
        response["success"] = true;
        response["standardUtcTime"] = 1700000000LL;
    } else {
        response["success"] = false;
        response["errorMessage"] = "404 Not Found";
    }
    return response;
}

LicensePayload OnlineLicenseService::activate(const QString& sn, const QString& activationCode, const QString& hardwareFingerprint) {
    QJsonObject requestBody;
    requestBody["sn"] = sn;
    requestBody["code"] = activationCode;
    requestBody["fingerprint"] = hardwareFingerprint;

    QJsonObject response = mockHttpPost("/api/license/active", requestBody);

    LicensePayload payload;
    if (response.value("success").toBool()) {
        payload.success = true;
        payload.rsaEncryptedData = "MOCK_BASE64_LICENSE_DATA";
        payload.standardUtcTime = response.value("standardUtcTime").toInteger();
        payload.totalHours = response.value("totalHours").toInt();
    } else {
        payload.success = false;
        payload.errorMessage = "Activation Failed";
    }
    return payload;
}

LicensePayload OnlineLicenseService::renew(const QString& sn, const QString& renewalCode) {
    QJsonObject requestBody;
    requestBody["sn"] = sn;
    requestBody["code"] = renewalCode;

    QJsonObject response = mockHttpPost("/api/license/renew", requestBody);

    LicensePayload payload;
    if (response.value("success").toBool()) {
        payload.success = true;
        payload.rsaEncryptedData = "MOCK_BASE64_LICENSE_DATA";
        payload.standardUtcTime = response.value("standardUtcTime").toInteger();
        payload.totalHours = response.value("totalHours").toInt();
    }
    return payload;
}

LicensePayload OnlineLicenseService::calibrateTime(const QString& sn) {
    QJsonObject requestBody;
    requestBody["sn"] = sn;

    QJsonObject response = mockHttpPost("/api/time/calibrate", requestBody);

    LicensePayload payload;
    if (response.value("success").toBool()) {
        payload.success = true;
        payload.standardUtcTime = response.value("standardUtcTime").toInteger();
    }
    return payload;
}

bool OnlineLicenseService::verifySignature(const QString& data, const QString& signature) {
    // In production, this would use public key to verify RSA signature
    return true; // Mock success
}