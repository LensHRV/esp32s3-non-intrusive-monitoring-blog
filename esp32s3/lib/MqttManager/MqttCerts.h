#pragma once

// Replace these PEM blocks with your own certificates.
// The device uses mutual TLS against the MQTT broker.

static const char* MQTT_CA_CERT = R"PEM(
-----BEGIN CERTIFICATE-----
YOUR_CA_CERTIFICATE_PEM
-----END CERTIFICATE-----
)PEM";

static const char* MQTT_CLIENT_CERT = R"PEM(
-----BEGIN CERTIFICATE-----
YOUR_CLIENT_CERTIFICATE_PEM
-----END CERTIFICATE-----
)PEM";

static const char* MQTT_CLIENT_KEY = R"PEM(
-----BEGIN PRIVATE KEY-----
YOUR_CLIENT_PRIVATE_KEY_PEM
-----END PRIVATE KEY-----
)PEM";
