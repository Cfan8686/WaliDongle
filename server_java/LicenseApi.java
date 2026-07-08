package com.license.api;

import org.springframework.web.bind.annotation.*;
import java.util.HashMap;
import java.util.Map;

// Spring Boot RestController Implementation
@RestController
@RequestMapping("/api")
public class LicenseApi {

    /**
     * 1. /api/license/active
     * In params: dongle SN, activation code, hardware fingerprint
     * Returns: RSA encrypted auth package, UTC time, total hours
     */
    @PostMapping("/license/active")
    public Map<String, Object> active(
            @RequestParam String sn,
            @RequestParam String activationCode,
            @RequestParam String fingerprint) {

        Map<String, Object> response = new HashMap<>();
        try {
            // 1. Verify DB for code validity and SN match (Mocked)
            if (activationCode == null || activationCode.isEmpty()) {
                throw new Exception("Invalid activation code");
            }

            // 2. Generate Base64 serialized license payload (Mocked)
            String rawLicenseData = "SN:" + sn + ";EXP:1735689600;MASK:7";

            // 3. Sign using RSA Private Key (Mocked)
            String rsaEncryptedData = "RSA_SIGNATURE(" + rawLicenseData + ")";

            // 4. Build success response
            response.put("success", true);
            response.put("rsaEncryptedData", rsaEncryptedData); // Emulating Base64 transmission
            response.put("standardUtcTime", System.currentTimeMillis() / 1000);
            response.put("totalHours", 8760); // 1 year mock

            // Log to LicenseRecord table...

        } catch (Exception e) {
            response.put("success", false);
            response.put("message", e.getMessage());
        }
        return response;
    }

    /**
     * 2. /api/license/renew
     * In params: dongle SN, renewal code
     * Returns: Added auth hours, standard UTC time
     */
    @PostMapping("/license/renew")
    public Map<String, Object> renew(
            @RequestParam String sn,
            @RequestParam String renewalCode) {

        Map<String, Object> response = new HashMap<>();
        try {
            // Verify renewal code in DB...
            long addedHours = 1000;

            String rawLicenseData = "SN:" + sn + ";RENEW_HOURS:" + addedHours;
            String rsaEncryptedData = "RSA_SIGNATURE(" + rawLicenseData + ")";

            response.put("success", true);
            response.put("rsaEncryptedData", rsaEncryptedData);
            response.put("standardUtcTime", System.currentTimeMillis() / 1000);
            response.put("addedHours", addedHours);

        } catch (Exception e) {
            response.put("success", false);
            response.put("message", e.getMessage());
        }
        return response;
    }

    /**
     * 3. /api/time/calibrate
     * In params: dongle SN
     * Returns: Cloud standard UTC timestamp
     */
    @PostMapping("/time/calibrate")
    public Map<String, Object> calibrate(@RequestParam String sn) {
        Map<String, Object> response = new HashMap<>();
        // Simple timestamp return
        response.put("success", true);
        response.put("standardUtcTime", System.currentTimeMillis() / 1000);
        return response;
    }
}