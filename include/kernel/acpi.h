#ifndef ACPI_H
#define ACPI_H
#include <stdint.h>

struct __attribute__((packed)) XSDP {
	uint8_t signature[8];
	uint8_t checksum;
	uint8_t oemID[6];
	uint8_t revision;
	uint32_t rsptAddress; // DEPRECATED, DO NOT USE
	uint32_t length;
	uint64_t xsdtAddress; // this will get truncated to a 32 bit pointer in protected mode, but that's fine
	uint8_t extendedChecksum;
	uint8_t reserved[3];
};

struct __attribute__((packed)) XSDT {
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

struct __attribute__((packed)) MADT {
	struct XSDT table;
	uint32_t localAPICAddress;
	uint32_t flags;
	uint8_t entryType;
	uint8_t recordLength;
};

#endif
