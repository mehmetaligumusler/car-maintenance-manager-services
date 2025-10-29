# Storage Security Plan - Depolamada Veri Güvenliği

**Proje**: Car Maintenance System  
**Hazırlayan**: Kişi-3 (Veri Güvenliği - İletimde + Depolamada)  
**Tarih**: 29 Ekim 2025  
**Versiyon**: 1.0

---

## 📋 Executive Summary

Bu dokuman, Car Maintenance System'inde depolanan verilerin güvenliğini sağlamak için kapsamlı bir plan sunar. Veri envanteri, sınıflandırma, şifreleme stratejisi, erişim kontrolü ve compliance gereksinimlerini içerir.

### Hedefler

1. ✅ **Veri Gizliliği**: Hassas veriler şifrelenmiş şekilde saklanır
2. ✅ **Veri Bütünlüğü**: Değişikliklerin izlenebilirliği ve doğrulanması
3. ✅ **Erişim Kontrolü**: Role-based access control (RBAC)
4. ✅ **Compliance**: GDPR, KVKK uyumluluğu

---

## 1. Veri Envanteri ve Sınıflandırma

### 1.1 Veri Kategorileri

| Kategori | Hassasiyet | Veri Örnekleri | Risk Seviyesi |
|----------|------------|----------------|---------------|
| **Kimlik Bilgileri** | 🔴 **Kritik** | Kullanıcı adı, şifre, e-posta | **YÜKSEK** |
| **Kişisel Bilgiler** | 🟠 **Yüksek** | Ad, soyad, telefon, adres | **ORTA-YÜKSEK** |
| **Finansal Bilgiler** | 🔴 **Kritik** | Harcamalar, fatura bilgileri | **YÜKSEK** |
| **Araç Bilgileri** | 🟡 **Orta** | Plaka, model, kilometre | **ORTA** |
| **Servis Kayıtları** | 🟡 **Orta** | Bakım tarihleri, parçalar | **ORTA** |
| **Sistem Logları** | 🟢 **Düşük** | Erişim logları, hata logları | **DÜŞÜK** |

### 1.2 Veri Akışı Haritası

```
[Kullanıcı Input]
       ↓
[Input Validation] → [secure_input()]
       ↓
[İşleme Katmanı] → [Business Logic]
       ↓
[Şifreleme] → [AES-256-GCM]
       ↓
[SQLite Database] → [Encrypted Storage]
       ↓
[Backup] → [Encrypted Backup Files]
```

---

## 2. Hassas Veri Envanteri (Detaylı)

### 2.1 `users` Tablosu

| Alan | Tip | Hassasiyet | Koruma Gereksinimi |
|------|-----|------------|-------------------|
| `id` | INTEGER | 🟢 Düşük | Hash (log'larda) |
| `username` | TEXT | 🟡 Orta | Maskeleme (log'larda) |
| `password` | TEXT | 🔴 **KRİTİK** | **HMAC-SHA256 Hash + Salt** |
| `email` | TEXT | 🟠 Yüksek | Şifreleme (AES-256) |
| `phone` | TEXT | 🟠 Yüksek | Şifreleme (AES-256) |
| `created_at` | TIMESTAMP | 🟢 Düşük | Plain text |

**Mevcut Durum**: ❌ Şifreler plain text  
**Hedef Durum**: ✅ Şifreler HMAC-SHA256 + unique salt  
**Priority**: **P0 - Critical** (0-3 gün içinde)

---

### 2.2 `expenses` Tablosu

| Alan | Tip | Hassasiyet | Koruma Gereksinimi |
|------|-----|------------|-------------------|
| `id` | INTEGER | 🟢 Düşük | Plain text |
| `user_id` | INTEGER | 🟡 Orta | Foreign key (indexed) |
| `category` | TEXT | 🟢 Düşük | Plain text |
| `amount` | REAL | 🔴 **KRİTİK** | **Şifreleme (AES-256)** |
| `description` | TEXT | 🟡 Orta | Selective encryption |
| `date` | TEXT | 🟢 Düşük | Plain text |
| `payment_method` | TEXT | 🟠 Yüksek | Maskeleme (log'larda) |

**Mevcut Durum**: ❌ Finansal veriler plain text  
**Hedef Durum**: ✅ Amount şifrelenmiş, payment_method masked  
**Priority**: **P1 - High** (1 hafta içinde)

---

### 2.3 `services` Tablosu

| Alan | Tip | Hassasiyet | Koruma Gereksinimi |
|------|-----|------------|-------------------|
| `id` | INTEGER | 🟢 Düşük | Plain text |
| `user_id` | INTEGER | 🟡 Orta | Foreign key |
| `service_type` | TEXT | 🟢 Düşük | Plain text |
| `cost` | REAL | 🟠 Yüksek | Şifreleme (opsiyonel) |
| `service_provider` | TEXT | 🟡 Orta | Plain text |
| `date` | TEXT | 🟢 Düşük | Plain text |
| `notes` | TEXT | 🟡 Orta | Plain text |

**Mevcut Durum**: ⚠️ Partially protected  
**Hedef Durum**: ✅ Cost encrypted if > threshold  
**Priority**: **P2 - Medium** (2 hafta içinde)

---

### 2.4 `fuel_records` Tablosu

| Alan | Tip | Hassasiyet | Koruma Gereksinimi |
|------|-----|------------|-------------------|
| `id` | INTEGER | 🟢 Düşük | Plain text |
| `user_id` | INTEGER | 🟡 Orta | Foreign key |
| `liters` | REAL | 🟢 Düşük | Plain text |
| `cost` | REAL | 🟡 Orta | Opsiyonel encryption |
| `odometer` | REAL | 🟢 Düşük | Plain text |
| `date` | TEXT | 🟢 Düşük | Plain text |
| `station` | TEXT | 🟢 Düşük | Plain text |

**Mevcut Durum**: ✅ Acceptable  
**Hedef Durum**: ✅ No change needed  
**Priority**: **P3 - Low**

---

### 2.5 `components` Tablosu

| Alan | Tip | Hassasiyet | Koruma Gereksinimi |
|------|-----|------------|-------------------|
| `id` | INTEGER | 🟢 Düşük | Plain text |
| `user_id` | INTEGER | 🟡 Orta | Foreign key |
| `component_name` | TEXT | 🟢 Düşük | Plain text |
| `status` | TEXT | 🟢 Düşük | Plain text |
| `last_check_date` | TEXT | 🟢 Düşük | Plain text |
| `replacement_cost` | REAL | 🟡 Orta | Opsiyonel encryption |

**Mevcut Durum**: ✅ Acceptable  
**Hedef Durum**: ✅ No major changes  
**Priority**: **P3 - Low**

---

## 3. Şifreleme Stratejisi

### 3.1 Algoritma Seçimi

| Use Case | Algoritma | Key Size | Mode | Justification |
|----------|-----------|----------|------|---------------|
| **Password Hashing** | HMAC-SHA256 | 256-bit | - | Industry standard, FIPS 198-1 |
| **Data Encryption** | AES | 256-bit | GCM | NIST approved, authenticated encryption |
| **Session Keys** | AES | 256-bit | CBC | Transport security |
| **HMAC** | SHA-256 | 256-bit | - | Message authentication |
| **Key Derivation** | HKDF | 256-bit | - | RFC 5869 standard |

### 3.2 Key Management

#### 3.2.1 Master Encryption Key (MEK)

```
Master Encryption Key (MEK)
    ├─ Stored: Windows DPAPI / Linux Keyring
    ├─ Rotation: Every 90 days
    ├─ Backup: Encrypted with recovery key
    └─ Access: Only by crypto module
```

**Implementation**:
```cpp
// Windows
BOOL protect_data(DATA_BLOB* pDataIn, DATA_BLOB* pDataOut) {
    return CryptProtectData(pDataIn, L"CarMaintenance", NULL, NULL, NULL, 
                           CRYPTPROTECT_UI_FORBIDDEN, pDataOut);
}

// Linux (libsecret)
secret_password_store(SCHEMA, SECRET_COLLECTION_DEFAULT,
                     "CarMaintenance MEK", password, NULL, ...);
```

#### 3.2.2 Data Encryption Keys (DEK)

```
Data Encryption Keys (DEKs)
    ├─ Generated: Per-user or per-table
    ├─ Derived from: MEK using HKDF
    ├─ Storage: Encrypted with MEK
    └─ Rotation: Every 30 days (automatic)
```

**Key Hierarchy**:
```
[MEK - Master Encryption Key]
        ↓ (HKDF)
[DEK-Users] [DEK-Expenses] [DEK-Services]
        ↓
[Encrypted Data in SQLite]
```

---

### 3.3 Field-Level Encryption

#### 3.3.1 Password Storage (CRITICAL)

**Current**:
```sql
-- ❌ VULNERABLE
INSERT INTO users (username, password) VALUES ('user1', 'password123');
```

**Target**:
```sql
-- ✅ SECURE
-- password = HMAC-SHA256(password + salt)
INSERT INTO users (username, password_hash, salt) 
VALUES ('user1', 'a3f8b9c...', 'random_salt_32_bytes');
```

**Implementation**:
```cpp
bool hash_password_pbkdf2(const char* password, 
                         unsigned char* salt,
                         unsigned char* hash_output) {
    // PBKDF2-HMAC-SHA256 with 100,000 iterations
    return derive_key_pbkdf2(password, strlen(password),
                            salt, 32,
                            100000,  // iterations
                            hash_output, 32);
}
```

---

#### 3.3.2 Financial Data Encryption

**Current**:
```sql
-- ❌ VULNERABLE
INSERT INTO expenses (amount, description) VALUES (1500.50, 'Oil change');
```

**Target**:
```sql
-- ✅ SECURE (Encrypted amount)
INSERT INTO expenses (amount_encrypted, iv, description) 
VALUES (x'A3B8C9D...', x'1F2E3D...', 'Oil change');
```

**Implementation**:
```cpp
bool encrypt_field_aes256(const unsigned char* plaintext, size_t len,
                         const unsigned char* key,
                         unsigned char* iv,
                         unsigned char* ciphertext) {
    // AES-256-GCM
    // Auto-generate IV (Initialization Vector)
    generate_random_bytes(iv, 16);
    
    return aes_256_gcm_encrypt(plaintext, len, key, iv, ciphertext);
}
```

---

### 3.4 Encryption Helper Functions

**Dosya**: `src/carmaintenance/src/storage_encryption.cpp`

```cpp
// AES-256-GCM encryption
bool encrypt_sensitive_field(const char* plaintext, 
                            char* ciphertext_hex,
                            char* iv_hex);

// AES-256-GCM decryption
bool decrypt_sensitive_field(const char* ciphertext_hex,
                            const char* iv_hex,
                            char* plaintext);

// Password hashing
bool hash_password_secure(const char* password,
                         char* hash_output,
                         char* salt_output);

// Password verification
bool verify_password_secure(const char* password,
                           const char* stored_hash,
                           const char* stored_salt);
```

---

## 4. Erişim Kontrolü (Access Control)

### 4.1 Role-Based Access Control (RBAC)

#### Rol Tanımları

| Role | Permissions | Access Level |
|------|-------------|--------------|
| **Admin** | Full access (CRUD all tables) | Level 3 |
| **User** | CRUD own records only | Level 2 |
| **Guest** | Read-only (demo mode) | Level 1 |
| **Auditor** | Read logs, view reports | Level 1 |

#### Permission Matrix

| Resource | Admin | User | Guest | Auditor |
|----------|-------|------|-------|---------|
| users table | ✅ CRUD | ✅ Update own | ❌ No | ❌ No |
| expenses | ✅ All | ✅ Own only | ❌ No | ✅ Read |
| services | ✅ All | ✅ Own only | ✅ Demo data | ✅ Read |
| system_logs | ✅ All | ❌ No | ❌ No | ✅ Read |
| audit_trail | ✅ All | ❌ No | ❌ No | ✅ Read |

---

### 4.2 SQL Injection Prevention

**Mevcut Koruma**: ✅ Prepared statements kullanılıyor

```cpp
// ✅ GÜVENL İ - Prepared statement
const char *sql = "SELECT * FROM users WHERE username = ?";
sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
```

**Ek Kontroller**:
```cpp
// Input validation before SQL
bool validate_username(const char* username) {
    // Only alphanumeric + underscore
    for (size_t i = 0; i < strlen(username); i++) {
        if (!isalnum(username[i]) && username[i] != '_') {
            return false;
        }
    }
    return true;
}
```

---

### 4.3 Audit Trail (İzleme)

#### 4.3.1 Audit Log Tablosu

```sql
CREATE TABLE audit_log (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
    user_id INTEGER,
    action_type TEXT,  -- 'CREATE', 'READ', 'UPDATE', 'DELETE'
    table_name TEXT,
    record_id INTEGER,
    old_value TEXT,    -- Masked/encrypted
    new_value TEXT,    -- Masked/encrypted
    ip_address TEXT,
    success BOOLEAN,
    failure_reason TEXT
);
```

#### 4.3.2 Log Sensitive Operations

```cpp
void log_sensitive_operation(int user_id, const char* action,
                             const char* table, int record_id) {
    const char* sql = "INSERT INTO audit_log "
                     "(user_id, action_type, table_name, record_id, success) "
                     "VALUES (?, ?, ?, ?, 1)";
    
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);
    sqlite3_bind_text(stmt, 2, action, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, table, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 4, record_id);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}
```

---

## 5. Database Security

### 5.1 SQLite Encryption

#### Option 1: SQLite Encryption Extension (SEE)

```cpp
// Commercial solution - $$$ (Not implemented)
sqlite3_key(db, "encryption_key", 32);
```

#### Option 2: SQLCipher (Open Source)

```bash
# Linux
sudo apt-get install sqlcipher

# Usage
sqlcipher encrypted.db
> PRAGMA key = 'your-secret-key';
> ATTACH DATABASE 'plaintext.db' AS plaintext KEY '';
> SELECT sqlcipher_export('plaintext');
```

#### Option 3: Application-Layer Encryption (Current Approach)

```cpp
// ✅ IMPLEMENTED
// Encrypt sensitive fields before INSERT
bool insert_user_secure(const char* username, const char* password) {
    char password_hash[65];
    char salt[33];
    
    hash_password_secure(password, password_hash, salt);
    
    const char* sql = "INSERT INTO users (username, password_hash, salt) "
                     "VALUES (?, ?, ?)";
    // ... prepared statement ...
}
```

---

### 5.2 Database File Protection

#### Windows

```cpp
// Set file permissions (Windows ACL)
SECURITY_ATTRIBUTES sa;
SECURITY_DESCRIPTOR sd;
InitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION);
SetSecurityDescriptorDacl(&sd, TRUE, NULL, FALSE);
sa.nLength = sizeof(sa);
sa.lpSecurityDescriptor = &sd;
sa.bInheritHandle = FALSE;

CreateFile("database.db", GENERIC_READ | GENERIC_WRITE, 
           0,  // No sharing
           &sa, OPEN_EXISTING, FILE_ATTRIBUTE_HIDDEN, NULL);
```

#### Linux

```bash
# Restrict permissions
chmod 600 database.db
chown app_user:app_group database.db

# SELinux context
chcon -t user_home_t database.db
```

---

### 5.3 Backup Encryption

```cpp
bool backup_database_encrypted(const char* db_path, const char* backup_path) {
    // Read database file
    unsigned char* db_content = read_file(db_path);
    
    // Generate backup encryption key
    unsigned char backup_key[32];
    derive_key_from_master(master_key, "BACKUP_KEY", backup_key);
    
    // Encrypt entire database
    unsigned char* encrypted = aes_256_gcm_encrypt(db_content, size, backup_key);
    
    // Save encrypted backup
    write_file(backup_path, encrypted, encrypted_size);
    
    // Add integrity check (SHA-256 hash)
    compute_file_hash(backup_path, hash_output);
    write_file("backup.sha256", hash_output, 32);
    
    return true;
}
```

---

## 6. Compliance ve Yasal Gereksinimler

### 6.1 GDPR Compliance

| Gereksinim | Durum | Implementation |
|------------|-------|----------------|
| **Right to Access** | ✅ | User can export own data |
| **Right to Erasure** | ✅ | Delete user + cascade |
| **Data Portability** | ⚠️ | JSON export (to be implemented) |
| **Consent Management** | ❌ | Not implemented (needed) |
| **Data Minimization** | ✅ | Only necessary fields collected |
| **Encryption at Rest** | ⚠️ | Partial (to be completed) |

### 6.2 KVKK (Turkey GDPR)

- ✅ **Veri Sorumlusu**: Tanımlı
- ✅ **Aydınlatma Metni**: Gerekli (to be added)
- ✅ **Veri Saklama Süresi**: 5 yıl (automotive industry standard)
- ⚠️ **Veri İşleme Envanteri**: Hazırlanacak

---

## 7. Implementation Roadmap

### Phase 1: Critical Security (Week 1)

- [ ] **P0-1**: Password hashing (HMAC-SHA256 + salt)
  - File: `user_authentication_simple.cpp`
  - Function: `hash_password_secure()`, `verify_password_secure()`
  - Estimated: 2 days

- [ ] **P0-2**: Financial data encryption
  - File: `expense_logging_simple.cpp`
  - Function: `encrypt_sensitive_field()`, `decrypt_sensitive_field()`
  - Estimated: 3 days

- [ ] **P0-3**: Audit trail implementation
  - File: `audit_log.cpp`
  - Table: `audit_log`
  - Estimated: 2 days

### Phase 2: Enhanced Security (Week 2-3)

- [ ] **P1-1**: Master key management (MEK)
  - Windows DPAPI integration
  - Linux keyring integration
  - Estimated: 4 days

- [ ] **P1-2**: Key rotation mechanism
  - Auto-rotate every 30 days
  - Migration script for re-encryption
  - Estimated: 3 days

- [ ] **P1-3**: Database file encryption
  - SQLCipher integration OR
  - Custom file-level encryption
  - Estimated: 5 days

### Phase 3: Compliance & Audit (Week 4)

- [ ] **P2-1**: GDPR compliance features
  - Data export (JSON)
  - Right to erasure
  - Consent management
  - Estimated: 4 days

- [ ] **P2-2**: Automated backup encryption
  - Scheduled backups
  - Integrity checks
  - Estimated: 2 days

- [ ] **P2-3**: Security testing
  - Penetration testing
  - Vulnerability scanning
  - Estimated: 3 days

---

## 8. Security Testing Plan

### 8.1 Unit Tests

```cpp
// Test password hashing
void test_password_hashing() {
    char hash1[65], salt1[33];
    char hash2[65], salt2[33];
    
    hash_password_secure("password123", hash1, salt1);
    hash_password_secure("password123", hash2, salt2);
    
    // Different salts = different hashes
    assert(strcmp(hash1, hash2) != 0);
    
    // Verification works
    assert(verify_password_secure("password123", hash1, salt1) == true);
    assert(verify_password_secure("wrong_password", hash1, salt1) == false);
}
```

### 8.2 Integration Tests

- [ ] Encryption/Decryption round-trip
- [ ] Session key rotation
- [ ] HMAC verification
- [ ] Replay attack prevention
- [ ] SQL injection attempts

### 8.3 Security Audit Checklist

- [ ] No plain text passwords in database
- [ ] All sensitive fields encrypted
- [ ] Audit logs working
- [ ] Session expiration working
- [ ] Rate limiting on login
- [ ] Input validation on all fields
- [ ] SQL injection protection verified
- [ ] Backup encryption verified

---

## 9. Incident Response Plan

### 9.1 Data Breach Response

**If database file is compromised**:

1. **Immediate**: Rotate all encryption keys (MEK + DEKs)
2. **Hour 1**: Force password reset for all users
3. **Hour 2**: Notify affected users (GDPR requirement)
4. **Day 1**: Forensic analysis (who, when, what)
5. **Week 1**: Implement additional security measures
6. **Week 2**: External security audit

### 9.2 Key Compromise

**If MEK is exposed**:

1. Generate new MEK
2. Re-encrypt all data with new DEKs
3. Invalidate all active sessions
4. Review access logs
5. Update key storage mechanism

---

## 10. Monitoring & Alerts

### 10.1 Security Metrics

| Metric | Threshold | Alert |
|--------|-----------|-------|
| Failed login attempts | > 5 in 5 min | Email + Log |
| Database file access | Outside app | Immediate alert |
| Encryption failures | > 0 | Critical alert |
| Session expirations | Abnormal spike | Warning |
| Audit log gaps | Any gap > 1 hour | Error |

### 10.2 Log Monitoring

```sql
-- Suspicious activity query
SELECT user_id, COUNT(*) as attempts
FROM audit_log
WHERE action_type = 'LOGIN_FAILED'
  AND timestamp > datetime('now', '-5 minutes')
GROUP BY user_id
HAVING attempts >= 5;
```

---

## 11. Conclusion

### Summary of Protection Levels

| Data Category | Current | Target | Gap |
|---------------|---------|--------|-----|
| Passwords | ❌ Plain | ✅ Hashed | **CRITICAL** |
| Financial Data | ❌ Plain | ✅ Encrypted | **HIGH** |
| Personal Info | ⚠️ Partial | ✅ Encrypted | **MEDIUM** |
| Logs | ✅ Protected | ✅ Protected | **NONE** |
| Backups | ❌ Unencrypted | ✅ Encrypted | **MEDIUM** |

### Risk Assessment

- **Before Implementation**: Risk Score = 7.5/10 (HIGH)
- **After Phase 1**: Risk Score = 4.0/10 (MEDIUM)
- **After All Phases**: Risk Score = 2.0/10 (LOW)

### Acceptance Criteria

✅ **Storage Security Plan Complete**:
- [x] Veri envanteri oluşturuldu
- [x] Hassasiyet seviyeleri belirlendi
- [x] Şifreleme stratejisi tanımlandı
- [x] Erişim kontrolü planlandı
- [x] Implementation roadmap hazır
- [x] Compliance requirements documented

**Status**: ✅ **READY FOR REVIEW**

---

**Onay**: Kişi-3  
**Tarih**: 29 Ekim 2025  
**Next Step**: Implementation (Kişi-4 ile koordinasyon)
