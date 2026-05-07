#pragma once
#include <Arduino.h>
#include <string.h>

class UartLinkMaster {
private:
	Stream* port;
	uint32_t timeoutMs;

public:
	UartLinkMaster(Stream& serialPort, uint32_t timeout = 50);

	bool request(const char* payload, char* responseBuffer, size_t maxLen);
	bool ping();
};

class UartLinkSlave {
private:
	Stream* port;
	char buffer[64];
	size_t bufIdx = 0;
	void (*commandHandler)(const char* cmd, Stream* responsePort) = nullptr;

	void processCommand(const char* cmd);

public:
	UartLinkSlave(Stream& serialPort);

	void setCommandHandler(void (*cb)(const char*, Stream*));
	void poll();
};