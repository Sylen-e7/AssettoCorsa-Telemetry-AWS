CREATE TABLE IF NOT EXISTS telemetria_assetto (
    id SERIAL PRIMARY KEY,
    timestamp_ms BIGINT,
    spa VARCHAR(50),
    velocidad_kmh FLOAT,
    rpm INT
);

CREATE INDEX idx_velocidad ON telemetria_assetto (velocidad_kmh);
CREATE INDEX idx_timestamp ON telemetria_assetto (timestamp_ms);
