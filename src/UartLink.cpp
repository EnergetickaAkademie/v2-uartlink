#include "UartLink.h"

UartLink::UartLink(Stream &stream)
	: stream_(stream), buffer_{0}, length_(0), lineReady_(false) {}

void UartLink::poll() {
	while (stream_.available() > 0) {
		char c = static_cast<char>(stream_.read());
		if (c == '\n' || c == '\r') {
			if (length_ > 0) {
				buffer_[length_] = '\0';
				lineReady_ = true;
				length_ = 0;
			}
			continue;
		}

		if (lineReady_) {
			continue;
		}

		if (length_ + 1 < sizeof(buffer_)) {
			buffer_[length_++] = c;
		} else {
			length_ = 0;
		}
	}
}

bool UartLink::readLine(char *out, size_t outSize) {
	if (!lineReady_ || outSize == 0) {
		return false;
	}

	size_t toCopy = strnlen(buffer_, sizeof(buffer_));
	if (toCopy >= outSize) {
		toCopy = outSize - 1;
	}

	memcpy(out, buffer_, toCopy);
	out[toCopy] = '\0';
	lineReady_ = false;
	return true;
}

void UartLink::sendLine(const char *line) {
	stream_.println(line);
}

void UartLink::sendCounts(const uint8_t *counts, size_t countLen) {
	stream_.print("COUNT NPP=");
	stream_.print(countLen > 0 ? counts[0] : 0);
	stream_.print(" GAS=");
	stream_.print(countLen > 1 ? counts[1] : 0);
	stream_.print(" BATTERY=");
	stream_.print(countLen > 2 ? counts[2] : 0);
	stream_.print(" COAL=");
	stream_.print(countLen > 3 ? counts[3] : 0);
	stream_.print(" WIND=");
	stream_.print(countLen > 4 ? counts[4] : 0);
	stream_.print(" HYDRO=");
	stream_.print(countLen > 5 ? counts[5] : 0);
	stream_.print(" HYDRO_PUMPED=");
	stream_.println(countLen > 6 ? counts[6] : 0);
}
