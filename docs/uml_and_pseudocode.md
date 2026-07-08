# 加密狗授权系统 UML 流程图与伪代码

## 1. 软件启动时的授权校验流程 (Sequence Diagram)

```mermaid
sequenceDiagram
    participant App as QT6 客户端程序
    participant LM as LicenseManager
    participant Helper as Helper (DLL)
    participant Dongle as 硬件加密狗

    App->>LM: verifyLicense()
    LM->>Helper: openDongle()
    Helper->>Dongle: 发送握手指令
    Dongle-->>Helper: 返回就绪状态

    LM->>Helper: readHardwareSN("UserPwd")
    Helper->>Dongle: 请求读取 SN
    Dongle-->>Helper: 返回实际硬件 SN
    Helper-->>LM: actualSN

    LM->>Helper: readEEPROM()
    Helper->>Dongle: 请求读取 256B 存储
    Dongle-->>Helper: 返回序列化的 License 数据
    Helper-->>LM: eepromData

    LM->>LM: 反序列化 eepromData 为 currentLicense

    alt actualSN != currentLicense.hardwareSN
        LM-->>App: 返回 CLONE_DETECTED (防克隆拦截)
    end

    LM->>Helper: readHardwareRemainingHours()
    Helper->>Dongle: 请求读取硬件寄存器
    Dongle-->>Helper: 返回剩余计时 hours
    Helper-->>LM: remainingHours

    alt remainingHours <= 0
        LM-->>App: 返回 TIME_EXPIRED (时间耗尽拦截)
    end

    LM-->>App: 返回 SUCCESS (解锁功能)
```

## 2. 在线激活流程 (Sequence Diagram)

```mermaid
sequenceDiagram
    participant User as 用户
    participant App as 客户端
    participant Cloud as 云端 WebAPI (Java)
    participant DB as 数据库

    User->>App: 输入激活码
    App->>App: 读取加密狗SN & 采集指纹
    App->>Cloud: POST /api/license/active {sn, code, fingerprint}

    Cloud->>DB: 验证 code 是否有效及未使用
    DB-->>Cloud: 验证通过，锁定 code

    Cloud->>Cloud: 生成 License 数据 (绑定SN)
    Cloud->>Cloud: 使用 RSA 私钥签名数据包
    Cloud-->>App: 返回 {rsaEncryptedData, UTC, totalHours}

    App->>App: 使用内置公钥验签 rsaEncryptedData

    alt 验签通过
        App->>加密狗: 写入授权序列化数据 (EEPROM)
        App->>加密狗: 写入总计时 totalHours
        App->>加密狗: 硬件时间校正 (UTC)
        App-->>User: 提示激活成功
    else 验签失败
        App-->>User: 提示激活失败 (数据被篡改)
    end
```

## 3. 核心校验逻辑伪代码

```cpp
VerificationResult verifyLicense() {
    // 1. Check hardware presence
    if (!openDongle()) return DONGLE_NOT_FOUND;

    // 2. Anti-clone: Compare physical SN with bonded SN
    String physicalSN = readHardwareSN();
    String eepromData = readEEPROM();

    LicenseInfo license = deserialize(eepromData);
    if (license.hardwareSN != physicalSN) {
        return CLONE_DETECTED;
    }

    // 3. Hardware timer check (highest priority)
    int remainingHours = readHardwareRemainingHours();
    if (remainingHours <= 0) {
        return TIME_EXPIRED;
    }

    // 4. Fallback system time check (prevent hardware timer malfunction)
    if (getSystemUTC() > license.expireUtcTime) {
        return SYSTEM_TIME_EXPIRED_FALLBACK;
    }

    return SUCCESS;
}
```