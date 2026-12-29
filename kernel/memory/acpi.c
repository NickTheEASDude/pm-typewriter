#include "kernel/acpi.h"
#include "kernel/memory.h"
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static struct XSDP *findXSDPInternal(const int start, const int end) {
	for (int iter = start; iter < end; iter += 16) {
		uint8_t *searchAddr = (uint8_t *) iter;
		struct XSDP *check = (struct XSDP *) searchAddr;
		if (memcmp(check->signature, "RSD PTR ", 8) == 0) {
			int checksum = 0;
			for (uint32_t byte = 0; byte < 20; byte++)
				checksum += searchAddr[byte];
			if (checksum % 256 == 0) {
			       	if (check->revision < 2) return check;
				checksum = 0;
				for (uint32_t byte = 0; byte < check-> length; byte++)
					checksum += searchAddr[byte];
				if (checksum % 256 == 0) return check;
			}
		}
	}
	return NULL;
}

struct XSDP *findXSDP(void) {
	const int ebdaStart = *((uint16_t *) 0x40E) * 16;
	struct XSDP *check = findXSDPInternal(ebdaStart, ebdaStart + 1024);
	if (check != NULL) return check;
	return findXSDPInternal(0xE0000, 0xFFFFF);
}

static bool validateChecksum(void *table) {
	struct acpiTable *tableCasted = table;
	uint8_t *tableCheck = table;
	uint32_t checksum = 0;
	for (uint32_t iter = 0; iter < tableCasted->length; iter++)
		checksum += tableCheck[iter];
	return (checksum % 256 == 0);
}

static struct acpiTable *parseSDT(void *sdt, uint8_t revision, const char signature[static 5]) {
	struct acpiTable *table;
	int entries;
	if (revision < 2) {
		struct RSDT *rsdt = sdt;
		entries = (rsdt->table.length - sizeof(rsdt->table)) / 4;
		for (int iter = 0; iter < entries; iter++) {
			table = (struct acpiTable *) ((uintptr_t) rsdt->entries[iter]);
			if (memcmp(table->signature, signature, 4) != 0) continue;
			if (validateChecksum(table)) return table;
		}
	} else {
		struct XSDT *xsdt = sdt;
		entries = (xsdt->table.length - sizeof(xsdt->table)) / 8;
		for (int iter = 0; iter < entries; iter++) {
			if (xsdt->entries[iter] > UINT32_MAX) continue;
			table = (struct acpiTable *) ((uintptr_t) xsdt->entries[iter]);
			if (memcmp(table->signature, signature, 4) != 0) continue;
			if (validateChecksum(table)) return table;
		}
	}

	return NULL;
}

void *findTable(const struct XSDP *xsdp, const char signature[static 5]) {
	if (xsdp->revision < 2) {
		struct RSDT *rsdt = (struct RSDT *) ((uintptr_t) xsdp->rsdtAddress);
		if (memcmp(rsdt->table.signature, "RSDT", 4) != 0) return NULL;
		if (validateChecksum(rsdt)) return (void *) parseSDT(rsdt, xsdp->revision, signature);
	} else {
		if (xsdp->xsdtAddress > UINT32_MAX) return NULL;
		struct XSDT *xsdt = (struct XSDT *) ((uintptr_t) xsdp->xsdtAddress);
		if (memcmp(xsdt->table.signature, "XSDT", 4) != 0) return NULL;
		if (validateChecksum(xsdt)) return (void *) parseSDT(xsdt, xsdp->revision, signature);
	}
	return NULL;	
}
