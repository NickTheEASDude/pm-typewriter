#ifndef ACPI_H
#define ACPI_H
#include <stdint.h>

struct __attribute__((packed)) XSDP {
	uint8_t signature[8];
	uint8_t checksum;
	uint8_t oemID[6];
	uint8_t revision;
	uint32_t rsdtAddress; // DEPRECATED IN ACPI REVISIONS 2 AND ABOVE, DO NOT USE
	uint32_t length;
	uint64_t xsdtAddress; // this will get truncated to a 32 bit pointer in protected mode, but that's fine
	uint8_t extendedChecksum;
	uint8_t reserved[3];
};

struct __attribute__((packed)) acpiTable {
	uint8_t signature[4];
	uint32_t length;
	uint8_t revision;
	uint8_t checksum;
	uint8_t oemID[6];
	uint8_t oemTableID[8];
	uint32_t oemRevision;
	uint32_t creatorID;
	uint32_t creatorRevision;
};

struct __attribute__((packed)) RSDT {
	struct acpiTable table;
	uint32_t entries[];
};

struct __attribute__((packed)) XSDT {
	struct acpiTable table;
	uint64_t entries[];
};

struct __attribute__((packed)) madtEntry {
	uint8_t entryType;
	uint8_t recordLength;
	union {
		struct __attribute__((packed)) {
			uint8_t acpiProcID;
			uint8_t apicID;
			uint32_t flags;
		} localAPIC; // type 0
		struct __attribute__((packed)) {
			uint8_t apicID;
			uint8_t reserved;
			uint32_t apicAddress;
			uint32_t gsiBase;
		} ioAPIC; // type 1
		struct __attribute__((packed)) {
			uint8_t busSource;
			uint8_t irqSource;
			uint32_t GSI;
			uint16_t flags;
		} ioapicISO; // type 2
		struct __attribute__((packed)) {
			uint16_t flags;
			uint32_t GSI;
		} ioapicNMI; // type 3
		struct __attribute__((packed)) {
			uint8_t acpiProcID;
			uint16_t flags;
			uint8_t lintNum;
		} lapicNMI; // type 4
		struct __attribute__((packed)) {
			uint16_t reserved;
			uint64_t lapicAddress;
		} lapicAddrOverride; // type 5
		struct __attribute__((packed)) {
			uint16_t reserved;
			uint32_t procLocalX2apicID;
			uint32_t flags;
			uint32_t acpiID;
		} procLocalX2APIC; // type 9
	};
};

struct __attribute__((packed)) MADT {
	struct acpiTable table;
	uint32_t localAPICAddress;
	uint32_t flags;
	uint8_t entries[];
};


struct XSDP *findXSDP(void);
void *findTable(const struct XSDP *xsdp, const char signature[static 5]);

#endif
