#include <map>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <BearSSLHelpers.h>
#include "secrets.h"
#include "http-client.h"

// Nov 2023, an unset clock starts from 1970
#define CLOCK_SET_THRESHOLD 1700000000

BearSSL::WiFiClientSecure httpClient;
BearSSL::X509List trustedRoots;

void configureCertificates() {
    // Needed to verify certificate dates
    configTime(0, 0, "pool.ntp.org", "time.nist.gov");
    Serial.print("Setting clock");
    while (time(nullptr) < CLOCK_SET_THRESHOLD) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();

    trustedRoots.append(CA_CERTIFICATE.c_str());
    httpClient.setTrustAnchors(&trustedRoots);

    // Default 16KB receive buffer runs out of memory, but TLS records over 8KB will fail
    httpClient.setBufferSizes(8192, 512);
}

HttpResponse sendHttpRequest(String method, String url, String payload, HttpHeaders headers) {
    HTTPClient http;
    http.begin(httpClient, url);

    for (auto const &[key, value] : headers) {
        http.addHeader(key, value);
    }

    HttpResponse response;
    response.status = 0;
    response.body = "";

    if (method == "POST") {
        response.status = http.POST(payload);
    } else if (method == "PUT") {
        response.status = http.PUT(payload);
    } else if (method == "GET") {
        response.status = http.GET();
    }

    if (response.status == HTTP_CODE_OK) {
        response.body = http.getString();
    }
    http.end();
    // Free the TLS buffers, end() keeps them for reuse
    httpClient.stop();

    return response;
}
