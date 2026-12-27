#include <map>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <BearSSLHelpers.h>
#include "secrets.h"
#include "http-client.h"

// Nov 2023: an unset clock counts up from 1970, so any later time means it has been set
#define CLOCK_SET_THRESHOLD 1700000000

BearSSL::WiFiClientSecure httpClient;
BearSSL::X509List trustedRoots;

void configureCertificates() {
    // Certificate dates can't be verified until the clock is set
    configTime(0, 0, "pool.ntp.org", "time.nist.gov");
    Serial.print("Setting clock");
    while (time(nullptr) < CLOCK_SET_THRESHOLD) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();

    trustedRoots.append(CA_CERTIFICATE.c_str());
    httpClient.setTrustAnchors(&trustedRoots);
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

    return response;
}
