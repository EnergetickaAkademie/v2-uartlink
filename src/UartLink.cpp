#include "UartLink.h"

UartLinkMaster::UartLinkMaster(Stream& serialPort, uint32_t timeout) 
	: port(&serialPort), timeoutMs(timeout) {}

bool UartLinkMaster::request(const char* payload, char* responseBuffer, size_t maxLen) {
	while(port->available() > 0) {
		port->read();
		delay(2); 
	}

	port->print(payload);
	port->print('\n');

	uint32_t start = millis();
	size_t idx = 0;

	while (millis() - start < timeoutMs) {
		if (port->available()) {
			char c = port->read();

			if (c == '\n') {
				responseBuffer[idx] = '\0';
				return true;
			}
			if (c != '\r' && idx < maxLen - 1) {
				responseBuffer[idx++] = c;
			}
		}
	}
	
	responseBuffer[idx] = '\0';
	return false;
}

bool UartLinkMaster::ping() {
	char res[16];
	if (request("PING", res, sizeof(res))) {
		return strcmp(res, "PONG") == 0;
	}
	return false;
}

UartLinkSlave::UartLinkSlave(Stream& serialPort) 
	: port(&serialPort) {}

void UartLinkSlave::setCommandHandler(void (*cb)(const char*, Stream*)) {
	commandHandler = cb;
}

void UartLinkSlave::poll() {
	while (port->available()) {
		char c = port->read();
		
		if (c == '\n') {
			buffer[bufIdx] = '\0';
			if (bufIdx > 0) { 
				processCommand(buffer);
			}
			bufIdx = 0;
		} 
		else if (c >= 32 && c <= 126 && bufIdx < sizeof(buffer) - 1) {
			buffer[bufIdx++] = c;
		}
	}
}

void UartLinkSlave::processCommand(const char* cmd) {
	if (strcmp(cmd, "PING") == 0) {
		port->print("PONG\n");
	} else if (commandHandler) {
		commandHandler(cmd, port);
	}
}