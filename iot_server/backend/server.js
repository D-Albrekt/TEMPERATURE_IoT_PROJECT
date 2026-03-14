const express = require('express');
const sqlite3 = require('sqlite3').verbose();
const app = express();
app.use(express.json());

const db = new sqlite3.Database('sensor_data.db');

// Create table if not exists
db.run(`CREATE TABLE IF NOT EXISTS sensor_data (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
    temperature REAL,
    humidity REAL
)`);

app.post('/api/data', (req, res) => {
    const { temperature, humidity } = req.body;
    db.run(
        'INSERT INTO sensor_data (temperature, humidity) VALUES (?, ?)',
        [temperature, humidity],
        (err) => {
            if (err) return res.status(500).send(err.message);
            res.send('Data saved successfully');
        }
    );
});

app.get('/api/data', (req, res) => {
    db.all('SELECT * FROM sensor_data ORDER BY timestamp DESC LIMIT 50', [], (err, rows) => {
        if (err) return res.status(500).send(err.message);
        res.json(rows);
    });
});

app.listen(5000, () => console.log('Server running on port 5000'));

