-- SQL Server schema for Dongle License System

-- Table 1: DongleInfo (Master table for Dongle)
CREATE TABLE DongleInfo (
    DongleSN VARCHAR(16) PRIMARY KEY, -- 8-byte Hardware SN (hex string representation)
    CustomerName NVARCHAR(100) NOT NULL,
    ActivationStatus INT NOT NULL DEFAULT 0, -- 0: Inactive, 1: Active, 2: Locked
    TotalAuthHours INT NOT NULL DEFAULT 0,
    RemainingHours INT NOT NULL DEFAULT 0,
    BindingDeviceFingerprint VARCHAR(128) NULL,
    CreateTime DATETIME2 NOT NULL DEFAULT GETDATE(),
    LastCalibrateTime DATETIME2 NULL
);

-- Table 2: ActivateCode (Activation/Renewal codes)
CREATE TABLE ActivateCode (
    CodeId INT IDENTITY(1,1) PRIMARY KEY,
    ActivationCode VARCHAR(64) UNIQUE NOT NULL,
    BindingDongleSN VARCHAR(16) NULL, -- NULL until used and bound
    ValidDurationHours INT NOT NULL, -- The hours this code grants
    IsUsed BIT NOT NULL DEFAULT 0, -- 0: Unused, 1: Used
    CodeType INT NOT NULL DEFAULT 1, -- 1: Activation, 2: Renewal
    GenerationDate DATETIME2 NOT NULL DEFAULT GETDATE(),
    CONSTRAINT FK_ActivateCode_DongleInfo FOREIGN KEY (BindingDongleSN) REFERENCES DongleInfo(DongleSN)
);

-- Table 3: LicenseRecord (Audit log for authorization operations)
CREATE TABLE LicenseRecord (
    RecordId BIGINT IDENTITY(1,1) PRIMARY KEY,
    DongleSN VARCHAR(16) NOT NULL,
    OperationType INT NOT NULL, -- 1: Activation, 2: Renewal, 3: Time Calibration
    OperationTime DATETIME2 NOT NULL DEFAULT GETDATE(),
    ServerUtcTime BIGINT NOT NULL, -- UTC Timestamp at operation time
    ClientIp VARCHAR(45) NOT NULL,
    CONSTRAINT FK_LicenseRecord_DongleInfo FOREIGN KEY (DongleSN) REFERENCES DongleInfo(DongleSN)
);

-- Indexes for performance
CREATE INDEX IX_ActivateCode_IsUsed ON ActivateCode(IsUsed);
CREATE INDEX IX_LicenseRecord_DongleSN ON LicenseRecord(DongleSN);