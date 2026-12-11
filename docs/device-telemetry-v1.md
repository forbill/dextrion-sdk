# Device Telemetry Contract v1

The SDK emits only the vendor-neutral device.telemetry/1 wire schema. The application supplies the authenticated hardware UID and sends the encoded payload through its existing transport.

Example envelope:

{
  "schema": "device.telemetry/1",
  "batch_id": "0123456789abcdef-1",
  "producer": {
    "hardware_uid": "slc-44bd8d78076c",
    "source_id": "device.system"
  },
  "boot_id": "0123456789abcdef",
  "sequence": 1,
  "sampled_at": "2026-12-12T00:00:00.000Z",
  "sent_at": "2026-12-12T00:00:00.000Z",
  "metrics": [{
    "sample_id": "0123456789abcdef-1-0",
    "key": "core.heap_free_bytes",
    "value_type": "number",
    "value": 131072,
    "unit": "byte",
    "quality": "good"
  }]
}

## Rules

- One batch contains metrics from exactly one producer.
- hardware_uid is taken from the authenticated device identity and must match the MQTT topic identity.
- boot_id is generated once per boot; sequence increases for each emitted batch during that boot.
- batch_id is <boot_id>-<sequence>; sample_id is <batch_id>-<metric-index>.
- sampled_at and sent_at are UTC ISO-8601 timestamps with millisecond precision.
- Metric values are finite JSON numbers. Supported system units are s, byte, count, %, and none.
- Quality values are good and unavailable.
- Maximum payload size is 512 bytes. A snapshot is split into sequential batches when needed.
- The SDK encodes data but does not own MQTT, TLS, broker credentials, or delivery acknowledgements.