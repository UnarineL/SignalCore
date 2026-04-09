# Architecture Overview

## Flow

1. **Log Input**
   - Reads raw log lines from `logs/sample.log`

2. **Parser**
   - Converts raw log lines into structured `Event` objects

3. **Rule Engine**
   - Loads configurable thresholds and severity mappings from JSON

4. **Detector**
   - Tracks repeated failed login patterns per user
   - Generates alerts when thresholds are exceeded

5. **Database**
   - Stores alerts in SQLite for later querying/reporting

6. **Output**
   - Exports alerts to `alerts.json`

## Future Enhancements

- Real-time stream ingestion
- REST API layer
- Dashboard integration
- More detection rules
- Statistical anomaly detection
- Unit/integration tests
