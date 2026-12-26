// SPDX-License-Identifier: AGPL-3.0-only
// Offline test. No database, transceiver or radio is opened.
#include "UMTSCommon.h"
#include "Configuration.h"
#include <cassert>
#include <iostream>
#include <string>

using namespace UMTS;

int main()
{
	const ConfigurationKeyMap schema = getConfigurationKeys();
	const ConfigurationKey &band = schema.at("UMTS.Radio.Band");
	const ConfigurationKey &channel = schema.at("UMTS.Radio.C0");
	assert(band.getValidValues().find(",2600") != std::string::npos);
	assert(channel.getType() == ConfigurationKey::VALRANGE);
	assert(channel.getValidValues() == "0:16383");
	assert(band.getDefaultValue() == "900" && channel.getDefaultValue() == "3050");

	struct Range { UMTSBand band; unsigned low, high, firstKHz, separation; };
	const Range ranges[] = {
		{UMTS850,4357,4458,871400,45000},
		{UMTS900,2937,3088,927400,45000},
		{UMTS1700,1537,1738,2112400,400000},
		{UMTS1800,1162,1513,1807400,95000},
		{UMTS1900,9662,9938,1932400,80000},
		{UMTS2100,10562,10838,2112400,190000},
		{UMTS2600,2237,2563,2622400,120000}
	};
	const unsigned extra[] = {2587,2612,2637,2662,2687,2712,2737,
	                          2762,2787,2812,2837,2862,2887,2912};
	unsigned checks = 0, vii = 0;
	for (const Range &r : ranges) {
		assert(uplinkOffsetKHz(r.band) == r.separation);
		for (unsigned n = 0; n < 16384; ++n) {
			unsigned expected = 0;
			if (n >= r.low && n <= r.high) expected = r.firstKHz + 200*(n-r.low);
			if (r.band == UMTS2600) {
				for (unsigned k = 0; k < sizeof(extra)/sizeof(extra[0]); ++k)
					if (n == extra[k]) expected = 2622500 + 5000*k;
				if (expected) ++vii;
			}
			assert(validDownlinkUARFCN(r.band,n) == (expected != 0));
			assert(channelFreqKHz(r.band,n) == expected);
			++checks;
		}
	}
	assert(vii == 341);
	assert(channelFreqKHz(UMTS2100,10800) == 2160000);
	assert(channelFreqKHz(UMTS2600,2525) == 2680000);
	assert(channelFreqKHz(UMTS2600,2525)-uplinkOffsetKHz(UMTS2600) == 2560000);
	std::cout << checks << " band/channel checks passed, " << vii
	          << " Band VII channels, C0 2525 maps to DL 2680 MHz and UL 2560 MHz\n";
}
