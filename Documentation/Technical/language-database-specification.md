# Language Database Specification

| Property | Value |
|---|---|
| Document ID | WR-TEC-004 |
| Document version | 0.1 |
| Category | TEC — Technical Documentation |
| Target audiences | DEV, QAE, CON, MNT |
| Status | Published |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-20 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This specification defines the SQLite language package format consumed by the WinRuler Dynamic Localization Engine (DLE). It describes the actual database schema, file identity, column contracts, validation boundaries and compatibility requirements, backed by both source inspection and read-only inspection of the three repository language databases.

The document does not enumerate every translation key, prescribe the translation development workflow, redefine DLE's architecture or describe the Settings Persistence Engine (SPE) database. Those subjects belong respectively in WR-TEC-005, WR-DEV-003, WR-ARC-003 / WR-TEC-003 and WR-TEC-007.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `8c84a762d91326d30e94154f4c2101009f81ba75`, Git tree `2237b992d61b3acff5420252229cbabe5d0b74c3`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Method: static inspection of CLanguageManager and read-only SQL inspection of the exact SQLite database blobs retrieved from that revision. The three blob hashes and byte lengths were reproduced from the retrieved database files. No user-local repository inspection, database write, build or application execution was performed.

## 2. Package identity and file format

A language package is a standalone SQLite database file in the language directory. The repository stores language packages under `Languages/`. The DLE directory is supplied by Application Core; at this revision CApplication constructs the manager with a working-directory-relative path ending in `/../../../../Languages`, and the manager attempts to resolve it to an absolute path. Do not equate this development path with a finalized installation layout.

Each package uses the filename form `ll_CC.db`, where:

- `ll` consists of exactly two lowercase ASCII letters;
- `_` is the required separator;
- `CC` consists of exactly two uppercase ASCII letters;
- the extension must be `db`.

This is equivalent to the naming pattern `^[a-z]{2}_[A-Z]{2}\.db$`. The implementation checks the syntax; it does not check membership in an external ISO locale registry or accept additional locale variants, scripts or hyphen-delimited tags. The locale identifier stored inside the database must exactly match the filename stem. Display names do not identify packages.

The DLE default locale is `en_US`. Its package must remain available and loadable because the engine uses it as the fallback translation source and requires default translations before activating a selected language. Package discovery and translation loading use SQLite read-only connections.

The repository databases are UTF-8 SQLite databases. The current schema contains two application tables and their automatic primary-key indexes; no declared foreign keys, views or triggers form part of it.

## 3. Logical data model

Each file represents one locale, with one metadata row and one or more keyed translation rows. There is no locale column in the translation table and no SQL relationship joining the two tables. Their association is represented by membership in the same database file.

```mermaid
flowchart TD
    F["ll_CC.db (one locale)"] --> I["language_info (exactly one row at runtime)"]
    F --> T["translations (one or more rows at runtime)"]
    I --> K["locale_identifier = filename stem"]
    T --> V["translate_code → translation"]
```

The singleton metadata requirement and the minimum translation-row count are checked by DLE, not enforced by the table definitions. The actual schema also does not contain a CHECK constraint validating locale syntax or version range.

## 4. Physical database schema

The following SQL reproduces the CREATE TABLE definitions found in all three packages, with line endings and whitespace normalized for presentation:

```sql
CREATE TABLE language_info
(
    locale_identifier TEXT PRIMARY KEY NOT NULL,
    language_name TEXT NOT NULL,
    native_language_name TEXT NOT NULL,
    author TEXT,
    version INTEGER NOT NULL DEFAULT 1
);

CREATE TABLE translations
(
    translate_code TEXT PRIMARY KEY NOT NULL,
    translation TEXT NOT NULL
);
```

These are ordinary SQLite rowid tables, not STRICT or WITHOUT ROWID tables. The primary keys have default BINARY collation; no alternative collation is declared. Each primary key creates an automatic unique index. There are no explicit secondary indexes. There is no declared FOREIGN KEY between the tables. The package record and translation rows are independent relational objects within the file.

The declared TEXT and INTEGER types are SQLite affinity declarations. Neither table enforces strict storage classes for all fields; runtime validation and recommended producer-side checks must be distinguished from DDL constraints.

## 5. Table: language_info

### 5.1. Column definitions

| Column | Declared type | Nullability | Key / default | Semantics |
|---|---|---|---|---|
| `locale_identifier` | TEXT | NOT NULL | Primary key | Locale identity; must equal filename stem. |
| `language_name` | TEXT | NOT NULL | None | Display name of the language in the package metadata. |
| `native_language_name` | TEXT | NOT NULL | None | Native display name; used to present available languages. |
| `author` | TEXT | Nullable | None | Optional author name; NULL is accepted. |
| `version` | INTEGER | NOT NULL | DEFAULT 1 | Language package revision; positive integer at runtime. |

### 5.2. Record contract

The table must contain exactly one row. The schema alone would permit multiple different locale identifiers; DLE enforces the single-record rule through SQLite result stepping.

At discovery, DLE executes:

```sql
SELECT locale_identifier, language_name, native_language_name, author, version
FROM language_info;
```

It accepts a record only when:

- the query prepares successfully and yields a row;
- locale identifier and both display-name fields are non-NULL;
- the identifier equals the valid locale extracted from the filename;
- both display names are non-empty after UTF-8 conversion;
- the version has SQLite storage class INTEGER and its value, read via sqlite3_column_int, is greater than zero;
- the next step returns SQLITE_DONE, establishing exactly one record.

The author field may be NULL; no non-empty author requirement exists. Empty or whitespace-only author strings are not rejected. There is no explicit whitespace-only check for the display names.

The version is package metadata, not a SQLite schema migration number, application version or supported-format negotiation mechanism. No exact version equality check against the default package, maximum supported revision or migration is implemented. As the code reads this value using sqlite3_column_int, producers should use positive values within the signed 32-bit integer range.

At translation load time the engine re-queries only the locale identifier and ensures the same singleton and exact identity match. This does not revalidate all display-name and package-version fields. Discovery acceptance does not guarantee successful translation loading.

## 6. Table: translations

### 6.1. Column definitions

| Column | Declared type | Nullability | Key / default | Semantics |
|---|---|---|---|---|
| `translate_code` | TEXT | NOT NULL | Primary key | Stable, non-empty translation lookup identifier. |
| `translation` | TEXT | NOT NULL | None | Localized string returned for the key. |

The primary key identifies a single entry in a package; the same identifier can occur in other locale databases. Translation values need not be unique. A table must contain at least one valid row to be loaded.

During translation loading DLE executes:

```sql
SELECT translate_code, translation
FROM translations;
```

The query returns two columns. The implementation converts both fields to wxString using UTF-8, rejects NULL fields, rejects empty keys, and checks for duplicate keys on insertion into a temporary map. SQLite execution must finish with SQLITE_DONE and the completed map must be non-empty. If any row fails validation, the load fails rather than committing a partially read map.

The engine does not explicitly reject an empty translation value. An existing empty value is still a lookup result and will not automatically trigger fallback. Producers should avoid unintentional empty strings and embedded NUL characters: the current conversion calls operate on null-terminated text rather than passing byte lengths explicitly. There is no general per-row strict SQLite TEXT storage-class check, no key namespace regex validation, and no placeholder, mnemonic or coverage validation at load time.

### 6.2. Lookup identity and content

Translation codes are stable, language-independent identifiers. Current packages use dotted keys such as:

| Code | Example value (en_US) | Example value (pl_PL) |
|---|---|---|
| `common.button.ok` | `&OK` | `&OK` |
| `common.unit.centimeters.symbol` | `cm` | `cm` |
| `dialog.about.version` | `Version %s` | `Wersja %s` |
| `dialog.options.ruler.background.image_picker` | Select a ruler background image | Wybierz obraz tła linijki |

The content includes labels, mnemonics, messages, formatted values, measurement symbols and longer text. Preserve format placeholders compatible with the corresponding code call, and preserve intentional mnemonic markers and line breaks. These are translation-content contracts rather than SQL schema constraints. Full key inventory and format signatures belong in WR-TEC-005; creation and validation workflows belong in WR-DEV-003 and the relevant QA documents.

Missing keys in the active package fall back to the default package, then to the original code. A missing key is distinct from an invalid database, and partial key coverage does not itself fail loading. Maintaining synchronized key sets is a repository quality objective, not a DLE loader requirement.

## 7. Validation and failure boundaries

```mermaid
flowchart TD
    A["Discover *.db files"] --> B{"Filename syntax and extension valid?"}
    B -->|No| X["Skip file"]
    B -->|Yes| C["Read language_info in read-only mode"]
    C --> D{"Exactly one valid metadata row?"}
    D -->|No| X
    D -->|Yes| E["Register available locale"]
    E --> F["Requested activation"]
    F --> G["Ensure default package translations"]
    G --> GD{"Default translations available?"}
    GD -->|No| Y
    GD -->|Yes| H["Open requested package read-only or reuse default cache"]
    H --> I{"Locale matches and complete row read succeeds?"}
    I -->|No| Y["Reject activation; keep existing active state"]
    I -->|Yes| J{"Non-empty translation map?"}
    J -->|No| Y
    J -->|Yes| K["Activate completed temporary map"]
```

The diagram depicts the normal activation path; separate early-return behavior, default caching and active-locale reuse are described in WR-TEC-003.

| Condition | Enforcement boundary |
|---|---|
| Invalid filename or locale syntax | Directory discovery / activation input validation. |
| Invalid SQLite database or missing queried columns | SQLite open or statement preparation failure. |
| Multiple or zero metadata rows, or mismatched locale | Metadata discovery and translation load. |
| Empty display name, NULL required metadata, invalid version | Metadata discovery. |
| Missing translations table or queried columns | Translation load; discovery may already have registered the package. |
| Duplicate, NULL or empty translation code | Translation load. |
| NULL translation value | Translation load. |
| Zero translation rows or read error | Translation load. |
| Empty translation string | Accepted by current loader; producer-side check recommended. |
| Missing translation keys or incorrect format placeholders | Not rejected by current loader; independent verification required. |
| Physical integrity, full DDL equality, UTF-8 and data storage classes of all fields | Not comprehensively verified by loader; check separately. |

No SQL statement writes to, migrates or repairs the language package in the DLE implementation. File and statement handles are released after a discovery or load operation. Active translations are held in memory independently of the files. A discovered package may become unavailable before loading; activation reopens and validates the relevant file.

## 8. Repository package baseline

### 8.1. Current package inventory

The following values were queried directly from the three databases at the pinned revision. Spelling is retained exactly as stored, including the Great Britain display name.

| File | Locale | Language name | Native language name | Author | Version | Translation rows |
|---|---|---|---|---|---:|---:|
| en_US.db | en_US | English (United States) | English (United States) | Piotr Domanski | 1 | 82 |
| en_GB.db | en_GB | English (Great Britain) | English (Great Britain) | Piotr Domanski | 1 | 82 |
| pl_PL.db | pl_PL | Polish (Poland) | Polski (Polska) | Piotr Domanski | 1 | 82 |

The files share the same 82 unique keys (246 translation records across all packages). This records package-to-package key parity, not a claim that every possible code lookup has been covered; code-to-database comparison is a separate WR-TEC-005 task.

### 8.2. Physical observations and read-only verification

| Property | en_US.db | en_GB.db | pl_PL.db |
|---|---|---|---|
| Size (bytes) | 28672 | 28672 | 32768 |
| Encoding | UTF-8 | UTF-8 | UTF-8 |
| Page size (bytes) | 4096 | 4096 | 4096 |
| PRAGMA user_version | 0 | 0 | 0 |
| PRAGMA application_id | 0 | 0 | 0 |
| Metadata rows | 1 | 1 | 1 |
| Translation rows | 82 | 82 | 82 |
| Empty keys / values | 0 / 0 | 0 / 0 | 0 / 0 |
| PRAGMA integrity_check | ok | ok | ok |
| PRAGMA foreign_key_check | No rows | No rows | No rows |

The metadata version stored in language_info is 1 independently of SQLite user_version, which is 0. Page size, file size, application_id and user_version are observations of the supplied packages, not application-specific compatibility requirements enforced by DLE. No foreign keys are declared, so a no-row foreign_key_check result does not verify a relationship between the tables.

Reproduced Git blob IDs:

- `en_US.db`: `e14a0752d0c1d231a4c0f807aed74aa3e0bcda88`.
- `en_GB.db`: `c3a457d0bbe3cefc77f9194c37a4e9b168162757`.
- `pl_PL.db`: `629016be826e932947dadc1b30cfac83f86f13e6`.

These checks were performed against copies of the remote database blobs using read-only immutable SQLite connections. The package files in GitHub and the user's working tree were not modified.

## 9. Read-only verification queries

The following SQL queries may be used for inspection of a package opened in read-only mode. They are illustrative verification queries, not application code or a new automated verification procedure.

```sql
PRAGMA integrity_check;

SELECT type, name, tbl_name, sql
FROM sqlite_schema
ORDER BY type, name;

PRAGMA table_info(language_info);
PRAGMA table_info(translations);

SELECT COUNT(*) AS metadata_rows FROM language_info;
SELECT locale_identifier, language_name, native_language_name,
       author, version, typeof(version) AS version_storage_class
FROM language_info;

SELECT COUNT(*) AS translation_rows,
       COUNT(DISTINCT translate_code) AS unique_keys
FROM translations;

SELECT translate_code
FROM translations
WHERE translate_code IS NULL OR translate_code = ''
   OR translation IS NULL OR translation = '';

SELECT translate_code, COUNT(*) AS occurrences
FROM translations
GROUP BY translate_code
HAVING COUNT(*) > 1;
```

Expected for the pinned package set: integrity check returns ok; metadata row count is one; locale matches filename stem; package version is a positive integer; 82 records and distinct keys are observed; the last two queries return no rows. Future valid packages may have different counts. Comparing full key sets and checking placeholders require additional verification; see WR-TEC-005 and the QA documentation.

## 10. Compatibility and maintenance boundaries

Changing either table name, a queried column name, or the file-identity convention requires corresponding DLE changes. Adding unrelated tables or columns is not inherently rejected by the current loader, but is outside the defined package baseline. A malformed package may pass metadata discovery and still fail activation. A completed load does not imply translation completeness or semantic correctness.

Do not store user preferences in language databases. The user's selected locale belongs to SPE, while language_info identifies the package itself. Updating a package does not imply updating the persisted locale. The current loader does not implement schema migrations, signature validation, encryption, or a mechanism that automatically reloads edited database content while the same locale is active.

The schema above is the observed repository format. Any intentional format revision should be coordinated with WR-TEC-003, WR-TEC-005 and WR-DEV-003 and verified before release.

## 11. Related documentation and source traceability

| Document | Responsibility |
|---|---|
| WR-ARC-003 — DLE Architecture | Engine responsibilities, default and active translations, resource lifecycle. |
| WR-ARC-005 — DLE and SPE Integration Architecture | Locale selection and persistence boundaries. |
| WR-TEC-003 — DLE Technical Specification | Detailed loading and lookup implementation. |
| WR-TEC-005 — Translation Key Registry | Key identifiers, usages and format contracts. |
| WR-TEC-007 — Settings Database Specification and Key Registry | Persistent settings schema and selected locale preference. |
| WR-DEV-003 — Language Package Development Guide | Creating and maintaining language packages. |

Primary source evidence at the pinned revision:

- [CLanguageManager.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CLanguageManager.cpp).
- [CLanguageManager.h](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CLanguageManager.h).
- [CApplication.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CApplication.cpp).
- [Languages/en_US.db](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Languages/en_US.db).
- [Languages/en_GB.db](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Languages/en_GB.db).
- [Languages/pl_PL.db](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Languages/pl_PL.db).

Primary gap assignment: DGR-020 (Language Database Specification). Lifecycle and coverage are tracked independently in the [Document Register](../Metadata/document-register.yml) and [Gap Register](../Metadata/gap-register.yml).
