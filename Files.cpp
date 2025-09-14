#include <cstdio>
#include <cstring>
#include <cstdlib>

struct RequestStats { char ip[40] = {}; int requestCount = 0, requestBytes = 0; };

bool checkFileExistion(const char* fileName) {
	FILE* file;
	fopen_s(&file, fileName, "rt");
	if (!file) return false;
	fclose(file);
	return true;
}

bool existIP(RequestStats requestArray[], char ip[40], int arraySize) {
	for (int i = 0; i < arraySize; i++) {
		bool found = true;
		for (int j = 0; j < 40; j++) {
			if (requestArray[i].ip[j] != ip[j]) {
				found = false;
				break;
			}
			if (ip[j] == '\0') {
				break;
			}
		}
		if (found) return true;
	}
	return false;
}

int readFileEachRequest(const char* fileName, RequestStats requestArray[]) {
	char ip[40];
	int requestBytes = 0;
	int arraySize = 0;
	FILE* file;
	fopen_s(&file, fileName, "rt");
	char str[800];

	if (!file) return 0;
	fgets(str, 800, file);
	while (fgets(str, 800, file)) {
		sscanf_s(str, "%40s %*s %*s [%*[^]]] \"%*[^\"]\" %*s %d", ip, 40, &requestBytes);

		if (requestBytes < 0) requestBytes = 0;

		if (existIP(requestArray, ip, arraySize)) {
			for (int i = 0; i < arraySize; i++) {
				bool found = true;
				for (int j = 0; j < 40; j++) {
					if (requestArray[i].ip[j] != ip[j]) {
						found = false;
						break;
					}
					if (ip[j] == '\0') {
						break;
					}
				}
				if (found) {
					requestArray[i].requestCount++;
					requestArray[i].requestBytes += requestBytes;
					break;
				}
			}
		}
		else {
			if (arraySize < 1000) {
				for (int i = 0; i < 40; i++) {
					requestArray[arraySize].ip[i] = ip[i];
					if (ip[i] == '\0') {
						break;
					}
				}
				requestArray[arraySize].requestBytes = requestBytes;
				requestArray[arraySize].requestCount = 1;
				arraySize++;
			}
		}
	}
	fclose(file);
	return arraySize;
}

bool writeFile(RequestStats requestArray[], char* fileName, int arraySize) {
	FILE* file;
	fopen_s(&file, fileName, "wt");
	char str[100];
	if (!file) return false;
	for (int i = 0; i < arraySize; i++) {
		sprintf_s(str, "IP: %s Bytes: %d Count: %d\n", requestArray[i].ip, requestArray[i].requestBytes, requestArray[i].requestCount);
		fputs(str, file);
	}
	fclose(file);
	return true;
}

int main(int argc, char* argv[])
{
	RequestStats requestArray[1000];
	if (argc == 3 && checkFileExistion(argv[1])) {
		int arraySize = readFileEachRequest(argv[1], requestArray);
		bool recorded = writeFile(requestArray, argv[2], arraySize);
		if (recorded) {
			printf("Faila tika ierakstiti visi dati!");
			system(argv[2]);
		}
		else printf("Notika kluda faila ierakstisana");
	}
	else {
		printf("Fails netika atrasts\n");
		printf("Ievadiet faila nosaukumu: ");
		char fileName[255];
		scanf_s("%s", fileName, 255);
		while (!checkFileExistion(fileName)) {
			printf("Fails netika atrasts, ievadit faila nosaukumu velreiz : ");
			scanf_s("%s", fileName, 255);
		}
		int arraySize = readFileEachRequest(fileName, requestArray);
		char outputFile[255];
		strcpy_s(outputFile, fileName);
		strcat_s(outputFile, ".txt");
		bool recorded = writeFile(requestArray, outputFile, arraySize);
		if (recorded) {
			printf("Faila tika ierakstiti visi dati!");
			system(outputFile);
		}
		else printf("Notika kluda faila ierakstisana");
	}
}
