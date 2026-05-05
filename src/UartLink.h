#pragma once

#include <Arduino.h>

class UartLink {
public:
	explicit UartLink(Stream &stream);

	void poll();
	bool readLine(char *out, size_t outSize);
	void sendLine(const char *line);
	void sendCounts(const uint8_t *counts, size_t countLen);

private:
	Stream &stream_;
	char buffer_[128];
	size_t length_;
	bool lineReady_;
};
