#include "http-client.h"
#include "oauth.h"
#include "secrets.h"

void startPlayback(String uri) {
    Serial.println("Starting playback: " + uri);

    String payload = "{\"context_uri\":\"" + uri + "\",\"offset\":{\"position\":0},\"position_ms\":0}";
    sendHttpRequest("PUT", PLAYER_PLAYBACK_URL, payload, {
        {"Authorization", getBearerAuthorizationHeader()}
    });
}
