#!/usr/bin/env bash
# Generate self-signed SSL certificate and private key for FitTrack prototype
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CERT_FILE="${DIR}/server.crt"
KEY_FILE="${DIR}/server.key"

echo "Generating self-signed certificate with OpenSSL..."
openssl req -x509 -newkey rsa:2048 -nodes \
    -keyout "${KEY_FILE}" \
    -out "${CERT_FILE}" \
    -days 365 \
    -subj "//CN=localhost" \
    -addext "subjectAltName=DNS:localhost,IP:127.0.0.1"

chmod 600 "${KEY_FILE}"
echo "Generated:"
echo "  Certificate: ${CERT_FILE}"
echo "  Private key: ${KEY_FILE}"
